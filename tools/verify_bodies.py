"""Run the body gate of the accepted sources, on every build they claim.

Each file of src/text states its claim in its header: the address on the
disc - the target - and the extent, the flags, the package's address when
the package is claimed too, and the address of every callee in each build.
The tool takes the claim as written.  It compiles the file with the SDK's
compiler, links it at the claimed address with the callees placed at
theirs, applies the link step - the SDK's TOC-adjusting call rule, with
the build's own stubs - and compares every byte of the extent with
the build's executable.  It also checks the claims against
config/package-to-disc.tsv.

A C++ file (.cpp) claims its functions by symbol - a `Symbol` line, then
the function's `Address`, `Extent` and `Package` - since one definition
can compile to several functions; it is compiled with
-ffunction-sections and each claimed function's section is linked at its
address and compared on its own.

Nothing of the game is in the repository, and no path is written in this
tool: the two rebuilt executables and the compiler are given on the
command line, or by the environment.

    python tools/verify_bodies.py --cell <the compiler's root> \\
        [--disc work/disc/EBOOT.elf] [--package work/eboot/EBOOT.elf] \\
        [--cell-402 <the second compiler's root>] [--docker <image>] \\
        [--jobs 4] [--keep work/gate] [--tsv <file>] [sub_7049B4.c ...]

`--cell` is the directory that holds host-linux/ppu/bin/ppu-lv2-gcc, the
build of the SDK's compiler (see docs/COMPILER.md).  The compiler is a
Linux program: elsewhere, `--docker` names an image that can run it, and
the directory is mounted in it at /usr/local/cell.  A file is compiled
with the compiler its header's `Compiler` line names: GCC 4.1.1, at
`--cell`, or GCC 4.0.2, at `--cell-402` (docs/COMPILER.md, the second
compiler).  The environment variables RAC6_CELL, RAC6_CELL_402,
RAC6_DOCKER_IMAGE, RAC6_DISC_ELF and RAC6_PACKAGE_ELF stand for the
options; the executables default to the places the proof
commands of the headers name, under the repository's work/.

With `--keep DIR`, the linked candidates are kept as DIR/<file>.disc.elf
and DIR/<file>.elf (the package's): the objects those proof commands
compare.
"""

from __future__ import annotations

import argparse
import os
import re
import shlex
import shutil
import struct
import subprocess
import sys
import tempfile
from concurrent.futures import ProcessPoolExecutor
from dataclasses import dataclass, field

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from ppu_elf import PpuElf, ElfError, SHT_NOBITS, SHF_WRITE, SHF_ALLOC, STT_OBJECT  # noqa: E402
from ppu_stubs import stub_table  # noqa: E402
from ppu_modules import descriptor  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "src", "text")
TABLE = os.path.join(ROOT, "config", "package-to-disc.tsv")
CATALOGUES = {
    "disc": os.path.join(ROOT, "config", "functions.tsv"),
    "package": os.path.join(ROOT, "config", "functions-npua80965.tsv"),
}
DEFAULT_ELF = {
    "disc": os.path.join("work", "disc", "EBOOT.elf"),
    "package": os.path.join("work", "eboot", "EBOOT.elf"),
}
BUILDS = ("disc", "package")

# where the compiler's root is mounted in the container
CELL_IN_IMAGE = "/usr/local/cell"
BIN = "host-linux/ppu/bin"

NOP = 0x60000000
TOC_RESTORE = 0xE8410028        # ld r2, 0x28(r1)


class ClaimError(ValueError):
    """A header that does not state a complete claim."""


# ---------------------------------------------------------------- claims
@dataclass
class Claim:
    """What a file of src/text says it reproduces."""

    file: str
    disc: int
    size: int
    flags: list[str]
    package: int | None = None
    # the version of the compiler the header's Compiler line names
    compiler: str = "4.1.1"
    # alias -> (disc address, package address or None); the callees and the
    # globals, both placed by the linker script
    callees: dict[str, tuple[int, int | None]] = field(default_factory=dict)
    # build -> the TOC base (r2) of the function, and the address of its
    # first TOC entry, when the function reads the TOC
    toc: dict[str, int] = field(default_factory=dict)
    slot: dict[str, int] = field(default_factory=dict)
    # build -> the slots of the TOC entries the function reads, when they do
    # not follow each other (the disc only): each entry the compiler writes
    # is placed at the one of them that holds its value
    slots: dict[str, list[int]] = field(default_factory=dict)
    # build -> the address of the file's string literals, when it has some
    strings: dict[str, int] = field(default_factory=dict)
    # build -> the start of the file's own TOC (-mminimal-toc), when it
    # keeps one
    file_toc: dict[str, int] = field(default_factory=dict)
    # build -> the addresses of the entries the function reads of that TOC,
    # when they are not its first (the disc only): each entry the compiler
    # writes is laid at the one of them that holds its value
    file_slots: dict[str, list[int]] = field(default_factory=dict)
    # alias -> (code, descriptor): a function whose address the code takes,
    # placed by its descriptor (the disc only)
    descriptors: dict[str, tuple[int, int]] = field(default_factory=dict)
    # the function's symbol, when the file claims its functions by symbol
    # (a C++ file: one definition can compile to several functions)
    symbol: str | None = None
    # A defined, zero-filled object, distinct from an external Global.
    bss: tuple[str, int, int] | None = None
    # a whole file: the address of each section of data the compiler writes
    # for it, and of its functions that no block claims (the disc only)
    data: dict[str, int] = field(default_factory=dict)
    placed: dict[str, int] = field(default_factory=dict)

    def address(self, build: str) -> int | None:
        return self.disc if build == "disc" else self.package

    def symbols(self, build: str) -> dict[str, int]:
        out = {}
        for alias, (disc, package) in self.callees.items():
            value = disc if build == "disc" else package
            if value is not None:
                out[alias] = value
        return out


HEX = r"0x[0-9A-Fa-f]+"
BSS = re.compile(r"\s*\*\s*BSS\s*:\s*`(\w+)`, at (" + HEX + r") \(disc\), (\d+) bytes\s*")
# the sections of data of a whole file, and its functions left unclaimed
DATA = re.compile(r"^\s*\*\s*Data\s*:\s*`([\w.]+)`, at (" + HEX + r") \(disc\)", re.M)
DATA_SECTION = re.compile(r"\.(?:opd|rodata|data(?:\.rel(?:\.ro)?(?:\.local)?)?)")
PLACED = re.compile(r"^\s*\*\s*Placed\s*:\s*`([\w.$]+)`, at (" + HEX + r") \(disc\)", re.M)
BSS_LINE = re.compile(r"^[ \t]*\*\s*BSS\b.*$", re.M)
ADDRESS = re.compile(r"^\s*\*\s*Address\s*:\s*(" + HEX + r")", re.M)
EXTENT = re.compile(r"^\s*\*\s*Extent\s*:\s*(" + HEX + r")\s*\.\.\s*(" + HEX + r")\s*\((\d+) bytes", re.M)
PACKAGE = re.compile(r"^\s*\*\s*Package\s*:\s*[A-Z]{4}\d{5} v\d\d\.\d\d, at (" + HEX + r")\s*\.\.\s*(" + HEX + r")", re.M)
CALLEE = re.compile(r"^\s*\*\s*(?:Callee|Global)\s*:\s*`(\w+)`, at (" + HEX + r") \(disc\)(?: and (" + HEX + r") \(package\))?", re.M)
TOC_BASE = re.compile(r"^\s*\*\s*TOC\s*:\s*(" + HEX + r") \(disc\)(?: and (" + HEX + r") \(package\))?", re.M)
TOC_SLOT = re.compile(r"^\s*\*\s*Slot\s*:\s*(" + HEX + r") \(disc\)(?: and (" + HEX + r") \(package\))?", re.M)
# the slots of entries apart: addresses separated by commas, the list
# continued on the next lines of the header
TOC_SLOTS = re.compile(r"^\s*\*\s*Slots\s*:\s*(" + HEX + r"(?:,\s*(?:\*\s+)?" + HEX + r")*) \(disc\)",
                       re.M)
FUNCTION = re.compile(r"^\s*\*\s*Function\s*:\s*`(\w+)`, at (" + HEX + r") \(disc\), its descriptor at (" + HEX + r")", re.M)
STRINGS = re.compile(r"^\s*\*\s*Strings\s*:\s*(" + HEX + r") \(disc\)(?: and (" + HEX + r") \(package\))?", re.M)
FILE_TOC = re.compile(r"^\s*\*\s*File TOC\s*:\s*(" + HEX + r") \(disc\)(?: and (" + HEX + r") \(package\))?", re.M)
COMPILER = re.compile(r"^\s*\*\s*Compiler\s*:\s*SCEI PPC GCC (\S+)", re.M)
# the compilers of the retail build (docs/COMPILER.md), by version: the
# option that names each one's root.  The second is claimed for a body the
# first does not reproduce
MAIN_COMPILER, SECOND_COMPILER = "4.1.1", "4.0.2"
ROOTS = {MAIN_COMPILER: "--cell", SECOND_COMPILER: "--cell-402"}
FILE_SLOTS = re.compile(r"^\s*\*\s*File slots\s*:\s*(" + HEX + r"(?:,\s*(?:\*\s+)?" + HEX
                        + r")*) \(disc\)", re.M)
