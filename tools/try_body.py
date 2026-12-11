#!/usr/bin/env python3
"""Try one source against the retail bytes, and show where it differs.

The inner loop of the method, not the gate: a draft is compiled, linked at
its retail address with its callees placed, given the link step, and
compared word by word with the retail bytes.  Every word is shown, the
differing ones marked and classed, so that the next attempt knows *what*
differs and not only where.

    python tools/try_body.py <file.c> [--build disc|package]
        [--address 0x6D9344] [--size 36] [--flags="-O2 -falign-functions=4"]
        [--callee sub_70F6EC=0x6E407C ...] [--global g_100E6CE0=0x100E6CE0 ...]
        [--toc 0x88FF38 --slot 0x88AA84] [--disasm]
        [--cell DIR] [--docker IMAGE] [--disc ELF] [--package ELF] [--keep DIR]

The file can be anywhere - a draft in the private workspace, a file of
nonmatching/ or of src/text.  Its header claim gives the address, the
extent, the flags and the callees (the format of src/README.md); any of
them can be given or overridden on the command line, so a draft does not
need a complete header (the flags are given with an equals sign, since
they start with a dash).  --cell, --docker, --disc and --package are those
of tools/verify_bodies.py, with the same environment variables.

A differing word is classed by what changed:

* ``operands``: the same instruction, other registers or another
  displacement - usually where a value lives, or the order of two values;
* ``opcode``: another instruction - the source does something else.

A function whose retail body reads the TOC is linked with the TOC base
the module descriptor gives it, and its entries from the slot the first
TOC access of the retail body points at, unless the header or --toc and
--slot say otherwise; the entries are compared too.

With --disasm, both sides are decoded with the toolchain's own objdump.
Exit status: 0 when the whole extent matches, 1 when it does not or does
not build, 2 on a usage error.
"""

from __future__ import annotations

import argparse
import os
import re
import shutil
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import verify_bodies as vb  # noqa: E402
from ppu_elf import PpuElf, ElfError  # noqa: E402
from ppu_modules import descriptor  # noqa: E402
from lift_bodies import writable_data  # noqa: E402
from todo import D_FORM  # noqa: E402

# Primary opcodes whose instruction is also named by an extended opcode.
EXTENDED = {
    19: lambda w: (w >> 1) & 0x3FF,
    30: lambda w: (w >> 1) & 0xF,
    31: lambda w: (w >> 1) & 0x3FF,
    58: lambda w: w & 0x3,
    59: lambda w: (w >> 1) & 0x1F,
    62: lambda w: w & 0x3,
    63: lambda w: (w >> 1) & 0x3FF,
}


def instruction(word: int) -> tuple[int, int | None]:
    """The (primary, extended) opcode of a word."""
    primary = word >> 26
    extended = EXTENDED.get(primary)
    return primary, extended(word) if extended else None


def classify(retail: int | None, code: int | None) -> str:
    """'' for equal words, else 'missing', 'extra', 'operands' or 'opcode'."""
    if retail == code:
        return ""
    if code is None:
        return "missing"
    if retail is None:
        return "extra"
    return "operands" if instruction(retail) == instruction(code) else "opcode"


def words_of(data: bytes) -> list[int]:
    return [int.from_bytes(data[i:i + 4], "big") for i in range(0, len(data) - len(data) % 4, 4)]


def word_diff(retail: bytes, code: bytes) -> list[tuple[int, int | None, int | None, str]]:
    """(offset, retail word, compiled word, class) for every word of either."""
    a, b = words_of(retail), words_of(code)
    rows = []
    for index in range(max(len(a), len(b))):
        left = a[index] if index < len(a) else None
        right = b[index] if index < len(b) else None
        rows.append((4 * index, left, right, classify(left, right)))
    return rows