# a TOC displacement is a signed 16-bit offset from the base
TOC_REACH = 0x8000
FLAGS = re.compile(r"^\s*\*\s*Flags\s*:\s*(.+?)\s*$", re.M)
# a line that carries the flags on: only more flags, indented under them
MORE_FLAGS = re.compile(r"\A\s*\*\s{4,}(-.*?)\s*$")
DEFINITION = re.compile(r"^(?:extern \"C\" )?[A-Za-z_][\w \*]*?\b(\w+)\s*\([^;{}]*?\)\s*\{", re.M)
CALL = re.compile(r"\b(sub_[0-9A-Fa-f]+)\s*\(")
# a file that claims its functions by symbol: one block of these fields per
# function, the other fields shared by all of them
SYMBOL = re.compile(r"^\s*\*\s*Symbol\s*:\s*`([\w.$]+)`", re.M)
FIELD = re.compile(r"^\s*\*\s*(\w+)\s*:")
CONTINUATION = re.compile(r"^\s*\*\s{4,}\S")
BLOCK_FIELDS = ("Symbol", "Address", "Extent", "Package")
SOURCE_SUFFIXES = (".c", ".cpp")
# the flag that puts each function in a section of its own, so that the
# link places each claimed symbol at its address
FUNCTION_SECTIONS = "-ffunction-sections"


def parse_claim(name: str, text: str) -> Claim:
    """Read the claim of one file from its header comment."""
    head, sep, code = text.partition("*/")
    if not sep:
        raise ClaimError("no header comment")
    address = ADDRESS.search(head)
    extent = EXTENT.search(head)
    flags = FLAGS.search(head)
    if not (address and extent and flags):
        raise ClaimError("the header lacks its Address, Extent or Flags")
    disc = int(address.group(1), 16)
    start, end, size = int(extent.group(1), 16), int(extent.group(2), 16), int(extent.group(3))
    if start != disc or end - start != size:
        raise ClaimError("the extent does not agree with the address and the size")
    words = flags.group(1).split()
    for line in head[flags.end():].splitlines()[1:]:
        more = MORE_FLAGS.match(line)
        if not more:
            break
        words += more.group(1).split()
    claim = Claim(name, disc, size, words)
    named = COMPILER.search(head)
    if named:
        claim.compiler = named.group(1)
        if claim.compiler not in ROOTS:
            raise ClaimError("the gate has no GCC %s: it runs %s" % (claim.compiler,
                                                                    " and ".join(ROOTS)))
    package = PACKAGE.search(head)
    if package:
        p_start, p_end = int(package.group(1), 16), int(package.group(2), 16)
        if p_end - p_start != size:
            raise ClaimError("the package's extent does not have the claimed size")
        claim.package = p_start
    for alias, disc_addr, package_addr in CALLEE.findall(head):
        claim.callees[alias] = (int(disc_addr, 16), int(package_addr, 16) if package_addr else None)
    base, slot, slots = TOC_BASE.search(head), TOC_SLOT.search(head), TOC_SLOTS.search(head)
    for section, addr in DATA.findall(head):
        if not DATA_SECTION.fullmatch(section) or section in claim.data:
            raise ClaimError("a Data line places one section of data of the file, once")
        claim.data[section] = int(addr, 16)
    for symbol, addr in PLACED.findall(head):
        if symbol in claim.placed:
            raise ClaimError("the function %s is placed twice" % symbol)
        claim.placed[symbol] = int(addr, 16)
    if claim.placed and not claim.data:
        raise ClaimError("an unclaimed function is placed in a whole file: its data is not given")
    if claim.data and (not base or slots or any(
            pattern.search(head) for pattern in (STRINGS, FILE_TOC, FILE_SLOTS, BSS_LINE))):
        raise ClaimError("a whole file gives its TOC base, its TOC entries in one run and its data: "
                         "each string is placed at the address its holder has on the disc")
    if slot and slots:
        raise ClaimError("a slot and the slots of entries apart are given both")
    if bool(base) != bool(slot or slots) and not claim.data:
        raise ClaimError("a TOC base needs its slot, and a slot its TOC base")
    if slots:
        if claim.package is not None or base.group(2):
            raise ClaimError("entries apart are placed on the disc only")
        if STRINGS.search(head) or FILE_TOC.search(head):
            raise ClaimError("with entries apart, each string is placed at the address its entry "
                             "holds on the disc, and a file's own TOC is not placed")
        claim.toc["disc"] = int(base.group(1), 16)
        claim.slots["disc"] = [int(x, 16) for x in re.findall(HEX, slots.group(1))]
        if claim.slots["disc"] != sorted(set(claim.slots["disc"])):
            raise ClaimError("the slots of entries apart are not given once each, in order")
        if len(claim.slots["disc"]) < 2:
            raise ClaimError("one slot is given with the Slot line")
        if any(not -TOC_REACH <= s - claim.toc["disc"] < TOC_REACH for s in claim.slots["disc"]):
            raise ClaimError("a slot is out of the reach of the TOC base")
        claim.slot["disc"] = claim.slots["disc"][0]
    elif claim.data:
        if base.group(2) or slot and slot.group(2):
            raise ClaimError("the data of a whole file is placed on the disc only")
        claim.toc["disc"] = int(base.group(1), 16)
        if slot:
            claim.slot["disc"] = int(slot.group(1), 16)
            if not -TOC_REACH <= claim.slot["disc"] - claim.toc["disc"] < TOC_REACH:
                raise ClaimError("the disc's slot is out of the reach of its TOC base")
    elif base:
        for build, index in (("disc", 1), ("package", 2)):
            if base.group(index) and slot.group(index):
                claim.toc[build] = int(base.group(index), 16)
                claim.slot[build] = int(slot.group(index), 16)
                if not -TOC_REACH <= claim.slot[build] - claim.toc[build] < TOC_REACH:
                    raise ClaimError("the %s's slot is out of the reach of its TOC base" % build)
        if "disc" not in claim.toc:
            raise ClaimError("the TOC base and the slot are not given for the disc")
        if claim.package is not None and "package" not in claim.toc:
            raise ClaimError("the package is claimed, but its TOC base and slot are not given")
    for alias, code_addr, desc in FUNCTION.findall(head):
        claim.descriptors[alias] = (int(code_addr, 16), int(desc, 16))
    for line in BSS_LINE.findall(head):
        match = BSS.fullmatch(line)
        if not match or claim.bss or not slots:
            raise ClaimError("one BSS object requires its name, address, size and disc Slots")
        alias, addr, count = match.groups()
        if (alias in claim.callees or alias in claim.descriptors or not int(count)
                or int(addr, 16) + int(count) > 1 << 32):
            raise ClaimError("BSS needs a non-empty object with its own name")
        claim.bss = (alias, int(addr, 16), int(count))
    if claim.descriptors and claim.package is not None and not claim.data:
        raise ClaimError("a function placed by its descriptor is placed on the disc only")
    strings = STRINGS.search(head)
    if strings:
        claim.strings["disc"] = int(strings.group(1), 16)
        if strings.group(2):
            claim.strings["package"] = int(strings.group(2), 16)
        if claim.package is not None and "package" not in claim.strings:
            raise ClaimError("the package is claimed, but its strings' address is not given")
    file_toc = FILE_TOC.search(head)
    if file_toc:
        claim.file_toc["disc"] = int(file_toc.group(1), 16)
        if file_toc.group(2):
            claim.file_toc["package"] = int(file_toc.group(2), 16)
        if claim.package is not None and "package" not in claim.file_toc:
            raise ClaimError("the package is claimed, but its file's TOC is not placed")
        if "disc" not in claim.toc:
            raise ClaimError("a file's own TOC is reached through the TOC: its slot is not given")
    file_slots = FILE_SLOTS.search(head)
    if file_slots:
        if not file_toc:
            raise ClaimError("the entries of a file's own TOC need its start, the File TOC line")
        if claim.package is not None or claim.strings:
            raise ClaimError("the entries of a file's own TOC are laid at their slots on the disc "
                             "only, and each string at the address its entry holds")
        at = [int(x, 16) for x in re.findall(HEX, file_slots.group(1))]
        if at != sorted(set(at)):
            raise ClaimError("the slots of a file's own TOC are not given once each, in order")
        if any(not 0 <= x - claim.file_toc["disc"] < 2 * TOC_REACH for x in at):
            raise ClaimError("a slot is out of the reach of the file's own TOC")
        claim.file_slots["disc"] = at
    defined = set(DEFINITION.findall(code))
    called = set(CALL.findall(code)) - defined
    missing = sorted(called - set(claim.callees) - set(claim.descriptors))
    if missing:
        raise ClaimError("the code calls %s, which the header does not place" % ", ".join(missing))
    if claim.package is not None:
        unplaced = sorted(a for a in called if claim.callees[a][1] is None)
        if unplaced:
            raise ClaimError("the package is claimed, but %s has no package address" % ", ".join(unplaced))
    return claim


def parse_claims(name: str, text: str) -> list[Claim]:
    """The claims of one file: one, or one per `Symbol` block.

    A file that claims by symbol gives each function a block - its
    `Symbol`, `Address`, `Extent` and, when the package is claimed, its
    `Package` - and the other fields (the callees, the globals, the TOC,
    the flags) once, for all of them."""
    head, sep, code = text.partition("*/")
    if not sep:
        raise ClaimError("no header comment")
    if not SYMBOL.search(head):
        if DATA.search(head):
            raise ClaimError("a whole file claims its functions by symbol")
        if name.endswith(".cpp"):
            raise ClaimError("a C++ file names the symbol of each function it claims")
        return [parse_claim(name, text)]
    shared, blocks, current = [], [], None
    for line in head.splitlines(keepends=True):
        match = FIELD.match(line)
        if match and match.group(1) == "Symbol":
            current = [line]
            blocks.append(current)
        elif current is not None and (match and match.group(1) in BLOCK_FIELDS
                                      or not match and CONTINUATION.match(line)):
            current.append(line)
        else:
            current = None
            shared.append(line)
    claims, seen = [], set()
    for block in blocks:
        claim = parse_claim(name, "".join(shared) + "".join(block) + "*/" + code)
        claim.symbol = SYMBOL.search(block[0]).group(1)
        if claim.symbol in seen:
            raise ClaimError("the symbol %s is claimed twice" % claim.symbol)
        if claim.symbol in claim.placed:
            raise ClaimError("the symbol %s is claimed, and placed as unclaimed" % claim.symbol)
        seen.add(claim.symbol)
        claims.append(claim)
    if FUNCTION_SECTIONS not in claims[0].flags:
        raise ClaimError("a claim by symbol needs %s in its flags" % FUNCTION_SECTIONS)
    return claims


def is_source(name: str) -> bool:
    return name.endswith(SOURCE_SUFFIXES)


def read_claims(src: str, names: list[str] | None = None) -> tuple[list[Claim], list[str]]:
    """The claims of the sources of `src` (or of the files `names`), and
    the problems of the headers that do not state one."""
    claims, problems = [], []
    if names is None:
        names = sorted(n for n in os.listdir(src) if is_source(n))
    for name in names:
        with open(os.path.join(src, name), encoding="utf-8") as handle:
            try:
                claims += parse_claims(name, handle.read())
            except ClaimError as exc:
                problems.append("%s: %s" % (name, exc))
    return claims, problems


# ---------------------------------------------------------------- the link step
def linker_script(address: int, symbols: dict[str, int], toc: int | None = None,
                  slot: int | None = None,
                  sections: list[tuple[str, int, int]] | None = None,
                  strings: int | None = None,
                  descriptors: dict[str, int] | None = None,
                  file_toc: int | None = None,
                  apart: list[int] | None = None,
                  pieces: list[int | None] | None = None,
                  bss: tuple[str, int, int] | None = None,
                  data: dict[str, int] | None = None,
                  placed: dict[str, int] | None = None,
                  alone: bool = False) -> str:
    """A minimal script: the body at its address, the callees at theirs.

    With `sections` - (symbol, address, size) for each function a file
    claims by symbol - each function's own section is placed at its
    address, and the file's other code after the last of them.

    GCC 4.1 calls an undefined function through a dot-alias, so each callee
    is placed under both names.  A function whose address the code takes
    is the address of its descriptor, so with `descriptors` its plain name
    is placed there, and only its dot-alias at its code.

    With a TOC base and a slot, the function's TOC entries are placed at
    the slot, and the TOC base is the retail one.  The SDK's linker takes
    the base 0x8000 past the start of the output's .got, so an empty .got
    is placed there; the entries the compiler writes for the file (`.tc32`,
    four bytes each, in the order of their first use) follow one another
    from the slot.

    With the address of the strings, the file's read-only data - its
    string literals, which the compiler writes in the order of their
    first use, each on eight bytes - are placed there.

    With the start of the file's own TOC (-mminimal-toc), its entries are
    placed there: the compiler writes them in a section of the file's own,
    `.toc1`, and the one entry it writes in the TOC is the pointer to
    them, 0x8000 past their start.

    With `apart` - the slot of each TOC entry, in the order the compiler
    writes them - each entry, in a section of its own (`split_entries`),
    is placed at its slot; with `pieces`, each piece of the read-only data
    at its address, or after the one before it, on eight bytes, for None.

    For a whole file, `data` gives the address of each section of data the
    compiler writes, and `placed` that of its functions no block claims.
    With `alone`, only the functions of `sections` are linked: the file's
    other code and its data, whose places this build does not give, go."""
    lines = ["SECTIONS", "{"]
    descriptors = descriptors or {}
    for name in sorted(symbols):
        lines.append("  .%s = 0x%X;" % (name, symbols[name]))
        if name not in descriptors:
            lines.append("  %s = 0x%X;" % (name, symbols[name]))
    for name in sorted(descriptors):
        lines.append("  %s = 0x%X;" % (name, descriptors[name]))
    if toc is not None:
        lines.append("  .got 0x%X : { __toc_window = .; }" % (toc - TOC_REACH))
        if apart is not None:
            # by address, so that the sections the script does not name go after them
            for k, at in sorted(enumerate(apart), key=lambda e: e[1]):
                lines.append("  .toc.e%d 0x%X : { *(.toc.e%d) }" % (k, at, k))
        elif slot is not None:
            lines.append("  .toc 0x%X : { *(.toc) }" % slot)
    if pieces:
        order = sorted(range(len(pieces)), key=lambda j: (pieces[j] is None, pieces[j] or 0, j))
        for j in order:
            at = "0x%X" % pieces[j] if pieces[j] is not None else "ALIGN(8)"
            lines.append("  .rodata.l%d %s : { *(.rodata.l%d) }" % (j, at, j))
    if strings is not None:
        lines.append("  .rodata 0x%X : { *(.rodata*) }" % strings)
    if file_toc is not None:
        lines.append("  .toc1 0x%X : { *(.toc1) }" % file_toc)
    for name, at in sorted((data or {}).items(), key=lambda s: s[1]):
        lines.append("  %s 0x%X : { *(%s) }" % (name, at, name))
    if sections and placed:
        # the length of a function no block claims is not known: the file's
        # other code goes after the last one, wherever it ends
        for at, symbol in sorted([(at, symbol) for symbol, at, _size in sections]
                                 + [(at, symbol) for symbol, at in placed.items()]):
            lines.append("  .text.%s 0x%X : { *(.text.%s) }" % (symbol, at, symbol))
        lines.append("  .text ALIGN(16) : { *(.text*) }")
    elif sections:
        for symbol, at, _size in sorted(sections, key=lambda s: s[1]):
            lines.append("  .text.%s 0x%X : { *(.text.%s) }" % (symbol, at, symbol))
        rest = (max(at + size for _symbol, at, size in sections) + 15) & ~15
        if alone:
            lines.append("  /DISCARD/ : { *(.text*) *(.opd) *(.toc) *(.rodata*) *(.data*) *(.bss) }")
        else:
            lines.append("  .text 0x%X : { *(.text*) }" % rest)
    else:
        lines.append("  .text 0x%X : { *(.text) }" % address)
    if bss is not None:
        # Let the object's definition supply its address to relocations.
        lines.append("  .bss 0x%X : { *(.bss) }" % bss[1])
    lines.append("}")
    return "\n".join(lines) + "\n"


def apply_link_rule(words: list[int], base: int, stubs: frozenset[int] | set[int]) -> int:
    """The SDK's TOC-adjusting call rule: the `nop` the compiler leaves after
    a call becomes the TOC restore when the call goes through a stub.
    Returns the number of delay slots rewritten."""
    patched = 0
    for index in range(len(words) - 1):
        word = words[index]
        if (word & 0xFC000003) != 0x48000001:     # bl, relative, with link
            continue
        displacement = word & 0x03FFFFFC
        if displacement & 0x02000000:
            displacement -= 0x04000000
        target = (base + 4 * index + displacement) & 0xFFFFFFFF
        if target in stubs and words[index + 1] == NOP:
            words[index + 1] = TOC_RESTORE
            patched += 1
    return patched


def text_section(data: bytes, wanted: bytes = b".text") -> tuple[int, int, int]:
    """The (file offset, address, size) of the .text section - or of
    another one - of a big-endian ELF."""
    found = elf_sections(data).get(wanted)
    if found is None:
        raise ElfError("no %s section" % wanted.decode())
    return found


def elf_sections(data: bytes) -> dict[bytes, tuple[int, int, int]]:
    """The (file offset, address, size) of each section of a big-endian
    ELF, by name."""
    if data[:4] != b"\x7fELF" or data[5] != 2:
        raise ElfError("not a big-endian ELF")
    is64 = data[4] == 2
    if is64:
        shoff = struct.unpack_from(">Q", data, 0x28)[0]
        shentsize, shnum, shstrndx = struct.unpack_from(">3H", data, 0x3A)
    else:
        shoff = struct.unpack_from(">I", data, 0x20)[0]
        shentsize, shnum, shstrndx = struct.unpack_from(">3H", data, 0x2E)
    raw = []
    for index in range(shnum):
        offset = shoff + index * shentsize
        name_off = struct.unpack_from(">I", data, offset)[0]
        if is64:
            addr, sh_offset, size = struct.unpack_from(">3Q", data, offset + 16)
        else:
            addr, sh_offset, size = struct.unpack_from(">3I", data, offset + 12)
        raw.append((name_off, addr, sh_offset, size))
    strtab = raw[shstrndx][2]
    out = {}
    for name_off, addr, sh_offset, size in raw:
        end = data.index(b"\x00", strtab + name_off)
        out.setdefault(data[strtab + name_off:end], (sh_offset, addr, size))
    return out


SECTION = re.compile(r'^\s*\.section\s+"?([^",\s]+)')
LOCAL_LABEL = re.compile(r"^\.L\w+:\s*$")


def split_entries(asm: str) -> tuple[str, int, int]:
    """The compiler's assembly with each TOC entry in a section of its own -
    `.toc.e<k>` for the k-th it writes - and each piece of its read-only
    data - what a label of `.rodata` opens, a string literal - in one of
    its own, `.rodata.l<j>`; with the number of each.  The sections let
    the link place each entry at its slot and each piece at the address
    its entry holds."""
    out, entries, pieces = [], 0, 0
    current, previous = ".text", ".text"
    for line in asm.split("\n"):
        found = SECTION.match(line)
        if found:
            current, previous = found.group(1), current
        elif line.strip() == ".previous":
            current, previous = previous, current
        elif line.strip() in (".text", ".data"):
            current, previous = line.strip(), current
        elif LOCAL_LABEL.match(line) and current.startswith(".toc"):
            out.append('\t.section\t".toc.e%d","aw"' % entries)
            current, previous = ".toc.e%d" % entries, current
            entries += 1
        elif LOCAL_LABEL.match(line) and current.startswith(".rodata"):
            out.append('\t.section\t".rodata.l%d","a"' % pieces)
            current, previous = ".rodata.l%d" % pieces, current
            pieces += 1
        out.append(line)
    return "\n".join(out), entries, pieces