def summary(rows: list[tuple[int, int | None, int | None, str]]) -> str:
    classes = {}
    for _offset, _left, _right, kind in rows:
        if kind:
            classes[kind] = classes.get(kind, 0) + 1
    if not classes:
        return "all %d words match" % len(rows)
    first = next(offset for offset, _l, _r, kind in rows if kind)
    detail = ", ".join("%d %s" % (count, kind) for kind, count in sorted(classes.items()))
    return "%d of %d words differ (%s); the first at +0x%X" % (
        sum(classes.values()), len(rows), detail, first)


# ---------------------------------------------------------------- decoding
OBJDUMP_LINE = re.compile(r"^\s*([0-9a-f]+):\s+(?:[0-9a-f]{2} ){3}[0-9a-f]{2}\s+(.*?)\s*$")


def objdump_commands(out_dir: str, address: int, cell: str, image: str | None) -> list[list[str]]:
    """Decode retail.bin and candidate.bin of `out_dir` at `address`."""
    flags = "-D -b binary -m powerpc:common64 -EB --adjust-vma=0x%X" % address
    if image:
        tool = "%s/%s/ppu-lv2-objdump" % (vb.CELL_IN_IMAGE, vb.BIN)
        steps = ["%s %s /out/%s.bin > /out/%s.txt" % (tool, flags, name, name)
                 for name in ("retail", "candidate")]
        return [["docker", "run", "--rm",
                 "-v", "%s:/out" % os.path.abspath(out_dir),
                 "-v", "%s:%s:ro" % (os.path.abspath(cell), vb.CELL_IN_IMAGE),
                 image, "sh", "-c", " && ".join(steps)]]
    tool = os.path.join(cell, *vb.BIN.split("/"), "ppu-lv2-objdump")
    return [[tool] + flags.split() + [os.path.join(out_dir, name + ".bin")] for name in ("retail", "candidate")]


def parse_objdump(text: str) -> dict[int, str]:
    out = {}
    for line in text.splitlines():
        match = OBJDUMP_LINE.match(line)
        if match:
            # objdump's comment repeats the displacement in hexadecimal
            out[int(match.group(1), 16)] = " ".join(match.group(2).split("#", 1)[0].split())
    return out


def decode(retail: bytes, code: bytes, address: int, cell: str, image: str | None,
           out_dir: str) -> tuple[dict[int, str], dict[int, str]]:
    for name, data in (("retail", retail), ("candidate", code)):
        with open(os.path.join(out_dir, name + ".bin"), "wb") as handle:
            handle.write(data)
    texts = {}
    commands = objdump_commands(out_dir, address, cell, image)
    if image:
        subprocess.run(commands[0], capture_output=True, text=True)
        for name in ("retail", "candidate"):
            path = os.path.join(out_dir, name + ".txt")
            texts[name] = open(path, encoding="utf-8").read() if os.path.exists(path) else ""
    else:
        for name, command in zip(("retail", "candidate"), commands):
            texts[name] = subprocess.run(command, capture_output=True, text=True).stdout
    return parse_objdump(texts["retail"]), parse_objdump(texts["candidate"])


# ---------------------------------------------------------------- the claim
def callee_argument(text: str) -> tuple[str, int]:
    name, sep, value = text.partition("=")
    if not sep or not re.fullmatch(r"\w+", name):
        raise argparse.ArgumentTypeError("a callee is name=0xADDRESS")
    return name, int(value, 0)


def first_toc_access(retail: bytes) -> int | None:
    """The displacement of the first instruction that takes r2 as its base."""
    for index in range(0, len(retail) - 3, 4):
        word = int.from_bytes(retail[index:index + 4], "big")
        if (word >> 26) in D_FORM and ((word >> 16) & 0x1F) == 2:
            value = word & 0xFFFF
            return value - 0x10000 if value & 0x8000 else value
    return None


def unique_body(elf: PpuElf, body: bytes, displacement: int | None) -> int | None:
    """Find the one aligned occurrence across executable segments. Only the
    two displacement bytes of a reviewed TOC instruction may vary."""
    if not body or len(body) % 4:
        return None
    if displacement is not None and not 0 <= displacement <= len(body) - 2:
        raise ValueError("TOC displacement outside the body")
    before = body if displacement is None else body[:displacement]
    after = b"" if displacement is None else body[displacement + 2:]
    needle, skip = (before, 0) if len(before) >= len(after) else (after, len(body) - len(after))
    found = None
    for seg in elf.program_headers():
        if not seg.is_load or not seg.flags & 1:
            continue
        lo, hi = seg.offset, seg.offset + seg.filesz
        pos = elf.data.find(needle, lo, hi)
        while pos >= 0:
            off = pos - skip
            address = seg.vaddr + off - lo
            if (lo <= off and off + len(body) <= hi and address % 4 == 0
                    and elf.data.startswith(before, off)
                    and elf.data.startswith(after, off + len(body) - len(after))):
                if found is not None:
                    return None
                found = address
            pos = elf.data.find(needle, pos + 1, hi)
    return found


def find_package(claim: vb.Claim, disc: PpuElf, package: PpuElf):
    """Find a complete body with no relocations, or one TOC word naming a
    global. Descriptor starts and both sides of the TOC access are checked
    before the normal linker and unmasked comparison run."""
    if claim.symbol or claim.strings or claim.file_toc or claim.descriptors:
        raise vb.ClaimError("this claim has additional placement requirements")
    disc_starts = dict(descriptor(disc))
    db = disc_starts.get(claim.disc)
    if db is None:
        raise vb.ClaimError("the disc descriptor does not identify the claimed start")
    body = disc.read_vaddr(claim.disc, claim.size)
    gap = None
    if claim.callees or claim.toc:
        if len(claim.callees) != 1 or claim.toc.get("disc") != db:
            raise vb.ClaimError("the claim must have just one global and its TOC base")
        alias, (data, _) = next(iter(claim.callees.items()))
        words = [int.from_bytes(body[i:i + 4], "big") for i in range(0, len(body), 4)]
        refs = [i for i, word in enumerate(words) if word >> 26 in D_FORM and (word >> 16) & 31 == 2]
        if not alias.startswith("g_") or len(refs) != 1 or words[refs[0]] >> 26 != 32:
            raise vb.ClaimError("the claim must address the global through a single lwz from r2")
        gap = refs[0] * 4 + 2
        slot = db + int.from_bytes(body[gap:gap + 2], "big", signed=True)
        if claim.slot.get("disc") != slot or int.from_bytes(disc.read_vaddr(slot, 4), "big") != data:
            raise vb.ClaimError("the disc TOC entry disagrees with the claim")
    elif first_toc_access(body) is not None:
        raise vb.ClaimError("the code has a TOC access missing from the claim")
    if unique_body(disc, body, gap) != claim.disc:
        raise vb.ClaimError("the disc body is ambiguous")
    address = unique_body(package, body, gap)
    package_starts = dict(descriptor(package))
    base = package_starts.get(address)
    if address is None or base is None:
        raise vb.ClaimError("no unique body at a package descriptor start")
    if claim.package is not None and claim.package != address:
        raise vb.ClaimError("the package address disagrees with the existing claim")
    if gap is None:
        return address, {}, None, None
    slot = base + int.from_bytes(package.read_vaddr(address + gap, 2), "big", signed=True)
    value = int.from_bytes(package.read_vaddr(slot, 4), "big")
    for image, starts, pointer in ((disc, disc_starts, data), (package, package_starts, value)):
        if not any(lo <= pointer < hi for lo, hi in writable_data(image, set(starts.values()))):
            raise vb.ClaimError("a TOC slot does not point into writable data")
    if claim.package is not None and (claim.symbols("package").get(alias) != value
            or claim.toc.get("package") != base or claim.slot.get("package") != slot):
        raise vb.ClaimError("the package TOC disagrees with the existing claim")
    return address, {alias: value}, base, slot