ENTRY_DATA = re.compile(r"^\s*\.(long|quad)\s+\S")


def split_file_toc(asm: str) -> tuple[str, list[tuple[list[str], int]], int]:
    """The compiler's assembly without the entries of the file's own TOC
    (`.toc1`), those entries - the lines of each and its size -, and the
    number of the pieces of its read-only data, each in a section of its
    own as `split_entries` puts it."""
    out, entries, pieces = [], [], 0
    current, previous = ".text", ".text"
    for line in asm.split("\n"):
        found = SECTION.match(line)
        if found:
            current, previous = found.group(1), current
        elif line.strip() == ".previous":
            current, previous = previous, current
        elif line.strip() in (".text", ".data"):
            current, previous = line.strip(), current
        elif current == ".toc1":
            if LOCAL_LABEL.match(line):
                entries.append(([line], 0))
            elif ENTRY_DATA.match(line) and entries:
                lines, size = entries[-1]
                size += 4 if ENTRY_DATA.match(line).group(1) == "long" else 8
                entries[-1] = (lines + [line], size)
            elif line.strip() and not line.startswith(FILE_TOC_BASE):
                raise ElfError("the file's own TOC holds %s" % line.strip())
            continue
        elif LOCAL_LABEL.match(line) and current.startswith(".rodata"):
            out.append('\t.section\t".rodata.l%d","a"' % pieces)
            current, previous = ".rodata.l%d" % pieces, current
            pieces += 1
        out.append(line)
    return "\n".join(out), entries, pieces


# the compiler's name for the address 0x8000 past the start of the file's
# own TOC, from which the code counts the displacements
FILE_TOC_BASE = ".LCTOC1 "


def laid_file_toc(entries: list[tuple[list[str], int]], offsets: list[int]) -> str:
    """The section of the file's own TOC with each entry at its offset,
    and zeros between them."""
    out, at = ['\t.section\t".toc1","aw"', FILE_TOC_BASE + "= .+32768"], 0
    for offset, (lines, size) in sorted(zip(offsets, entries), key=lambda e: e[0]):
        if offset < at:
            raise ElfError("two entries of the file's own TOC overlap")
        if offset > at:
            out.append("\t.space %d" % (offset - at))
        out += lines
        at = offset + size
    return "\n".join(out + ['\t.section\t".text"', ""])


def apart_commands(stage: str, source: str, out_dir: str, flags: list[str], cell: str,
                   image: str | None) -> list[list[str]]:
    """The commands of a stage of the build of a file whose TOC entries are
    apart: "asm" compiles it to the compiler's assembly; "probe" assembles
    it with its entries split (`candidate-apart.s`) and links it with the
    entries one after another (`probe.lds`); "link" links it with each
    entry at its slot (`disc.lds`), and "relink" assembles it again
    first."""
    flags = ["-nostdinc", "-fno-builtin"] + flags
    if image:
        def tool(name):
            return "%s/%s/%s" % (CELL_IN_IMAGE, BIN, name)

        def at(name):
            return "/out/" + name
        src = "/src/" + os.path.basename(source)
    else:
        bindir = os.path.join(cell, *BIN.split("/"))

        def tool(name):
            return os.path.join(bindir, name)

        def at(name):
            return os.path.join(out_dir, name)
        src = source
    steps = {
        "asm": [[tool("ppu-lv2-gcc"), "-S"] + flags + ["-o", at("candidate.s"), src]],
        "probe": [[tool("ppu-lv2-gcc"), "-c"] + flags + ["-o", at("candidate.o"),
                                                        at("candidate-apart.s")],
                  [tool("ppu-lv2-ld"), "-T", at("probe.lds"), "-o", at("probe.elf"),
                   at("candidate.o")]],
        "link": [[tool("ppu-lv2-ld"), "-T", at("disc.lds"), "-o", at("disc.elf"),
                  at("candidate.o")]],
    }
    # the entries of a file's own TOC are laid in the assembly
    steps["relink"] = [steps["probe"][0]] + steps["link"]
    steps = steps[stage]
    if not image:
        return steps
    return [["docker", "run", "--rm",
             "-v", "%s:/src:ro" % os.path.abspath(os.path.dirname(source)),
             "-v", "%s:/out" % os.path.abspath(out_dir),
             "-v", "%s:%s:ro" % (os.path.abspath(cell), CELL_IN_IMAGE),
             image, "sh", "-c", " && ".join(" ".join(shlex.quote(a) for a in step)
                                            for step in steps)]]


def place_apart(data: bytes, slots: list[int], entries: int, pieces: int,
                retail) -> tuple[tuple[list[int], list[int]] | None, str]:
    """From a link that lays the entries and the pieces one after another
    (`data`), the slot of each entry and the address of each piece:
    ((slots, addresses), '') or (None, what failed).  An entry that holds
    a piece's address goes to the slot whose value, on the disc, is the
    address of the same bytes - the piece goes there -; another entry, to
    the slot that holds its value.  One slot each, every slot taken."""
    sections = elf_sections(data)
    for name, (_offset, _address, size) in sections.items():
        if size and (name in (b".toc", b".rodata") or (
                name.startswith(b".rodata.") and not re.fullmatch(rb"\.rodata\.l\d+", name))):
            return None, "TOC: the candidate writes data no label opens, in %s" % name.decode()
    values = []
    for k in range(entries):
        offset, _address, size = sections[b".toc.e%d" % k]
        values.append(data[offset:offset + size])
    return place_values(data, sections, values, slots, pieces, retail)


def place_values(data: bytes, sections: dict, values: list[bytes], slots: list[int], pieces: int,
                 retail) -> tuple[tuple[list[int], list[int]] | None, str]:
    """The slot of the entry that holds each of `values`, and the address
    of each piece of the read-only data (`place_apart`)."""
    entries = len(values)
    piece_at = {}
    for j in range(pieces):
        offset, address, size = sections[b".rodata.l%d" % j]
        piece_at[address] = (j, data[offset:offset + size])
    placed, addresses = [], [None] * pieces
    for k, value in enumerate(values):
        size = len(value)
        piece = piece_at.get(struct.unpack(">I", value)[0]) if size == 4 else None
        hits = []
        for slot in slots:
            held = retail.read_vaddr(slot, size)
            if piece is None:
                if held == value:
                    hits.append(slot)
                continue
            try:
                if retail.read_vaddr(struct.unpack(">I", held)[0], len(piece[1])) == piece[1]:
                    hits.append(slot)
            except Exception:
                continue
        if len(hits) != 1:
            what = ("the address of %d bytes of read-only data" % len(piece[1]) if piece
                    else value.hex().upper())
            return None, ("TOC entry %d of the candidate holds %s, which %s slot of the header "
                          "holds" % (k, what, "no" if not hits else "more than one"))
        placed.append(hits[0])
        if piece is not None:
            if addresses[piece[0]] is not None:
                return None, "TOC: two entries of the candidate hold the address of one piece"
            addresses[piece[0]] = struct.unpack(">I", retail.read_vaddr(hits[0], 4))[0]
    if len(set(placed)) != entries:
        return None, "TOC: two entries of the candidate hold the value of one slot"
    if None in addresses:
        return None, "TOC: the candidate writes read-only data no entry of the TOC holds"
    return (placed, addresses), ""


def past_reach(base: int) -> int:
    """The address where a first link lays the pieces of the read-only data:
    past the reach of the TOC base, where no entry is, on 16 bytes - the
    linker moves a piece to the alignment of its content, and an entry then
    holds an address that is not the start of its section."""
    return (base + 2 * TOC_REACH + 15) & ~15


def build_apart(claim: "Claim", script, source: str, out_dir: str,
                options: dict) -> tuple[tuple[list[int], list[int]] | None, str]:
    """Link disc.elf for a file whose TOC entries are apart: ((the slot of
    each entry the compiler writes, the address of each piece of its
    read-only data), '') or (None, what failed).  A first link lays the
    entries one after another, and the pieces, to read what each entry
    holds (`place_apart`); the file is then linked with each at its place.
    `script(slots, pieces)` writes the linker script of a placement - for
    the pieces, the address of the first and None for the ones that
    follow it."""
    def run(stage: str) -> str:
        log = ""
        for command in apart_commands(stage, source, out_dir, claim.flags, options["cell"],
                                      options["image"]):
            done = subprocess.run(command, capture_output=True, text=True)
            log += done.stdout + done.stderr
            if done.returncode != 0:
                return "compile/link failed: " + " ".join(log.split())[-200:]
        return ""
    slots = claim.slots["disc"]
    failed = run("asm")
    if failed:
        return None, failed
    with open(os.path.join(out_dir, "candidate.s"), encoding="utf-8") as handle:
        asm, count, pieces = split_entries(handle.read())
    if count != len(slots):
        return None, ("TOC: the header gives %d slots, the candidate writes %d entries"
                      % (len(slots), count))
    with open(os.path.join(out_dir, "candidate-apart.s"), "w", encoding="utf-8",
              newline="\n") as handle:
        handle.write(asm)
    probe = [slots[0] + 8 * k for k in range(count)]
    if probe[-1] - claim.toc["disc"] >= TOC_REACH:
        return None, "TOC: the entries do not fit after the first slot to read them"
    first_piece = past_reach(claim.toc["disc"])
    with open(os.path.join(out_dir, "probe.lds"), "w", encoding="utf-8", newline="\n") as handle:
        handle.write(script(probe, [first_piece] + [None] * (pieces - 1) if pieces else []))
    failed = run("probe")
    if failed:
        return None, failed
    with open(os.path.join(out_dir, "probe.elf"), "rb") as handle:
        data = handle.read()
    placement, failed = place_apart(data, slots, count, pieces, _WORKER["elf"]["disc"])
    if placement is None:
        return None, failed
    with open(os.path.join(out_dir, "disc.lds"), "w", encoding="utf-8", newline="\n") as handle:
        handle.write(script(*placement))
    failed = run("link")
    return (placement, "") if not failed else (None, failed)