def claim_of(path: str, args: argparse.Namespace) -> tuple:
    """(address, size, flags, callees, TOC base, slot) for the build, from
    the header and the command line; the TOC base and the slot are None
    when neither gives them."""
    with open(path, encoding="utf-8") as handle:
        text = handle.read()
    address = size = flags = None
    callees: dict[str, int] = {}
    toc = slot = None
    try:
        claim = vb.parse_claim(os.path.basename(path), text)
    except vb.ClaimError:
        claim = None
    if claim is not None:
        address = claim.address(args.build)
        size, flags = claim.size, claim.flags
        callees = claim.symbols(args.build)
        toc, slot = claim.toc.get(args.build), claim.slot.get(args.build)
    if args.address is not None:
        address = args.address
    if args.size is not None:
        size = args.size
    if args.flags is not None:
        flags = args.flags.split()
    callees.update(dict(args.callee or []))
    if getattr(args, "toc", None) is not None:
        toc = args.toc
    if getattr(args, "slot", None) is not None:
        slot = args.slot
    missing = [name for name, value in (("--address", address), ("--size", size), ("--flags", flags))
               if value is None]
    if missing:
        raise vb.ClaimError("the header does not give it for the %s, and neither does the command line: %s"
                            % (args.build, ", ".join(missing)))
    return address, size, flags, callees, toc, slot