def build_file_slots(claim: "Claim", script, source: str, out_dir: str,
                     options: dict) -> tuple[tuple[list[int], list[int], list[int]] | None, str]:
    """Link disc.elf for a file whose code reads entries of the file's own
    TOC that are not its first: ((the slot of each entry the compiler
    writes there, the address of each piece of its read-only data, the
    size of each entry), '') or (None, what failed).  The code counts an entry's displacement from the
    start of that TOC, in the assembler: the entries are laid in the
    compiler's assembly, one after another for a first link that reads what
    each holds, then each at the offset of its slot (`laid_file_toc`)."""
    def run(stage: str) -> str:
        log = ""
        for command in apart_commands(stage, source, out_dir, claim.flags, options["cell"],
                                      options["image"]):
            done = subprocess.run(command, capture_output=True, text=True)
            log += done.stdout + done.stderr
            if done.returncode != 0:
                return "compile/link failed: " + " ".join(log.split())[-200:]
        return ""

    def write(name: str, text: str) -> None:
        with open(os.path.join(out_dir, name), "w", encoding="utf-8", newline="\n") as handle:
            handle.write(text)
    slots, start = claim.file_slots["disc"], claim.file_toc["disc"]
    failed = run("asm")
    if failed:
        return None, failed
    try:
        with open(os.path.join(out_dir, "candidate.s"), encoding="utf-8") as handle:
            asm, entries, pieces = split_file_toc(handle.read())
    except ElfError as error:
        return None, "file TOC: %s" % error
    if len(entries) != len(slots):
        return None, ("file TOC: the header gives %d slots, the candidate writes %d entries"
                      % (len(slots), len(entries)))
    offsets = [sum(size for _lines, size in entries[:k]) for k in range(len(entries))]
    write("candidate-apart.s", laid_file_toc(entries, offsets) + asm)
    first_piece = past_reach(claim.toc["disc"])
    write("probe.lds", script([first_piece] + [None] * (pieces - 1) if pieces else []))
    failed = run("probe")
    if failed:
        return None, failed
    with open(os.path.join(out_dir, "probe.elf"), "rb") as handle:
        data = handle.read()
    sections = elf_sections(data)
    if any(size and name.startswith(b".rodata") and not re.fullmatch(rb"\.rodata\.l\d+", name)
           for name, (_offset, _address, size) in sections.items()):
        return None, "file TOC: the candidate writes read-only data no label opens"
    at = sections[b".toc1"][0]
    values = [data[at + offset:at + offset + size]
              for offset, (_lines, size) in zip(offsets, entries)]
    placement, failed = place_values(data, sections, values, slots, pieces, _WORKER["elf"]["disc"])
    if placement is None:
        return None, failed
    try:
        write("candidate-apart.s",
              laid_file_toc(entries, [slot - start for slot in placement[0]]) + asm)
    except ElfError as error:
        return None, "file TOC: %s" % error
    write("disc.lds", script(placement[1]))
    failed = run("relink")
    sizes = [size for _lines, size in entries]
    return (placement + (sizes,), "") if not failed else (None, failed)


def split_strings(asm: str) -> tuple[str, int]:
    """The compiler's assembly with each string literal - what a label of a
    `.rodata.str` section opens - in a section of its own, `.rodata.l<j>`,
    and the number of them."""
    out, pieces = [], 0
    current, previous = ".text", ".text"
    for line in asm.split("\n"):
        found = SECTION.match(line)
        if found:
            current, previous = found.group(1), current
        elif line.strip() == ".previous":
            current, previous = previous, current
        elif line.strip() in (".text", ".data"):
            current, previous = line.strip(), current
        elif LOCAL_LABEL.match(line) and (current.startswith(".rodata.str")
                                          or re.fullmatch(r"\.rodata\.l\d+", current)):
            out.append('\t.section\t".rodata.l%d","a"' % pieces)
            current, previous = ".rodata.l%d" % pieces, current
            pieces += 1
        out.append(line)
    return "\n".join(out), pieces


def place_strings(linked: bytes, holders: list[str], pieces: int,
                  retail) -> tuple[list[int] | None, str]:
    """From a link of a whole file with its sections `holders` at their
    addresses and its strings anywhere (`linked`), the address of each
    string on the disc, which the words of these sections that hold it
    give: (addresses, '') or (None, what failed)."""
    sections = elf_sections(linked)
    opened = {sections[b".rodata.l%d" % j][1]: j for j in range(pieces)}
    addresses: list[int | None] = [None] * pieces
    for name in holders:
        offset, start, size = sections.get(name.encode(), (0, 0, 0))
        for at in range(0, size - 3, 4):
            piece = opened.get(struct.unpack_from(">I", linked, offset + at)[0])
            if piece is None:
                continue
            held = struct.unpack(">I", retail.read_vaddr(start + at, 4))[0]
            if addresses[piece] not in (None, held):
                return None, ("strings: two words of the disc that hold string %d of the candidate "
                              "give it two addresses" % piece)
            addresses[piece] = held
    if None in addresses:
        return None, "strings: no word of the file's data holds string %d of the candidate" % (
            addresses.index(None))
    return addresses, ""


def shared_ends(addresses: list[int], sizes: list[int]) -> dict[int, tuple[int, int]]:
    """The strings that lie inside another one, at their addresses: string
    -> (the other one, the offset there)."""
    out = {}
    for j, at in enumerate(addresses):
        around = [(start, k) for k, start in enumerate(addresses) if start < at < start + sizes[k]]
        if around:
            start, k = min(around)      # the longest: the others may be ends of it
            out[j] = (k, at - start)
    return out


def join_ends(asm: str, shared: dict[int, tuple[int, int]]) -> str:
    """The split assembly (`split_strings`) with each string of `shared` as
    the end of the other one: the linker of the disc kept one copy of the
    two.  Its label stands for its offset in the other, and its own section
    goes."""
    label = re.compile(r'\t\.section\t"\.rodata\.l(\d+)","a"')
    lines = asm.split("\n")
    names = {int(found.group(1)): lines[i + 1].rstrip()[:-1]
             for i, found in ((i, label.fullmatch(line)) for i, line in enumerate(lines)) if found}
    out, skipping = [], False
    for line in lines:
        found = label.fullmatch(line)
        if found and int(found.group(1)) in shared:
            j = int(found.group(1))
            other, offset = shared[j]
            out.append("\t.set\t%s,%s+%d" % (names[j], names[other], offset))
            # the section the string stood in goes on, without the string
            out.append('\t.section\t".rodata.l%d","a"' % other)
            skipping = True
            continue
        if skipping and (SECTION.match(line) or line.strip() in (".text", ".data", ".previous")):
            skipping = False
        if not skipping:
            out.append(line)
    return "\n".join(out)


def build_whole(claim: "Claim", script, source: str, out_dir: str,
                options: dict) -> tuple[list[int] | None, str]:
    """Link disc.elf for a whole file: (the address of each of its strings,
    '') or (None, what failed).  Its TOC entries are one run and each of its
    sections of data lies at the address the header gives; the disc's linker
    kept one copy of a string several files write, so a string lies where the
    words that hold it say.  A first link reads which words those are.
    `script(pieces)` writes the linker script of a placement of the strings;
    one the disc's linker kept as the end of another (None there) follows it."""
    def run(stage: str) -> str:
        log = ""
        for command in apart_commands(stage, source, out_dir, claim.flags, options["cell"],
                                      options["image"]):
            done = subprocess.run(command, capture_output=True, text=True)
            log += done.stdout + done.stderr
            if done.returncode != 0:
                return "compile/link failed: " + " ".join(log.split())[-200:]
        return ""

    def write(name: str, text: str) -> None:
        with open(os.path.join(out_dir, name), "w", encoding="utf-8", newline="\n") as handle:
            handle.write(text)
    failed = run("asm")
    if failed:
        return None, failed
    with open(os.path.join(out_dir, "candidate.s"), encoding="utf-8") as handle:
        asm, pieces = split_strings(handle.read())
    write("candidate-apart.s", asm)
    first_piece = past_reach(claim.toc["disc"])
    write("probe.lds", script([first_piece] + [None] * (pieces - 1) if pieces else []))
    failed = run("probe")
    if failed:
        return None, failed
    with open(os.path.join(out_dir, "probe.elf"), "rb") as handle:
        linked = handle.read()
    for name, (_offset, _address, size) in elf_sections(linked).items():
        named = name.decode()
        if not size or not named.startswith((".opd", ".rodata", ".data", ".sdata", ".bss", ".toc")):
            continue
        if named == ".toc":
            if "disc" not in claim.slot:
                return None, "TOC: the candidate writes entries, the header gives no slot"
        elif named not in claim.data and not re.fullmatch(r"\.rodata\.l\d+", named):
            return None, "data: the candidate writes %s, which the header does not place" % named
    addresses, failed = place_strings(linked, [".toc"] + sorted(claim.data), pieces,
                                      _WORKER["elf"]["disc"])
    if addresses is None:
        return None, failed
    held = [elf_sections(linked)[b".rodata.l%d" % j] for j in range(pieces)]
    shared = shared_ends(addresses, [size for _offset, _address, size in held])
    for j in shared:
        offset, _address, size = held[j]
        if _WORKER["elf"]["disc"].read_vaddr(addresses[j], size) != linked[offset:offset + size]:
            return None, "strings: the disc holds another string than %d at 0x%X" % (j, addresses[j])
    write("candidate-apart.s", join_ends(asm, shared))
    write("disc.lds", script([None if j in shared else at for j, at in enumerate(addresses)]))
    failed = run("relink")
    addresses = [None if j in shared else at for j, at in enumerate(addresses)]
    return (addresses, "") if not failed else (None, failed)


def check_whole(claim: Claim, linked: str, addresses: list[int]) -> str:
    """'' when the linked data of a whole file is the disc's: its TOC base,
    its TOC entries, each of its sections of data and each of its strings,
    byte for byte."""
    retail = _WORKER["elf"]["disc"]
    base = _WORKER["bases"]["disc"].get(claim.disc)
    if base != claim.toc["disc"]:
        return ("TOC base: the header says 0x%X, the module descriptor %s"
                % (claim.toc["disc"], "nothing" if base is None else "0x%X" % base))
    with open(linked, "rb") as handle:
        data = handle.read()
    sections = elf_sections(data)
    wanted = dict(claim.data)
    if "disc" in claim.slot:
        wanted[".toc"] = claim.slot["disc"]
    for name, at in sorted(wanted.items()):
        offset, address, size = sections.get(name.encode(), (0, None, 0))
        if address != at or not size:
            return "data: the header places %s at 0x%X, the candidate has none there" % (name, at)
        held = retail.read_vaddr(at, size)
        for index in range(0, size, 4):
            if held[index:index + 4] != data[offset + index:offset + min(index + 4, size)]:
                return ("%s: difference at 0x%X: the retail holds %s, the candidate %s"
                        % (name, at + index, held[index:index + 4].hex().upper(),
                           data[offset + index:offset + min(index + 4, size)].hex().upper()))
    return check_pieces(data, addresses, retail)