# ---------------------------------------------------------------- main
def main(argv: list[str] | None = None) -> int:
    for stream in (sys.stdout, sys.stderr):
        try:
            stream.reconfigure(encoding="utf-8", errors="replace")
        except (AttributeError, ValueError):  # pragma: no cover
            pass
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("file", help="the source to try")
    parser.add_argument("--build", choices=vb.BUILDS, default="disc", help="default: disc, the target")
    parser.add_argument("--find-package", action="store_true",
                        help="find a unique package placement from the disc claim and verify it")
    parser.add_argument("--address", type=lambda s: int(s, 0))
    parser.add_argument("--size", type=lambda s: int(s, 0))
    parser.add_argument("--flags")
    parser.add_argument("--callee", type=callee_argument, action="append",
                        help="name=0xADDRESS, in the chosen build; repeatable")
    parser.add_argument("--global", dest="callee", type=callee_argument, action="append",
                        help="a global, name=0xADDRESS; placed like a callee")
    parser.add_argument("--toc", type=lambda s: int(s, 0),
                        help="the TOC base (default: the module descriptor's, when the retail reads the TOC)")
    parser.add_argument("--slot", type=lambda s: int(s, 0),
                        help="the first TOC entry (default: where the retail's first TOC access points)")
    parser.add_argument("--disasm", action="store_true", help="decode both sides with objdump")
    parser.add_argument("--cell", default=os.environ.get("RAC6_CELL"))
    parser.add_argument("--docker", default=os.environ.get("RAC6_DOCKER_IMAGE"))
    parser.add_argument("--disc", default=os.environ.get("RAC6_DISC_ELF", vb.DEFAULT_ELF["disc"]))
    parser.add_argument("--package", default=os.environ.get("RAC6_PACKAGE_ELF", vb.DEFAULT_ELF["package"]))
    parser.add_argument("--keep", help="copy the linked candidate to this directory")
    args = parser.parse_args(argv)

    if not args.cell:
        print("error: give the compiler's root with --cell or RAC6_CELL", file=sys.stderr)
        return 2
    try:
        if args.find_package:
            if args.callee or any(x is not None for x in (args.address, args.size, args.toc, args.slot)):
                raise vb.ClaimError("--find-package takes placement information from the two executables")
            with open(args.file, encoding="utf-8") as handle:
                claims = vb.parse_claims(os.path.basename(args.file), handle.read())
            if len(claims) != 1:
                raise vb.ClaimError("--find-package requires a single function")
            with open(args.disc, "rb") as handle:
                disc_image = PpuElf(handle.read(), args.disc)
            with open(args.package, "rb") as handle:
                package_image = PpuElf(handle.read(), args.package)
            args.address, symbols, args.toc, args.slot = find_package(claims[0], disc_image, package_image)
            args.build, args.callee = "package", list(symbols.items())
            print("package descriptor start: 0x%X" % args.address)
            for name, value in symbols.items():
                print("%s at 0x%X through slot 0x%X, TOC base 0x%X" %
                      (name, value, args.slot, args.toc))
        address, size, flags, callees, toc, slot = claim_of(args.file, args)
    except (OSError, ElfError, vb.ClaimError) as exc:
        print("error: %s" % exc, file=sys.stderr)
        return 2
    elf_path = args.disc if args.build == "disc" else args.package
    try:
        with open(elf_path, "rb") as handle:
            elf = PpuElf(handle.read(), elf_path)
        stubs = vb.stub_set(elf, vb.first_catalogue_address(vb.CATALOGUES[args.build]))
        retail = elf.read_vaddr(address, size)
    except (OSError, ElfError) as exc:
        print("error: %s" % exc, file=sys.stderr)
        return 2
    notes = []
    displacement = first_toc_access(retail)
    if displacement is not None and toc is None:
        toc = dict(descriptor(elf)).get(address)
        notes.append("TOC base 0x%X: the module descriptor's" % toc if toc is not None
                     else "the module descriptor gives no TOC base for 0x%X" % address)
    if toc is not None and slot is None and displacement is not None:
        slot = toc + displacement
        notes.append("slot 0x%X: where the retail's first TOC access points" % slot)
    if (toc is None) != (slot is None):
        toc = slot = None

    out_dir = tempfile.mkdtemp(prefix="try-body-")
    try:
        with open(os.path.join(out_dir, "link.lds"), "w", encoding="utf-8", newline="\n") as handle:
            handle.write(vb.linker_script(address, callees, toc, slot))
        log = ""
        for command in vb.compile_commands(os.path.abspath(args.file), out_dir, flags,
                                           {"candidate.elf": "link.lds"}, args.cell, args.docker):
            done = subprocess.run(command, capture_output=True, text=True)
            log += done.stdout + done.stderr
            if done.returncode != 0:
                break
        linked = os.path.join(out_dir, "candidate.elf")
        if not os.path.exists(linked):
            print(log.strip())
            print("the source does not build")
            return 1
        code = vb.link_step(linked, stubs)
        if args.keep:
            os.makedirs(args.keep, exist_ok=True)
            shutil.copyfile(linked, os.path.join(args.keep, os.path.splitext(os.path.basename(args.file))[0] + ".elf"))
        entries = vb.toc_entries(linked) if toc is not None else None
        rows = word_diff(retail, code)
        names = ({}, {})
        if args.disasm:
            names = decode(retail, code, address, args.cell, args.docker, out_dir)
    finally:
        shutil.rmtree(out_dir, ignore_errors=True)

    print("%s on the %s at 0x%X, %d bytes, %s" % (os.path.basename(args.file), args.build, address,
                                                 size, " ".join(flags)))
    width = 30 if args.disasm else 0
    for offset, left, right, kind in rows:
        where = address + offset
        line = "%s +0x%03X %08X  %-8s  %-8s" % ("!" if kind else " ", offset, where,
                                               "--------" if left is None else "%08X" % left,
                                               "--------" if right is None else "%08X" % right)
        if args.disasm:
            line += "  %-*s  %-*s" % (width, names[0].get(where, ""), width, names[1].get(where, ""))
        print((line + "  " + kind).rstrip())
    print(summary(rows))
    print(vb.compare_code(retail, code, address, size))
    toc_problem = ""
    if toc is not None:
        for note in notes:
            print(note)
        if entries is None or not entries[1]:
            toc_problem = "the candidate has no TOC entry"
        else:
            toc_problem = vb.compare_toc(elf.read_vaddr(entries[0], len(entries[1])), entries[1], entries[0])
        print(toc_problem or "the TOC entries at 0x%X hold what the retail holds" % slot)
    return 0 if all(not kind for *_rest, kind in rows) and not toc_problem else 1


if __name__ == "__main__":
    raise SystemExit(main())