def reads_toc(code: bytes) -> bool:
    """Whether a load or a store of `code` is based on the TOC pointer, r2."""
    return any(word >> 26 >= 32 and word >> 16 & 31 == 2
               for word in struct.unpack(">%dI" % (len(code) // 4), code))


def toc_entries(path: str) -> tuple[int, bytes] | None:
    """The address and the bytes of a linked candidate's TOC entries."""
    with open(path, "rb") as handle:
        data = handle.read()
    try:
        offset, address, size = text_section(data, b".toc")
    except ElfError:
        return None
    return address, data[offset:offset + size]


def toc_runs(path: str) -> list[tuple[int, bytes]]:
    """The address and the bytes of each run of a linked candidate's TOC
    entries: its `.toc`, or each entry placed at a slot of its own
    (`.toc.e<k>`, entries apart)."""
    with open(path, "rb") as handle:
        data = handle.read()
    sections = elf_sections(data)
    return [(address, data[offset:offset + size])
            for name, (offset, address, size) in sorted(sections.items())
            if size and (name == b".toc" or re.fullmatch(rb"\.toc\.e\d+", name))]


def compare_toc(retail: bytes, entries: bytes, slot: int) -> str:
    """'' when the linked entries hold what the retail TOC holds there."""
    for index in range(0, len(entries), 4):
        if retail[index:index + 4] != entries[index:index + 4]:
            return ("TOC entry at 0x%X: the retail holds %s, the candidate %s"
                    % (slot + index, retail[index:index + 4].hex().upper(),
                       entries[index:index + 4].hex().upper()))
    return ""


def link_step(path: str, stubs: frozenset[int], section: bytes = b".text") -> bytes:
    """Apply the call rule to a linked candidate's code section, in place;
    return its code."""
    with open(path, "rb") as handle:
        data = bytearray(handle.read())
    offset, base, size = text_section(bytes(data), section)
    words = list(struct.unpack_from(">%dI" % (size // 4), data, offset))
    if apply_link_rule(words, base, stubs):
        struct.pack_into(">%dI" % len(words), data, offset, *words)
        with open(path, "wb") as handle:
            handle.write(bytes(data))
    return bytes(data[offset:offset + size])


def stub_set(elf: PpuElf, first_function: int) -> frozenset[int]:
    """The stubs of the text segment that holds the first function of the
    build's published catalogue, the calls through which restore the TOC:
    the TOC-adjusting stubs - the table before that function, and the
    groups the linker put between the functions - and the import stubs of
    the system libraries."""
    segment = elf.segment_for(first_function)
    if segment is None:
        raise ElfError("the catalogue's first address is not in a segment")
    return frozenset(stub_table(elf, segment.vaddr, segment.vaddr + segment.filesz, imports=True))


def first_catalogue_address(path: str) -> int:
    with open(path, encoding="utf-8") as handle:
        return min(int(line.split("\t", 1)[0], 16) for line in handle if line.startswith("0x"))


# ---------------------------------------------------------------- the compiler
def compile_commands(source: str, out_dir: str, flags: list[str], links: dict[str, str],
                     cell: str, image: str | None) -> list[list[str]]:
    """The commands that compile the file once and link it once per build.

    `links` maps an output name to its linker script, both in `out_dir`."""
    compile_flags = ["-c", "-nostdinc", "-fno-builtin"] + flags
    if image:
        steps = ["%s/%s/ppu-lv2-gcc %s -o /out/candidate.o /src/%s"
                 % (CELL_IN_IMAGE, BIN, " ".join(shlex.quote(f) for f in compile_flags),
                    shlex.quote(os.path.basename(source)))]
        for output, script in links.items():
            steps.append("%s/%s/ppu-lv2-ld -T /out/%s -o /out/%s /out/candidate.o"
                         % (CELL_IN_IMAGE, BIN, shlex.quote(script), shlex.quote(output)))
        return [["docker", "run", "--rm",
                 "-v", "%s:/src:ro" % os.path.abspath(os.path.dirname(source)),
                 "-v", "%s:/out" % os.path.abspath(out_dir),
                 "-v", "%s:%s:ro" % (os.path.abspath(cell), CELL_IN_IMAGE),
                 image, "sh", "-c", " && ".join(steps)]]
    bindir = os.path.join(cell, *BIN.split("/"))
    obj = os.path.join(out_dir, "candidate.o")
    commands = [[os.path.join(bindir, "ppu-lv2-gcc")] + compile_flags + ["-o", obj, source]]
    for output, script in links.items():
        commands.append([os.path.join(bindir, "ppu-lv2-ld"), "-T", os.path.join(out_dir, script),
                         "-o", os.path.join(out_dir, output), obj])
    return commands


# ---------------------------------------------------------------- the gate
def compare_code(retail: bytes, code: bytes, address: int, size: int) -> str:
    """'match: ...' or the first difference, in the words of compare_body."""
    if len(code) != size:
        return "size: the linked body is %d bytes, the claim says %d" % (len(code), size)
    for index in range(size):
        if retail[index] != code[index]:
            return "difference at 0x%X (+%d bytes in)" % (address + index, index)
    return "match: %d bytes at 0x%X" % (size, address)


_WORKER: dict = {}


def _init(options: dict, stubs: dict) -> None:
    _WORKER["options"] = options
    _WORKER["stubs"] = stubs
    _WORKER["elf"] = {}
    _WORKER["bases"] = {}
    for build, path in options["elf"].items():
        with open(path, "rb") as handle:
            _WORKER["elf"][build] = PpuElf(handle.read(), path)
        _WORKER["bases"][build] = dict(descriptor(_WORKER["elf"][build]))


def gate(claims: list[Claim]) -> list[dict]:
    """Compile the file of `claims` once, link it once per build, and
    compare each claimed function on each build it names.  A file claims
    one function, or several by symbol (`parse_claims`)."""
    first = claims[0]
    options = dict(_WORKER["options"], cell=_WORKER["options"]["cells"][first.compiler])
    by_symbol = first.symbol is not None
    builds = [b for b in BUILDS
              if b in _WORKER["elf"] and any(c.address(b) is not None for c in claims)]
    results = []
    for claim in claims:
        result = {"file": claim.file, "symbol": claim.symbol, "disc": claim.disc,
                  "package": claim.package}
        for build in BUILDS:
            if claim.address(build) is None:
                result[build + "_result"] = "not claimed"
            elif build not in _WORKER["elf"]:
                result[build + "_result"] = "not run: no executable"
        results.append(result)
    out_dir = tempfile.mkdtemp(prefix="verify-bodies-")
    apart, apart_failed = None, ""
    try:
        links = {}
        source = os.path.join(options["src"], first.file)
        log = ""
        staged = bool(first.slots or first.file_slots)
        if first.file_slots:
            builds = [b for b in builds if b == "disc"]
            at = next(c for c in claims if c.address("disc") is not None)
            blocks = ([(c.symbol, c.address("disc"), c.size) for c in claims] if by_symbol else None)
            apart, apart_failed = build_file_slots(
                first, lambda pieces: linker_script(
                    at.address("disc"), first.symbols("disc"), first.toc["disc"],
                    first.slot["disc"], blocks, None,
                    {a: d for a, (_c, d) in first.descriptors.items()},
                    first.file_toc["disc"], None, pieces), source, out_dir, options)
        if first.data and "disc" in builds:
            # a whole file: its data is the disc's, and a function of it the
            # package is claimed for too is linked there alone
            placed_disc = [c for c in claims if c.address("disc") is not None]
            apart, apart_failed = build_whole(
                first, lambda pieces: linker_script(
                    placed_disc[0].disc, first.symbols("disc"), first.toc["disc"],
                    first.slot.get("disc"), [(c.symbol, c.disc, c.size) for c in placed_disc], None,
                    {a: d for a, (_c, d) in first.descriptors.items()}, None, None, pieces,
                    data=first.data, placed=first.placed), source, out_dir, options)
        if first.slots:
            # entries apart: the disc only, built in stages (build_apart)
            builds = [b for b in builds if b == "disc"]
            placed = [c for c in claims if c.address("disc") is not None]

            def script(slots: list[int], pieces: list[int | None]) -> str:
                sections = ([(c.symbol, c.address("disc"), c.size) for c in placed]
                            if by_symbol else None)
                return linker_script(placed[0].address("disc"), first.symbols("disc"),
                                     first.toc["disc"], None, sections, None,
                                     {a: d for a, (_c, d) in first.descriptors.items()},
                                     None, slots, pieces, first.bss)
            if builds:
                apart, apart_failed = build_apart(first, script, source, out_dir, options)
        plain = [b for b in builds if not (staged or first.data and b == "disc")]
        for build in plain:
            placed = [c for c in claims if c.address(build) is not None]
            sections = ([(c.symbol, c.address(build), c.size) for c in placed]
                        if by_symbol else None)
            script = "%s.lds" % build
            with open(os.path.join(out_dir, script), "w", encoding="utf-8",
                      newline="\n") as handle:
                handle.write(linker_script(placed[0].address(build), first.symbols(build),
                                           first.toc.get(build), first.slot.get(build), sections,
                                           first.strings.get(build),
                                           {a: d for a, (_c, d) in first.descriptors.items()}
                                           if build == "disc" else None,
                                           first.file_toc.get(build), alone=bool(first.data)))
            links["%s.elf" % build] = script
        for command in (compile_commands(source, out_dir, first.flags, links,
                                         options["cell"], options["image"])
                        if plain else ()):
            done = subprocess.run(command, capture_output=True, text=True)
            log += done.stdout + done.stderr
            if done.returncode != 0:
                break
        for build in builds:
            linked = os.path.join(out_dir, "%s.elf" % build)
            for claim, result in zip(claims, results):
                address = claim.address(build)
                if address is None:
                    continue
                whole = bool(first.data) and build == "disc"
                if (staged or whole) and apart is None:
                    result[build + "_result"] = apart_failed
                    continue
                if not os.path.exists(linked):
                    result[build + "_result"] = "compile/link failed: " + " ".join(log.split())[-200:]
                    continue
                section = (".text." + claim.symbol).encode() if by_symbol else b".text"
                try:
                    code = link_step(linked, _WORKER["stubs"][build], section)
                except ElfError:
                    result[build + "_result"] = "the link has no section %s" % section.decode()
                    continue
                retail = _WORKER["elf"][build].read_vaddr(address, claim.size)
                outcome = compare_code(retail, code, address, claim.size)
                if outcome.startswith("match:") and first.data:
                    if whole:
                        outcome = check_whole(claim, linked, apart) or (
                            outcome + ", and its file's data: " + ", ".join(
                                "%s at 0x%X" % (name, at) for name, at in sorted(
                                    list(first.data.items())
                                    + [(".toc", at) for at in first.slot.values()])))
                    elif reads_toc(code):
                        outcome = "TOC: a whole file's entries are placed on the disc only"
                elif outcome.startswith("match:") and build in claim.toc and first.slots:
                    outcome = check_toc(claim, build, address, linked, apart) or (
                        outcome + ", and its TOC entries at %s" % ", ".join(
                            "0x%X" % s for s in sorted(apart[0])))
                    if apart[1] and outcome.startswith("match:"):
                        outcome += ", and its strings at %s" % ", ".join(
                            "0x%X" % s for s in sorted(apart[1]))
                elif outcome.startswith("match:") and build in claim.toc:
                    outcome = check_toc(claim, build, address, linked) or (
                        outcome + ", and its TOC entries at 0x%X" % claim.slot[build])
                if outcome.startswith("match:") and claim.descriptors and build == "disc":
                    outcome = check_descriptors(claim) or outcome
                if outcome.startswith("match:") and build in claim.strings:
                    outcome = check_strings(claim, build, linked) or (
                        outcome + ", and its strings at 0x%X" % claim.strings[build])
                if outcome.startswith("match:") and claim.file_slots:
                    outcome = check_file_slots(claim, linked, apart) or (
                        outcome + ", and its file's TOC entries at %s" % ", ".join(
                            "0x%X" % s for s in sorted(apart[0])))
                    if apart[1] and outcome.startswith("match:"):
                        outcome += ", and its strings at %s" % ", ".join(
                            "0x%X" % s for s in sorted(apart[1]))
                elif outcome.startswith("match:") and build in claim.file_toc:
                    outcome = check_file_toc(claim, build, linked) or (
                        outcome + ", and its file's TOC at 0x%X" % claim.file_toc[build])
                result[build + "_result"] = outcome
            if options["keep"] and os.path.exists(linked):
                stem = os.path.splitext(first.file)[0]
                suffix = ".disc.elf" if build == "disc" else ".elf"
                shutil.copyfile(linked, os.path.join(options["keep"], stem + suffix))
    finally:
        shutil.rmtree(out_dir, ignore_errors=True)
    return results


def check_bss(retail: PpuElf, linked: PpuElf, obj: tuple[str, int, int]) -> str:
    """Verify a single object's placement, without claiming any file bytes."""
    name, address, size = obj
    segment = retail.segment_for(address)
    if (segment is None or not (segment.flags & 2) or address < segment.vaddr + segment.filesz
            or address + size > segment.vaddr + segment.memsz):
        return "BSS: object outside the disc's writable zero-fill range"
    section = linked.section(".bss")
    required = SHF_ALLOC | SHF_WRITE
    if (section is None or section.type != SHT_NOBITS or section.addr != address
            or section.size != size or section.flags & required != required):
        return "BSS: the linked section differs in kind, address or size"
    objects = [s for s in linked.symbols() if s.name == name]
    if (len(objects) != 1 or objects[0].type != STT_OBJECT or objects[0].shndx != section.index
            or (objects[0].value, objects[0].size) != (address, size)):
        return "BSS: the section does not hold the claimed object"
    return ""


def check_toc(claim: Claim, build: str, address: int, linked: str,
              apart: tuple[list[int], list[int]] | None = None) -> str:
    """'' when the claimed TOC base is the module descriptor's and the
    linked TOC entries hold what the retail holds at the slot - at their
    slots, for entries apart, and the pieces of the read-only data what it
    holds at the addresses the entries hold."""
    base = _WORKER["bases"][build].get(address)
    if base != claim.toc[build]:
        return ("TOC base: the header says 0x%X, the module descriptor %s"
                % (claim.toc[build], "nothing" if base is None else "0x%X" % base))
    if apart is not None:
        with open(linked, "rb") as handle:
            data = handle.read()
        retail = _WORKER["elf"][build]
        if claim.bss:
            problem = check_bss(retail, PpuElf(data), claim.bss)
            if problem:
                return problem
            if not any(retail.read_vaddr(at, 4) == struct.pack(">I", claim.bss[1])
                       for at in apart[0]):
                return "BSS: no claimed slot holds the object's address"
        for k, at in enumerate(apart[0]):
            offset, address_k, size = text_section(data, b".toc.e%d" % k)
            if address_k != at:
                return "TOC entry %d is linked at 0x%X, its slot is 0x%X" % (k, address_k, at)
            problem = compare_toc(retail.read_vaddr(at, size), data[offset:offset + size], at)
            if problem:
                return problem
        return check_pieces(data, apart[1], retail)
    entries = toc_entries(linked)
    if entries is None or not entries[1]:
        return "TOC: the header gives a slot, the candidate has no TOC entry"
    retail = _WORKER["elf"][build].read_vaddr(entries[0], len(entries[1]))
    return compare_toc(retail, entries[1], entries[0])


def check_pieces(data: bytes, addresses: list[int], retail) -> str:
    """'' when each piece of the read-only data is linked at its address and
    holds what the retail holds there."""
    for j, at in enumerate(addresses):
        if at is None:                  # the end of another one, compared before the link
            continue
        offset, address_j, size = text_section(data, b".rodata.l%d" % j)
        if address_j != at:
            return "string %d is linked at 0x%X, the disc's is at 0x%X" % (j, address_j, at)
        piece = data[offset:offset + size]
        held = retail.read_vaddr(at, size)
        for index in range(size):
            if held[index] != piece[index]:
                return "strings: difference at 0x%X (+%d bytes in)" % (at + index, index)
    return ""


def check_file_slots(claim: Claim, linked: str,
                     placement: tuple[list[int], list[int], list[int]]) -> str:
    """'' when the file's own TOC is linked at its start and each entry the
    compiler writes there, at its slot, holds what the retail holds, and
    each piece of the read-only data what it holds at its address."""
    with open(linked, "rb") as handle:
        data = handle.read()
    retail = _WORKER["elf"]["disc"]
    offset, address, size = text_section(data, b".toc1")
    if address != claim.file_toc["disc"] or not size:
        return "file TOC: the header places it, the candidate has none"
    for at, width in zip(placement[0], placement[2]):
        entry = data[offset + at - address:offset + at - address + width]
        held = retail.read_vaddr(at, width)
        if entry != held:
            return ("file TOC: the entry at 0x%X: the retail holds %s, the candidate %s"
                    % (at, held.hex().upper(), entry.hex().upper()))
    return check_pieces(data, placement[1], retail)


def check_descriptors(claim: Claim) -> str:
    """'' when each descriptor the header gives is the function's on the
    disc: its first word the function's code, its second a TOC base."""
    elf, bases = _WORKER["elf"]["disc"], set(_WORKER["bases"]["disc"].values())
    for alias, (code, desc) in sorted(claim.descriptors.items()):
        words = elf.read_vaddr(desc, 8)
        if int.from_bytes(words[:4], "big") != code or int.from_bytes(words[4:], "big") not in bases:
            return ("descriptor: the disc's at 0x%X is not the one of `%s` at 0x%X"
                    % (desc, alias, code))
    return ""


def check_strings(claim: Claim, build: str, linked: str) -> str:
    """'' when the file's linked read-only data lie at the claimed address
    and hold what the retail holds there: the strings, byte for byte."""
    with open(linked, "rb") as handle:
        data = handle.read()
    try:
        offset, address, size = text_section(data, b".rodata")
    except ElfError:
        return "strings: the header gives their address, the candidate has none"
    if address != claim.strings[build] or not size:
        return "strings: the header gives their address, the candidate has none"
    linked_bytes = data[offset:offset + size]
    retail = _WORKER["elf"][build].read_vaddr(address, size)
    for index in range(size):
        if retail[index] != linked_bytes[index]:
            return ("strings: difference at 0x%X (+%d bytes in)" % (address + index, index))
    return ""


def check_file_toc(claim: Claim, build: str, linked: str) -> str:
    """'' when the file's own TOC is linked at the claimed address and its
    entries hold what the retail holds there, byte for byte: the
    addresses of its globals and its float constants."""
    with open(linked, "rb") as handle:
        data = handle.read()
    try:
        offset, address, size = text_section(data, b".toc1")
    except ElfError:
        address, size = None, 0
    if address != claim.file_toc[build] or not size:
        return "file TOC: the header places it, the candidate has none"
    linked_bytes = data[offset:offset + size]
    retail = _WORKER["elf"][build].read_vaddr(address, size)
    for index in range(size):
        if retail[index] != linked_bytes[index]:
            return "file TOC: difference at 0x%X (+%d bytes in)" % (address + index, index)
    return ""


def status(value: str) -> str:
    """One word for a result: match, not claimed, not run or FAIL."""
    if value.startswith("match:"):
        return "match"
    if value == "not claimed":
        return value
    if value.startswith("not run"):
        return "not run"
    return "FAIL"


# ---------------------------------------------------------------- the table
def read_table(path: str) -> dict[int, tuple[int | None, str, str, str]]:
    """package address -> (disc address or None, alias, role, evidence)"""
    rows = {}
    with open(path, encoding="utf-8") as handle:
        for line in handle:
            if not line.startswith("0x"):
                continue
            package, disc, alias, role, evidence = line.rstrip("\n").split("\t")
            rows[int(package, 16)] = (None if disc == "-" else int(disc, 16), alias, role, evidence)
    return rows


def check_table(claims: list[Claim], rows: dict, complete: bool) -> list[str]:
    """The claims against config/package-to-disc.tsv."""
    problems = []
    placed = {disc: package for package, (disc, *_rest) in rows.items() if disc is not None}
    for claim in claims:
        if claim.package is None:
            if claim.disc in placed:
                problems.append("%s: the table places 0x%X in the package at 0x%X, the header claims the disc only"
                                % (claim.file, claim.disc, placed[claim.disc]))
            continue
        row = rows.get(claim.package)
        if row is None:
            problems.append("%s: no row for the package address 0x%X" % (claim.file, claim.package))
        elif row[0] != claim.disc or row[3] != "body-gate":
            problems.append("%s: the row of 0x%X says %s (%s), the header 0x%X"
                            % (claim.file, claim.package, "-" if row[0] is None else "0x%X" % row[0],
                               row[3], claim.disc))
        for alias, (disc, package) in sorted(claim.callees.items()):
            if package is None:
                continue
            callee = rows.get(package)
            if callee is None or callee[0] != disc:
                problems.append("%s: the callee %s at 0x%X is not placed at 0x%X by the table"
                                % (claim.file, alias, package, disc))
    if complete:
        claimed = {c.package for c in claims if c.package is not None}
        for package, (_disc, alias, _role, evidence) in sorted(rows.items()):
            if evidence == "body-gate" and package not in claimed:
                problems.append("the table's body-gate row 0x%X (%s) is claimed by no file" % (package, alias))
    return problems


# ---------------------------------------------------------------- main
def main(argv: list[str] | None = None) -> int:
    for stream in (sys.stdout, sys.stderr):
        try:
            stream.reconfigure(encoding="utf-8", errors="replace")
        except (AttributeError, ValueError):  # pragma: no cover
            pass
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("files", nargs="*", help="files of src/text to run (default: all)")
    parser.add_argument("--cell", default=os.environ.get("RAC6_CELL"),
                        help="the compiler's root, holding %s (or RAC6_CELL)" % BIN)
    parser.add_argument("--cell-402", default=os.environ.get("RAC6_CELL_402"),
                        help="the second compiler's root (GCC 4.0.2), for the files that name it "
                             "(or RAC6_CELL_402)")
    parser.add_argument("--docker", default=os.environ.get("RAC6_DOCKER_IMAGE"),
                        help="an image that runs the compiler (or RAC6_DOCKER_IMAGE)")
    parser.add_argument("--disc", default=os.environ.get("RAC6_DISC_ELF", DEFAULT_ELF["disc"]),
                        help="the disc's rebuilt PPU ELF (or RAC6_DISC_ELF)")
    parser.add_argument("--package", default=os.environ.get("RAC6_PACKAGE_ELF", DEFAULT_ELF["package"]),
                        help="the package's rebuilt PPU ELF (or RAC6_PACKAGE_ELF)")
    parser.add_argument("--disc-only", action="store_true",
                        help="run the disc alone, without the package's executable")
    parser.add_argument("--jobs", type=int, default=4, help="files run at once")
    parser.add_argument("--src", default=SRC, help="the directory of the sources (default: src/text)")
    parser.add_argument("--keep", help="keep the linked candidates in this directory")
    parser.add_argument("--tsv", help="write the results to this file")
    args = parser.parse_args(argv)

    if not args.cell:
        print("error: give the compiler's root with --cell or RAC6_CELL", file=sys.stderr)
        return 2
    if not args.docker and not os.path.isfile(os.path.join(args.cell, *BIN.split("/"), "ppu-lv2-gcc")):
        print("error: no %s/ppu-lv2-gcc under --cell (with --docker the compiler runs in the image)"
              % BIN, file=sys.stderr)
        return 2
    names = sorted(n for n in os.listdir(args.src) if is_source(n))
    if args.files:
        wanted = {os.path.basename(f) for f in args.files}
        unknown = sorted(wanted - set(names))
        if unknown:
            print("error: not in %s: %s" % (args.src, ", ".join(unknown)), file=sys.stderr)
            return 2
        names = [n for n in names if n in wanted]

    claims, problems = read_claims(args.src, names)
    cells = {MAIN_COMPILER: args.cell, SECOND_COMPILER: args.cell_402}
    for version, root in cells.items():
        named = [c.file for c in claims if c.compiler == version]
        if named and not root:
            print("error: %s names GCC %s: give its root with %s" % (named[0], version,
                                                                    ROOTS[version]), file=sys.stderr)
            return 2
    whole = not args.files and os.path.abspath(args.src) == os.path.abspath(SRC)
    problems += check_table(claims, read_table(TABLE), complete=whole)

    # A disc-only selection has no package placements to link or compare.
    elf_paths = {"disc": args.disc}
    if not args.disc_only and any(c.package is not None for c in claims):
        elf_paths["package"] = args.package
    for build, path in elf_paths.items():
        if not os.path.isfile(path):
            print("error: the %s's executable is not at %s" % (build, path), file=sys.stderr)
            return 2
    if args.keep:
        os.makedirs(args.keep, exist_ok=True)

    try:
        stubs = {}
        for build, path in elf_paths.items():
            with open(path, "rb") as handle:
                elf = PpuElf(handle.read(), path)
            stubs[build] = stub_set(elf, first_catalogue_address(CATALOGUES[build]))
    except (OSError, ElfError) as exc:
        print("error: %s" % exc, file=sys.stderr)
        return 2

    options = {"cells": cells, "image": args.docker, "keep": args.keep, "elf": elf_paths,
               "src": args.src}
    results = []
    with ProcessPoolExecutor(max_workers=max(1, args.jobs), initializer=_init,
                             initargs=(options, stubs)) as pool:
        files = {}
        for claim in claims:
            files.setdefault(claim.file, []).append(claim)
        for row in (r for rows in pool.map(gate, files.values()) for r in rows):
            results.append(row)
            print("%-24s disc 0x%06X %-6s package %-9s %s" % (
                row["file"] if row["symbol"] is None else "%s %s" % (row["file"], row["symbol"]),
                row["disc"], status(row["disc_result"]),
                "0x%06X" % row["package"] if row["package"] is not None else "-",
                status(row["package_result"])), flush=True)
            for build in BUILDS:
                if status(row[build + "_result"]) == "FAIL":
                    print("    %s: %s" % (build, row[build + "_result"]), flush=True)

    if args.tsv:
        with open(args.tsv, "w", encoding="utf-8", newline="\n") as out:
            out.write("file\tdisc\tdisc_result\tpackage\tpackage_result\n")
            for row in results:
                out.write("%s\t0x%X\t%s\t%s\t%s\n" % (
                    row["file"], row["disc"], row["disc_result"],
                    "-" if row["package"] is None else "0x%X" % row["package"], row["package_result"]))

    disc_ok = sum(1 for r in results if r["disc_result"].startswith("match:"))
    package_claims = [r for r in results if r["package"] is not None and "package" in elf_paths]
    package_ok = sum(1 for r in package_claims if r["package_result"].startswith("match:"))
    for problem in problems:
        print("claim: %s" % problem)
    print("\ndisc: %d/%d match   package: %d/%d claimed match   claims: %d problem(s)"
          % (disc_ok, len(results), package_ok, len(package_claims), len(problems)))
    ok = disc_ok == len(results) and package_ok == len(package_claims) and not problems
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
