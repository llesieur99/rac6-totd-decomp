"""The lifter: straight-line PPU functions written as C, in variants.

A function the lifter takes has no branch but its calls and its return:
a leaf, or a function with a frame and calls.  It reads the decoded
instructions (`ppu_disasm.py`), follows the values through the registers -
the arguments, the loads and stores, the constants, the calls and their
results - and writes C in several variants: the order of the stores, the
number of arguments handed to each callee, the return, which loads get a
local, and where the floating point arguments sit.  The variants are
screened against the retail bytes (`ppu_screen.py`); the screen is not the
gate, and a variant it keeps still goes through `verify_bodies.py`.

The TOC is read too: a `lwz` from `r2` loads the address of a global, which
the code names `g_XXXXXXXX` after its address, and an `lfs` from `r2` loads
a float constant, which the code writes as a literal.  The base is the one
the module descriptor gives the function, and the slots the code reads are
recorded in the order it first reads them.

AltiVec loads and stores carry raw vector words. The operation determines
when to view those words as floats. Unsupported branches, operations and
register reads still stop the straight-line lift.

A variant's code names the function `{fn}` and a callee `{callee:XXXXXX}`
(its address); the caller puts the names in.

    python ppu_lift.py <eboot.elf> <disassembly.json> <address> [...]

prints the first variants of each function: the JSON is the one
`lift_bodies.py lift` writes in its work directory.
"""
from __future__ import annotations

import argparse
import collections
import itertools
import json
import os
import re
import struct
import sys
from typing import NamedTuple

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import ppu_blocks  # noqa: E402
import ppu_inline  # noqa: E402
import ppu_second  # noqa: E402
import ppu_signed  # noqa: E402
import ppu_zeros  # noqa: E402
from ppu_elf import PpuElf  # noqa: E402
from ppu_modules import descriptor  # noqa: E402

LOADS = {"lwz": "unsigned int", "lbz": "unsigned char", "lhz": "unsigned short",
         "lha": "short", "ld": "unsigned long long", "lwa": "int",
         "lba": "signed char",          # ppu_signed: `lbz` and `extsb`
         "lfs": "float", "lfd": "double"}
STORES = {"stw": "unsigned int", "stb": "unsigned char", "sth": "unsigned short",
          "std": "unsigned long long", "stfs": "float", "stfd": "double",
          "stwf": "float"}          # the zero of a float (ppu_zeros)
# the same with the address the sum of two registers: `p[i]`
LOADS_X = {m + "x": t for m, t in LOADS.items() if m != "lwa"}
LOADS_X["lwax"] = "int"
# sixteen bytes `lvx` loads and `stvx` stores: code that only copies them
# does not show what they hold
VECTOR = "vector unsigned int"
VECTOR_FLOAT = {"vaddfp": "add", "vsubfp": "sub", "vminfp": "min", "vmaxfp": "max",
                "vmaddfp": "madd", "vnmsubfp": "nmsub"}
VECTOR_BITS = {"vxor": "xor", "vand": "and", "vandc": "andc", "vor": "or",
               "vadduwm": "add", "vsel": "sel"}
# Each comparison writes a lane mask. Its record form also sets CR6.
# CR6 LT means every lane matched, EQ means no lane matched.
VECTOR_COMPARE = {
    "vcmpgefp": ("ge", "vector float"),
    "vcmpgtfp": ("gt", "vector float"),
    "vcmpeqfp": ("eq", "vector float"),
    "vcmpequw": ("eq", VECTOR),
    "vcmpgtuw": ("gt", VECTOR),
}
STORES_X = {m + "x": t for m, t in STORES.items()}
# a multiply-add of floats: the product of the first two operands, then the
# third added or subtracted, and the whole negated for the `n` forms
FUSED = {"fmadd": ("f+", False), "fmsub": ("f-", False),
         "fnmadd": ("f+", True), "fnmsub": ("f-", True)}
# the type a conversion gives
CONVERSIONS = {"fctiwz": "int", "fctidz": "long long", "fctiduz": "unsigned int",
               "fcfid": "double", "ll": "long long"}
# the flags of the build's family, in the order a match is preferred: the
# plain ones, then with the register-renaming pass (docs/COMPILER.md)
FLAGS = "-O2 -falign-functions=4"
FLAG_SETS = [FLAGS, FLAGS + " -frename-registers", "-O1 -falign-functions=4"]
# the strict aliasing rule off: tried only for the functions no variant
# matches with the sets above (docs/COMPILER.md, aliasing), so that a
# function claimed with it fails without it
ALIASING = "-fno-strict-aliasing"
SECOND_FLAG_SETS = [FLAGS + " " + ALIASING, FLAGS + " -frename-registers " + ALIASING]
# -ffast-math: only that option makes GCC write a `fsel`, or a square root
# in line without a call for the cases it cannot compute; a function with
# one of them is tried with it, and only with it (docs/COMPILER.md)
FAST = "-ffast-math"
FAST_ONLY = ("fsel", "fsqrt", "fsqrts")
FAST_FLAG_SETS = [FLAGS + " " + FAST, FLAGS + " -frename-registers " + FAST]
# -mminimal-toc: the file keeps its own TOC, which a register the main TOC
# gives the function points into (docs/ABI.md); a function that reads one
# is tried with it, and only with it
MINIMAL_TOC = "-mminimal-toc"
COMPARE_TUNE = "-mtune=power4"
COMPARE_FLAG_SETS = [f + " " + COMPARE_TUNE for f in FLAG_SETS[:2]]
ALL_FLAG_SETS = FLAG_SETS + SECOND_FLAG_SETS + FAST_FLAG_SETS
ALL_FLAG_SETS += [f + " " + MINIMAL_TOC for f in ALL_FLAG_SETS]
ALL_FLAG_SETS += COMPARE_FLAG_SETS + [f + " " + MINIMAL_TOC for f in COMPARE_FLAG_SETS]
# -fno-unit-at-a-time: the compiler sees a file's functions one after the
# other, as the lifter's chain sees a routine of the file it declares; it
# does not learn that a routine only reads memory, and keeps the loads of
# its caller after the call (docs/COMPILER.md).  The files of several
# functions are tried with it after the sets above, and only then
NO_UNIT = "-fno-unit-at-a-time"
NO_SUM = "-mno-sum-in-toc"
ALL_FLAG_SETS += [f + " " + NO_SUM for f in FLAG_SETS[:2]]
# the TOC pointer the compiler gives a file's own TOC: 0x8000 past its start
FILE_TOC_REACH = 0x8000


def file_toc_of(rows: list, address: int, target: "Target") -> int | None:
    """The start of the file's own TOC the function reads, from the rows of
    its listing, or None when it reads none."""
    base = target.bases.get(address)
    if base is None:
        return None
    for _w, text in rows:
        m = re.match(r"lwz r\d+,(-?\d+)\(r2\)(?:\s|$)", text or "")
        if m:
            start = target.file_toc(target.entry(base + int(m.group(1))))
            if start is not None:
                return start
    return None


def fast_of(texts) -> str | None:
    """"fsel" when the code has an instruction only -ffast-math writes in
    line; "sqrt" when it has a square root and no `fsel`: without the
    option, the compiler writes a square root alone when it knows its
    value is not negative - a sum of squares; None for neither."""
    mns = {t.split()[0] for t in texts if t}
    if "fsel" in mns:
        return "fsel"
    return "sqrt" if mns & {"fsqrt", "fsqrts"} else None


# the room -mminimal-toc keeps in a frame: the compiler assumes it saves r30,
# the pointer to the file's own TOC, whether the function uses it or not, and
# counts r30 and r31 in the save area when the function saves no lower GPR
# (rs6000_stack_info, docs/COMPILER.md)
TOC_ROOM = 16
# the bytes a load or a store of the stack reads or writes
STACK_SIZES = {"std": 8, "ld": 8, "stfd": 8, "lfd": 8, "stw": 4, "lwz": 4, "lwa": 4,
               "stfs": 4, "lfs": 4, "sth": 2, "lhz": 2, "lha": 2, "stb": 1, "lbz": 1,
               "stvx": 16, "lvx": 16, "stfiwx": 4}


def toc_room(texts) -> bool:
    """True when the frame of the function holds the room -mminimal-toc
    keeps for r30 and r31: the function makes a call, keeps no local on the
    stack, saves no GPR below r31, and its frame is TOC_ROOM bytes bigger
    than the fixed area and the registers it saves need."""
    texts = [(t or "").split(" #")[0] for t in texts]
    frame = next((int(m.group(1)) for m in (re.match(r"stdu r1,-(\d+)\(r1\)$", t) for t in texts)
                  if m), None)
    if frame is None or not any(t.split()[:1] in (["bl"], ["bctrl"]) for t in texts):
        return False
    accesses = []               # (mnemonic, register, offset in the frame)
    inside = False              # the code runs in the frame
    for t in texts:
        parts = t.split(None, 1)
        if not parts:
            continue
        mn, ops = parts[0], parts[1] if len(parts) > 1 else ""
        if mn == "stdu" and ops.startswith("r1,"):
            inside = True
        elif (mn == "addi" and ops.startswith("r1,r1,")) or (mn == "ld" and ops == "r1,0(r1)"):
            inside = False
        elif mn in ("blr", "b"):
            inside = True       # the code after a way out is another path, in the frame
        elif mn == "addi" and re.match(r"r\d+,r1,", ops):
            if FIXED <= int(ops.split(",")[2], 0) + (0 if inside else frame) < frame:
                return False    # a local whose size the code does not tell
        else:
            m = re.match(r"([rfv]?\d+),(-?\d+)\(r1\)$", ops)
            if m and mn in STACK_SIZES:
                accesses.append((mn, m.group(1), int(m.group(2)) + (0 if inside else frame)))
    # the saved registers, at the top of the frame: the FPRs, then the GPRs below
    fprs = {int(r[1:]) for mn, r, o in accesses
            if mn == "stfd" and r[0] == "f" and 14 <= int(r[1:]) and o == frame - 8 * (32 - int(r[1:]))}
    fp_size = 8 * (32 - min(fprs, default=32))
    gprs = {int(r[1:]) for mn, r, o in accesses
            if mn == "std" and r[0] == "r" and 14 <= int(r[1:])
            and o == frame - fp_size - 8 * (32 - int(r[1:]))}
    if min(gprs, default=32) <= 30:
        return False
    gp_size = 8 * (32 - min(gprs, default=32))
    if any(FIXED <= o < frame - fp_size - gp_size for _mn, _r, o in accesses):
        return False            # a local: the code does not tell how big its area is
    plain = (FIXED + fp_size + gp_size + 15) // 16 * 16
    room = (FIXED + fp_size + TOC_ROOM + 15) // 16 * 16
    return frame == room and room > plain


def flag_sets(fast, file_toc: bool, room: bool = False) -> list[str]:
    """The flag sets a function is tried with: -ffast-math when it has an
    instruction only that option writes (fast_of), the plain ones first
    for a square root; -mminimal-toc when it reads its file's own TOC, or
    when its frame holds the room that option keeps (toc_room)."""
    sets = FLAG_SETS + FAST_FLAG_SETS if fast == "sqrt" else FAST_FLAG_SETS if fast         else FLAG_SETS
    return [f + " " + MINIMAL_TOC for f in sets] if file_toc or room else sets
MAX_VARIANTS = 400
# what follows a call to a function the compiler does not know: a nop, which
# the linker makes the restore of the TOC pointer when the callee needs it
NOP_WORD, TOC_RESTORE_WORD = 0x60000000, 0xE8410028
# how a callee is declared when the compiler knew it bound locally: no nop
# after its calls, and a call last in the function becomes a jump
HIDDEN = ' __attribute__((visibility("hidden")))'
# and one the compiler found pure or constant as well (`ppu_pure`)
FOUND = " __attribute__((%s))"
# the stack, counted from r1 as the function finds it: the doubleword where
# the return address is saved, the home of the first argument, and the
# fixed area at the bottom of a frame (the link area and the parameter area)
LR_SAVE, TOC_SAVE, HOME, FIXED = 16, 40, 48, 112
# the bytes below the stack pointer a function may use without a frame
RED_ZONE = 288
# the stores that put an argument in its home, at its start
HOME_STORES = ("std", "stw", "sth", "stb")
# the registers a call does not preserve
VOLATILE = [("r", 0)] + [("r", i) for i in range(4, 13)] + [("f", i) for i in range(0, 14)]     + [("v", i) for i in range(0, 20)]


class Unknown(Exception):
    """Something the lifter does not know: it gives up on the function."""


class Target:
    """What the lifter reads from the executable: the TOC base the module
    descriptor gives each function, and the TOC's entries."""

    def __init__(self, elf: PpuElf):
        self.elf = elf
        self.bases = dict(descriptor(elf))
        # the sections of the files' own TOCs: the compiler writes one
        # without alignment, writable, in the segment of the TOC
        bases = set(self.bases.values())
        segments = [(p.vaddr, p.vaddr + p.memsz) for p in elf.program_headers()
                    if p.is_load and any(p.vaddr <= b < p.vaddr + p.memsz for b in bases)]
        self.file_tocs = [(sh.addr, sh.addr + sh.size) for sh in elf.sections()
                          if sh.type == 1 and sh.flags & 3 == 3 and sh.addralign == 1
                          and sh.size and any(lo <= sh.addr < hi for lo, hi in segments)]
        # each routine's arity, measured from its own code (ppu_arity), when
        # the chain gives the listing; empty, the lifter reads the caller only
        self.arities: dict[int, int] = {}
        self.float_arities: dict[int, int] = {}
        self.positions: dict[int, set] = {}
        self.pure: dict[int, str] = {}      # those the compiler finds pure (ppu_pure)
        self.results: dict[int, str | None] = {}        # what these return
        self.variadic: dict[int, int] = {}      # the arguments these name
        self.structs: dict[int, set] = {}
        # the register a routine returns its value in, and what shows it
        self.returned: dict[int, tuple] = {}
        self.handles: set[int] = set()      # those that return a small object
        self.returns_twice: set[int] = set()
        # the compiler of the function's file; the second one has its forms
        self.compiler = "4.1.1"

    def measure(self, listing: dict) -> None:
        """Measure the arity of each routine of the listing."""
        import ppu_arity
        import ppu_handles
        import ppu_pure
        import ppu_returns
        self.handles = ppu_handles.makers(listing, lambda a: ppu_arity.resolve(self.elf, a))
        self.pure = ppu_pure.found(listing)
        self.results = {a: ppu_pure.result(listing["%X" % a]) for a in self.pure}
        self.arities, self.positions = ppu_arity.measure(listing, self.elf)
        self.variadic = {int(k, 16): n for k, rows in listing.items()
                         if rows and 0 < (n := ppu_arity.named(rows)) < 8}
        self.float_arities, floats = ppu_arity.measure(listing, self.elf, True)
        self.returned = ppu_returns.measure(listing, self.elf, self.positions, floats)
        self.structs = {int(k, 16): found for k, rows in listing.items()
                        if rows and (found := ppu_arity.struct_words(rows))}

    def makes(self, callee: int) -> bool:
        """Whether the routine at `callee`, through a TOC-adjusting stub,
        returns a small object in memory (ppu_handles)."""
        if not self.handles:
            return False
        import ppu_arity
        return ppu_arity.resolve(self.elf, callee) in self.handles

    def arity(self, callee: int | None) -> int | None:
        """The number of arguments the routine at `callee` reads, through a
        TOC-adjusting stub; None when it is not measured, or reads all eight
        registers (a variadic routine saves them all)."""
        if callee is None or not self.arities:
            return None
        import ppu_arity
        n = self.arities.get(ppu_arity.resolve(self.elf, callee))
        return n if n is not None and n < 8 else None

    def named(self, callee: int | None) -> int | None:
        """How many arguments the routine at `callee` names when it is
        variadic, through a TOC-adjusting stub; None when it is not."""
        if callee is None or not self.variadic:
            return None
        import ppu_arity
        return self.variadic.get(ppu_arity.resolve(self.elf, callee))

    def float_arity(self, callee: int | None) -> int | None:
        """The number of floating point arguments the routine at `callee`
        reads, through a TOC-adjusting stub; None when it is not measured,
        or the routine may be variadic: one that reads the last integer
        register but not all eight does not save them all."""
        if callee is None or not self.float_arities:
            return None
        import ppu_arity
        a = ppu_arity.resolve(self.elf, callee)
        if self.arity(callee) is None and not 0 < len(self.positions.get(a, ())) < 8:
            return None
        return self.float_arities.get(a)

    def read_positions(self, callee: int | None) -> set | None:
        """The positions of the integer arguments the routine at `callee`
        reads, None when `float_arity` is not measured: one it does not
        read may be a float's, which takes the position too."""
        if self.float_arity(callee) is None:
            return None
        import ppu_arity
        return self.positions.get(ppu_arity.resolve(self.elf, callee))

    def returns(self, callee: int | None) -> tuple[str, str] | None:
        """The register the routine at `callee` returns its value in and what
        of the program shows it (ppu_returns), through a TOC-adjusting stub;
        None when nothing shows that it returns one."""
        if callee is None or not self.returned:
            return None
        import ppu_arity
        return self.returned.get(ppu_arity.resolve(self.elf, callee))

    def struct_args(self, callee: int | None) -> set:
        """The positions at which the routine at `callee` takes a structure
        of four floats by value, as its own code reads them."""
        if callee is None or not self.structs:
            return set()
        import ppu_arity
        return self.structs.get(ppu_arity.resolve(self.elf, callee), set())

    def entry(self, slot: int, size: int = 4) -> int:
        return int.from_bytes(self.elf.read_vaddr(slot, size), "big")

    def file_toc(self, value: int) -> int | None:
        """The start of the file's own TOC the TOC pointer `value` points
        into, or None when it is not one."""
        start = value - FILE_TOC_REACH
        return start if any(lo <= start < hi for lo, hi in self.file_tocs) else None


class Node:
    """A value: P argument, F float argument, K constant, L load, A pointer
    plus offset, Z the low 32 bits (clrldi), OP operation, C call result,
    G the address of a global (from the TOC), KF a float constant (from the
    TOC), V a variable a loop carries from one round to the next; on the
    stack, SB the frame (the base of a load or a store of a local), SA the
    address of a local, AP the address of an argument, which lives in its
    home in the caller's frame."""
    __slots__ = ("kind", "args", "at")

    def __init__(self, kind, *args):
        self.kind, self.args = kind, args

    def __repr__(self):
        return "%s%r" % (self.kind, self.args)


class FloatZero(Node):
    """The constant 0 in a register copied from another (`li r9,0; mr
    r11,r9`).  The compiler gives each integer field of a structure it
    sets to 0 the one register; it keeps a copy for a float field, whose
    0.0 is of another type (docs/ABI.md)."""
    __slots__ = ()

    def __init__(self):
        super().__init__("K", 0)


WORD64 = (1 << 64) - 1


def field64(src, shift, mask):
    """A rotated doubleword restricted to mask. Fold successive rotations
    before rendering: the compiler can rotate a field back after clearing it."""
    if src.kind == "OP" and src.args[0] == "field64":
        _, src, previous, bits = src.args
        mask &= ((bits << shift) | (bits >> (64 - shift))) & WORD64
        shift = (shift + previous) % 64
    return Node("OP", "field64", src, shift, mask)


def doubleword_mask(begin, end):
    """Inclusive mask in the PowerPC bit numbering, including a wrapped range."""
    low = WORD64 >> begin
    high = WORD64 ^ ((1 << (63 - end)) - 1)
    return low & high if begin <= end else low | high


def insert_field64(old, src, shift, begin):
    """Replace only the bits written by a rotate-and-insert."""
    if old.kind == "PAIR":
        hi, lo = old.args
        if any(n.kind in ("KF", "FW", "SF") for n in (hi, lo)):
            raise Unknown("a floating field in an integer doubleword")
        old = Node("OP", "|64", field64(wide_operand(hi), 32, 0xffffffff00000000),
                   field64(wide_operand(lo), 0, 0xffffffff))
    mask = doubleword_mask(begin, 63 - shift)
    src = field64(wide_operand(src), shift, mask)
    if old.kind == "K" and not (old.args[0] & (WORD64 ^ mask)):
        return src
    return Node("OP", "|64", field64(wide_operand(old), 0, WORD64 ^ mask), src)


def wide_operand(n):
    """Keep a cleared argument's width when it feeds a packed doubleword."""
    if n.kind == "Z":
        return field64(wide_operand(n.args[0]), 0, 0xffffffff)
    if n.kind == "OP" and n.args[0] == "&" and n.args[2].kind == "K":
        return field64(wide_operand(n.args[1]), 0, n.args[2].args[0] & WORD64)
    return n


class Since(set):
    """The registers written since the last call; `unread`, those of them
    that no instruction read since it wrote them; `ahead`, those of the
    unread ones written before a branch the path took since, which may be
    what the other side of it reads."""

    def __init__(self):
        super().__init__()
        self.unread = set()
        self.ahead = set()

    def add(self, r):
        set.add(self, r)
        self.unread.add(r)
        self.ahead.discard(r)

    def branch(self):
        self.ahead |= self.unread

    def clear(self):
        set.clear(self)
        self.unread.clear()
        self.ahead.clear()

    def difference_update(self, rs):
        rs = set(rs)
        set.difference_update(self, rs)
        self.unread.difference_update(rs)
        self.ahead.difference_update(rs)


class Lifted(NamedTuple):
    address: int
    events: list
    regs: dict
    written: set
    calls: list
    base: int | None
    slots: list
    event_at: list | None = None    # the address of each event's instruction
    frame: int | None = None        # the size of the frame
    homes: dict | None = None       # argument -> its type, when its address is taken
    area_end: int = 0               # where the locals end, below the saved registers
    fast: bool = False              # an instruction only -ffast-math writes
    file_toc: int | None = None     # the start of the file's own TOC it reads
    file_slots: list | None = None  # (entry, "G", "KF" or "KD") of that TOC it reads, in order
    has_inserts: bool = False
    room: bool = False              # the frame holds the room -mminimal-toc keeps (toc_room)
    temps: frozenset = frozenset()  # the slots of the frame conversions go through


def float_literal(bits: int) -> str:
    """The shortest C literal of a single-precision value, `f` included."""
    value = struct.unpack(">f", bits.to_bytes(4, "big"))[0]
    if value != value or value in (float("inf"), float("-inf")):
        raise Unknown("float not finite")
    if value == 0:
        return "-0.0f" if bits & 0x80000000 else "0.0f"

    def same(text):
        return struct.unpack(">f", struct.pack(">f", float(text)))[0] == value
    if 1e-4 <= abs(value) < 1e9:
        for p in range(0, 12):
            s = "%.*f" % (p, value)
            if same(s):
                return (s if "." in s else s + ".0") + "f"
    for p in range(1, 12):
        s = "%.*g" % (p, value)
        if same(s):
            break
    if "." not in s and "e" not in s:
        s += ".0"
    return s + "f"


def double_literal(bits: int) -> str:
    """The shortest C literal of a double-precision value."""
    value = struct.unpack(">d", bits.to_bytes(8, "big"))[0]
    if value != value or value in (float("inf"), float("-inf")):
        raise Unknown("double not finite")
    s = repr(value)
    return s if "." in s or "e" in s else s + ".0"


def parse(text: str) -> tuple[str, list[str]]:
    text = text.split("#")[0].strip()
    parts = text.split(None, 1)
    return parts[0], ([o.strip() for o in parts[1].split(",")] if len(parts) > 1 else [])


def cr_bit(s: str) -> tuple[str, str]:
    """A bit of the condition register as objdump writes it, `4*cr7+eq` or
    `eq` (of cr0): (field, bit)."""
    if "+" in s:
        field, bit = s.split("+")
        return field.split("*")[1], bit
    return "cr0", s


def reg(s: str) -> tuple[str, int]:
    if re.match(r"r\d+$", s):
        return ("r", int(s[1:]))
    if re.match(r"f\d+$", s):
        return ("f", int(s[1:]))
    if re.match(r"v\d+$", s):
        return ("v", int(s[1:]))
    raise Unknown("operand " + s)


def mem(s: str) -> tuple[int, tuple[str, int]]:
    m = re.match(r"(-?\d+)\((r\d+)\)$", s)
    if not m:
        raise Unknown(s)
    return int(m.group(1)), reg(m.group(2))


def branch_target(word: int, at: int) -> int:
    d = word & 0x03FFFFFC
    if d & 0x02000000:
        d -= 0x04000000
    return at + d


# the general registers a call preserves
SAVED = {"r%d" % i for i in range(14, 32)}


def nonzero(node):
    """`x != 0` for the sign bit of the negated absolute value of `x`:
    `srawi s,x,31`, `xor t,s,x`, `subf u,t,s`, then the top bit of `u`.
    The compiler computes a word converted to a truth value this way,
    without a branch.  `x == 0` is the sign bit of the absolute value less
    one, and `a == b` the same of `a ^ b`; of a value that has no sign, a
    byte, the value itself less one.  The node is returned unchanged
    otherwise."""
    if not (node.kind == "OP" and node.args[0] == ">>" and node.args[2].kind == "K"
            and node.args[2].args[0] == 31):
        return node
    u = node.args[1]
    if u.kind == "OP" and u.args[0] == "-":
        x = magnitude(u.args[2], u.args[1])
        return node if x is None else Node("OP", "nonzero", x)
    if u.kind == "A" and u.args[1] == -1:
        x = u.args[0]
    elif u.kind == "OP" and u.args[0] == "+" and u.args[2].kind == "K" \
            and u.args[2].args[0] == -1:
        x = u.args[1]
    else:
        return node
    if x.kind == "OP" and x.args[0] == "-":
        x = magnitude(x.args[1], x.args[2])
    elif not positive(x):
        x = None
    return node if x is None else Node("OP", "equal", x)


def both_of(n) -> tuple:
    """The two values an exclusive or compares, or the one with zero; `not`
    is the exclusive or with -1."""
    if n.kind == "OP" and n.args[0] == "~":
        return n.args[1], Node("K", -1)
    return n.args[1:] if n.kind == "OP" and n.args[0] == "^" else (n,)


def magnitude(t, s):
    """The value whose absolute value `t - s` is, or None."""
    if not (s.kind == "OP" and s.args[0] == ">>s" and s.args[2].kind == "K"
            and s.args[2].args[0] == 31 and t.kind == "OP" and t.args[0] == "^"):
        return None
    x = s.args[1]
    if (t.args[1] is s and t.args[2] is x) or (t.args[1] is x and t.args[2] is s):
        return x
    return None


def positive(n) -> bool:
    """Whether a word cannot be negative: a byte or a halfword loaded, bits
    kept below the sign, and what those make bit by bit."""
    if n.kind == "Z":
        return positive(n.args[0])
    if n.kind == "K":
        return 0 <= n.args[0] < 0x80000000
    if n.kind == "L":
        return n.args[0] in ("unsigned char", "unsigned short")
    if n.kind != "OP" or len(n.args) != 3:
        return False
    if n.args[0] == "&":
        return positive(n.args[1]) or positive(n.args[2])
    return n.args[0] in ("^", "|") and positive(n.args[1]) and positive(n.args[2])


# the compares, by mnemonic: the width and the signedness of the comparison
PREDICATE_TYPES = {"w": "int", "lw": "unsigned int", "d": "long long",
                 "ld": "unsigned long long", "f": "double"}
COMPARES = {"cmpwi": "w", "cmpw": "w", "cmplwi": "lw", "cmplw": "lw",
            "cmpdi": "d", "cmpd": "d", "cmpldi": "ld", "cmpld": "ld",
            "fcmpu": "f", "fcmpo": "f"}


def comparison_bit(mask, register, following):
    """The condition field and relation of a one-bit extraction. The rotate
    must overwrite the field copy so no other use can observe the raw bits."""
    mn, ops = following
    if mn != "rlwinm" or ops[:2] != [register, register] or ops[3:] != ["31", "31"]:
        raise Unknown("a condition field used as a word")
    # A left rotation puts PowerPC bit (shift - 1) into the low bit.
    field, bit = divmod((int(ops[2]) - 1) % 32, 4)
    if mask != (0x80 >> field) or bit == 3:
        raise Unknown("a condition bit outside the comparison")
    return "cr%d" % field, ("lt", "gt", "eq")[bit]


# These intervening operations cannot change the memory observed by the
# comparison. Record forms are absent because they also write CR0.
PREDICATE_GAP = {"li", "lis", "mr", "nop", "ori", "oris", "addi", "clrldi",
                 "extsw", "crnot", "cror"}
PREDICATE_RELATIONS = {"lt": "<", "gt": ">", "eq": "==", "le": "<=", "ge": ">="}


def vector_test(mn, left, right, bit):
    """The scalar reduction of a record comparison, distinct from its mask."""
    if bit not in ("lt", "eq"):
        raise Unknown("unsupported vector condition bit")
    return Node("OP", "vector-test", mn, 2 if bit == "lt" else 0, left, right)


def preceding_compare(insns, addrs, index, field):
    """Find the compare whose bit is copied within this straight-line span."""
    while index > 0 and addrs[index - 1] + 4 == addrs[index]:
        index -= 1
        mn, ops = insns[index]
        if mn in COMPARES:
            if (ops[0] if ops[0].startswith("cr") else "cr0") == field:
                return True
        elif mn.endswith(".") and mn[:-1] in VECTOR_COMPARE:
            return field == "cr6"
        elif mn not in PREDICATE_GAP:
            break
    return False


def long_conversions(rows: list) -> list:
    """`rows`, where the code converts a signed integer to a float, with
    the conversion as one row `llcvt <reg>,<value>`.  The compiler
    converts it as a doubleword, which can have more bits than a double
    keeps: it rounds the value to 53 bits first unless it fits, and
    branches around the rounding - over a `mr` that keeps the value, or
    to a `mr` after the end of the function and back.  The test, the
    rounding and the branches become rows that do nothing."""
    def parse(t):
        mn, _, rest = t.split("#")[0].strip().partition(" ")
        ops = rest.replace(" ", "").split(",") if rest else []
        if mn in ("cmpldi", "bge", "blt") and not ops[0].startswith("cr"):
            ops = ["cr0"] + ops             # the first condition field, unnamed
        return mn, ops

    def jump(k):
        """The row a branch goes to."""
        w = rows[k][0]
        d = w & (0xFFFC if w >> 26 == 16 else 0x3FFFFFC)
        top = 0x8000 if w >> 26 == 16 else 0x2000000
        return k + ((d ^ top) - top) // 4
    texts = [parse(t) for _w, t in rows]
    out = None
    for i, (mn, ops) in enumerate(texts):
        if mn != "rldicr" or ops[2:] != ["0", "52"]:
            continue
        c, o = ops[0], ops[1]

        def back(test, before):
            return next((j for j in range(before - 1, max(-1, i - 32), -1)
                         if test(*texts[j])), None)
        j_or = back(lambda m, ops: m == "or" and ops[0] == o, i)
        if j_or is None:
            continue
        found = None
        for b2, x in (texts[j_or][1][1:], texts[j_or][1][2:0:-1]):
            j_addb = back(lambda m, ops: m == "addi" and ops[0] == b2 and ops[2] == "2047", j_or)
            if j_addb is None:
                continue
            b = texts[j_addb][1][1]
            j_clr = back(lambda m, ops: m == "clrldi" and ops == [b, x, "53"], j_addb)
            j_sra = back(lambda m, ops: m == "sradi" and ops[1:] == [x, "53"], i)
            if j_clr is None or j_sra is None:
                continue
            a = texts[j_sra][1][0]
            j_adda = back(lambda m, ops: m == "addi" and ops[1:] == [a, "1"], i)
            if j_adda is None:
                continue
            a2 = texts[j_adda][1][0]
            j_cmp = back(lambda m, ops: m == "cmpldi" and ops[1:] == [a2, "2"], i)
            if j_cmp is None:
                continue
            cr = texts[j_cmp][1][0]
            k = next((k for k in range(i + 1, min(len(rows) - 1, i + 8))
                      if rows[k][0] >> 26 == 16), None)
            if k is None or texts[k][1][:1] != [cr]:
                continue
            keep = ("mr", [c, x])
            if texts[k][0] == "bge" and jump(k) == k + 2 and texts[k + 1] == keep:
                gone = (k, k + 1)
            elif texts[k][0] == "blt" and k + 1 < jump(k) < len(rows) - 1 \
                    and texts[jump(k)] == keep and rows[jump(k) + 1][0] >> 26 == 18 \
                    and jump(jump(k) + 1) == k + 1:
                gone = (k, jump(k), jump(k) + 1)
            else:
                continue
            found = (x, (j_or, j_addb, j_clr, j_sra, j_adda, j_cmp) + gone)
            break
        if found is None:
            continue
        x, gone = found
        out = list(rows if out is None else out)
        for j in gone:
            # a word no lifter reads as a branch, nor as the padding after the end
            out[j] = (0, "nop")
        out[i] = (0, "llcvt %s,%s" % (c, x))
    return rows if out is None else out


def lift(rows: list, address: int, target: Target, addrs: list | None = None,
         end: int | None = None, ids: dict | None = None, start: dict | None = None,
         loops: dict | None = None, open_end: bool = False,
         joins: dict | None = None) -> Lifted:
    """Follow the values of the function; `rows` are its (word, text)
    pairs, in order.  Raises Unknown for what the lifter does not know.

    A path through a function with branches (`ppu_branch.py`) gives the
    address of each row (`addrs`), the end of the whole function (`end`),
    and `ids`, which numbers the calls by their address across the paths;
    it marks each conditional branch with a row `?br <cr>,<bit>,<value>`,
    the outcome the path takes.  A compare sets its condition field, and
    the branch row records the condition as an event.

    A function with a loop is followed in pieces.  A path around the loop
    starts with the registers as the loop finds them (`start`: "regs",
    "crs", "written"), and ends without a return (`open_end`).  A path
    through the rest of the function marks the loop with a row `?loop
    <n>`: there the registers the loop carries from one round to the next
    (`loops[n]["carried"]`, register -> variable) take their variable,
    which the loop leaves in them, and the others the loop writes hold
    nothing known; the event ("loop", n, {register: value}, the registers
    and condition fields as the loop finds them) records the values the
    variables start from.  A row `?loop <n>,skip` is the way around a
    loop that runs no round: the variables start, and stay, there.  A
    row `?ctr` marks a branch on the count register, which tests no
    condition field."""
    if addrs is None:
        rows = ppu_inline.lookups(long_conversions(rows))
    insns = [parse(t) for _, t in rows]
    words = [w for w, _ in rows]
    # the offsets from r1 whose address the code takes, or that it reads:
    # a local's, not an argument's the stack hands a callee
    touched = set()
    reads: dict = {}        # how many loads read each
    handed: list = []       # the values the code moved a small structure with
    for mn, ops in insns:
        if mn == "addi" and len(ops) == 3 and ops[1] == "r1":
            touched.add(int(ops[2], 0))
        elif mn in LOADS and len(ops) == 2 and ops[1].endswith("(r1)"):
            touched.add(int(ops[1].split("(")[0], 0))
            reads[int(ops[1].split("(")[0], 0)] = reads.get(int(ops[1].split("(")[0], 0), 0) + 1
    if addrs is None:
        addrs = [address + 4 * k for k in range(len(rows))]
    if end is None:
        end = address + 4 * len(rows)
    regs = {}
    for i in range(8):
        regs[("r", 3 + i)] = Node("P", i)
        regs[("f", 1 + i)] = Node("F", i)
    written, since = set(), Since()
    # the registers whose value a `mr` copied there last from a register
    # a call preserves
    copied = set()
    # the registers a word was loaded in through the address the code had
    # computed in the same register
    direct = set()
    has_inserts = False
    events, calls = [], []
    event_at = []
    pair_regs = {}          # a doubleword's load or store: the register it uses
    crs = {}
    merged = {}             # cr -> {bit: (relation of the original compare, inverted)}
    if start is not None:
        regs = dict(start["regs"])
        crs = dict(start["crs"])
        merged = {cr: bits.copy() for cr, bits in start.get("cr_bits", {}).items()}
        written = set(start["written"])
    saved = set()
    saved_at = set()        # the frame offsets that hold a saved register
    slots = []
    base = target.bases.get(address)
    file_toc, file_slots = [None], []
    # The stack: every offset from r1 is counted from r1 as the function
    # finds it (`at`), so that a save before the frame is made and its
    # restore after meet.  The locals lie from FIXED above the bottom of
    # the frame up to the saved registers; an argument whose address is
    # taken is stored in its home, a doubleword of the caller's parameter
    # area, from HOME on.
    frame, sp = None, 0
    homes = {}
    early = set()           # arguments whose address is taken before their home is stored
    if start is not None and start.get("frame") is not None:
        frame, sp, homes = start["frame"], start["sp"], dict(start["homes"])
        saved_at |= start.get("saved_at", set())    # the saves the code before made
    stack = Node("SB")
    descriptor = None       # the descriptor of a function called through a pointer
    mark = [0]              # where the events since the last call start
    # A conversion goes through a slot of the stack: a float converted to
    # an integer is stored there and read back into an integer register
    # (`conv`, the word at an offset; `conv64`, the doubleword), and an
    # integer converted to a float the other way (`bits`).
    conv, conv64, bits = {}, {}, {}
    # a float the code moves to an integer register: stored with `stfs`
    # and read back with `lwz` (`fwords`), to be put in a struct value.  The
    # compiler reads a value it moves twice once, and leaves both stores:
    # one no load follows, in a place only such loads read, does nothing
    fwords = {}

    def moves_only(place):
        read = {m for m, o in insns if len(o) > 1 and o[1] == place and m in LOADS}
        return read == {"lwz"} and not any(
            m == "addi" and o[1:] == ["r1", place[:-4]] for m, o in insns)
    # a word of a doubleword the code loaded, moved to a float register:
    # stored with `stw` and read back with `lfs` (`sfields`), a float of a
    # struct the code copied
    sfields = {}
    # a doubleword of a struct stored with `std` and its words read back
    # with `lfs` (`sdwords`): the floats of the struct, two at a time
    sdwords = {}
    doubles = {}            # the results of arithmetic in double precision

    def ahead(k, test, n=8):
        """Whether one of the next instructions passes `test`."""
        return any(test(m, o) for m, o in insns[k + 1:k + 1 + n])

    def before_call(k, test, n):
        """Whether one of the next instructions passes `test` before a
        call, which may change what the stack holds."""
        for m, o in insns[k + 1:k + 1 + n]:
            if m in ("bl", "bctrl"):
                return False
            if test(m, o):
                return True
        return False

    def at(text):
        return mem(text)[0] + sp

    def home(e):
        """The argument whose home is at `e`, or None."""
        i, rem = divmod(e - HOME, 8)
        return i if e >= HOME and rem == 0 and i < 8 else None

    def inside(e):
        """The argument whose home holds the byte at `e`, or None."""
        return home(e - (e - HOME) % 8) if e >= HOME else None

    def local(e):
        # a function with no frame keeps its locals below the stack
        # pointer, in the area the ABI leaves it there
        if frame is None:
            return -RED_ZONE <= e < 0
        return FIXED - frame <= e < 0

    def get(r):
        if r not in regs:
            raise Unknown("dead register %s%d" % r)
        since.unread.discard(r)
        return regs[r]

    def call(callee, at, tail=False, local=False, fnptr=None):
        snap = {i: regs.get(("r", 3 + i)) for i in range(8)}
        for i, v in snap.items():
            if v is not None and v.kind == "PAIR" and v.args[0].kind == "K":
                whole = halves_value(v.args[1], events, mark[0], stack,
                                     lambda e: e - sp not in touched)
                if whole is not None:
                    snap[i] = whole
                    handed.append(wordless(v.args[1]))
        # what the code built or moved a structure with is no argument
        moved = {i for i, v in snap.items() if v is not None
                 and any(wordless(v) is n for n in handed)
                 and not (v.kind == "L" and v.args[0] in (SHORTS, SHORTS_ALIGNED)
                          and regs[("r", 3 + i)].kind == "PAIR")}
        snap = {i: None if i in moved else v for i, v in snap.items()}
        fsnap = {i: regs.get(("f", 1 + i)) for i in range(13)}
        whole = struct_values(snap, target.struct_args(callee), events, event_at)
        nf = float_count(fsnap, since, events[mark[0]:])
        # and up to two more, that pass on floats the function received
        nfhi = nf
        while nfhi < min(nf + 2, 8) and fsnap[nfhi] is not None and fsnap[nfhi].kind == "F":
            nfhi += 1
        # the callee's own code says how many it reads, as for the integers
        # below: past them, a register the caller wrote is its temporary,
        # and one it did not write is handed on, the result of the last
        # call too; one no instruction read, that the compiler may have
        # loaded ahead of a branch for the other side, comes after
        reads = target.float_arity(callee)
        if reads is not None and all(fsnap[i] is not None for i in range(reads)):
            nf = nfhi = reads
            unused = [r for r in since.unread if r[0] == "f" and 1 <= r[1] <= 13]
            sure = max((r[1] for r in unused if r not in since.ahead), default=0)
            if sure > nf and all(fsnap[i] is not None for i in range(sure)):
                nf = nfhi = sure
            top = max((r[1] for r in unused), default=0)
            if top > nf and all(fsnap[i] is not None for i in range(top)):
                nfhi = top
        elif nf and reads is None and (fnptr is not None or target.named(callee)):
            # nothing says how many floats a call through a pointer takes:
            # those no instruction read, up to the last of them
            top = max((r[1] for r in since.unread if r[0] == "f" and 1 <= r[1] <= nf), default=0)
            nf, nfhi = top, max(nf, nfhi)
        # an integer register that only holds a value a float argument is
        # computed from is not an argument: the float takes its slot
        inner = {id(x) for i in range(nf) for x in nodes_in(fsnap[i])}
        # nor is a register that holds half of a struct the code built
        inner |= {id(v) for v in snap.values() if v is not None and v.kind in ("PAIR", "FW")}
        # the register before a structure, skipped to align it, unless the
        # caller wrote it for the call or the callee's own code reads it
        said = target.read_positions(callee) or ()
        pads = {j - 1 for j in whole if j and ("r", 2 + j) not in since.unread
                and j - 1 not in said}
        ints = [r[1] - 3 for r in since if r[0] == "r" and 3 <= r[1] <= 10
                and id(snap[r[1] - 3]) not in inner and r[1] - 3 not in moved]
        # nor, first, is a register that only holds the value another
        # argument register is extended from (`addi r7,r31,320` then
        # `clrldi r3,r7,32`): the compiler computes it in a free register
        widened = {id(extended(snap[i])) for i in ints if extended(snap[i]) is not None}
        temps = [i for i in ints if id(snap[i]) in widened]
        most = max(ints, default=-1) + 1
        if temps:
            ints = [i for i in ints if i not in temps]
        lo = max(ints, default=-1) + 1
        hi = lo
        while hi < 8 and hi < lo + 2 and snap.get(hi) is not None and snap[hi].kind in ("P", "C"):
            hi += 1
        # The highest register written before the call may be a temporary
        # (a copy, or a value just stored), not an argument: fewer arguments
        # are tried too, down to two less, and never past a register that
        # holds no value.
        # The position of a float is one the callee's own code does not
        # read, and its register may hold no value.
        read = target.read_positions(callee)
        floating = [] if read is None else [i for i in range(8) if i not in read][:nf]
        live = next((i for i in range(8) if snap[i] is None and i not in floating
                     and i not in pads), 8)
        if lo > live:
            # a register past one that holds no value was written as a
            # temporary: the call cannot hand that register's argument
            lo = hi = live
        fewer = [n for n in range(lo - 1, lo - 3, -1) if 0 <= n <= live]
        if most > hi and most <= live:
            fewer.append(most)        # the temporary may be an argument after all
        # the callee's own code says how many it reads: the registers the
        # caller wrote past them are its temporaries, and a register it did
        # not write that the callee reads is handed on unchanged
        known = target.arity(callee)
        # a register the caller wrote that no instruction read before the
        # call is an argument, read or not: the compiler keeps no value
        # nothing uses
        unread = sorted(r[1] - 3 for r in since.unread if r[0] == "r" and 3 <= r[1] <= 10
                        and id(snap[r[1] - 3]) not in inner)
        # - but one it wrote before a branch may be what the other side reads
        prepared = [i for i in unread if ("r", 3 + i) in since.ahead]
        must = max((i for i in unread if i not in prepared), default=-1) + 1
        # Nothing says how many arguments a call through a pointer takes, or
        # one of a variadic routine, but the code before it: they are the
        # registers no instruction read, up to the last of them; one above
        # that was read is a temporary.
        last_unread = max(unread, default=-1) + 1
        name = target.named(callee)
        if name and last_unread:
            last_unread = max(last_unread, name)
        if (fnptr is not None or name) and known is None and 0 < last_unread < lo:
            others = list(range(lo, hi + 1)) + fewer
            lo = hi = last_unread
            while not name and hi < 8 and hi < lo + 2 and snap.get(hi) is not None \
                    and snap[hi].kind in ("P", "C"):
                hi += 1
            fewer = [n for n in dict.fromkeys(others) if not lo <= n <= hi]
        if known is not None and known < must <= live:
            known = must
        measured = known is not None and known <= live
        if known is not None and known != lo and known <= live:
            fewer = [n for n in dict.fromkeys(list(range(lo, hi + 1)) + fewer) if n != known]
            lo = hi = known
        if measured and (local or tail) and callee in target.pure:
            # a routine of the file: its code says it all
            lo = hi = known
            fewer = []
        # Past the eighth, the arguments are in the parameter area of the
        # stack, a doubleword each from FIXED above the stack pointer, where
        # the code stored them since the last call: they are the call's,
        # not stores to locals, which lie above.  A place the code stores
        # nothing in, or a register that holds no value below them, is a
        # float's, which goes in its own register and takes the place too.
        stacked = {}
        if frame is not None:
            stores = {ev[3]: i for i, ev in enumerate(events[mark[0]:], mark[0])
                      if ev[0] == "store" and ev[1] == STORES["std"] and ev[2] is stack}
            area = min((t for t in touched if t >= FIXED), default=frame)
            stacked = {j: stores[FIXED + 8 * (j - 8) + sp] for j in range(8, 8 + (area - FIXED) // 8)
                       if FIXED + 8 * (j - 8) + sp in stores}
        if stacked:
            floating = sum(j not in stacked if j >= 8 else snap[j] is None
                           for j in range(max(stacked)))
            if floating > nf and all(fsnap.get(i) is not None for i in range(floating)):
                nf = nfhi = floating
            if floating > nf:
                stacked = {}
        if stacked:
            lo = hi = max(stacked) + 1
            for j in range(8, lo):
                snap[j] = events[stacked[j]][4] if j in stacked else None
            ints += sorted(stacked)
            fewer = []
            for i in sorted(stacked.values(), reverse=True):
                del events[i], event_at[i]
        idx = len(calls) if ids is None else ids.setdefault(at, len(ids))
        calls.append({"target": callee, "snap": snap, "arity": (lo, hi), "fewer": fewer,
                      "tail": tail, "local": local or tail, "at": at, "id": idx,
                      "named": name,
                      "pure": target.pure.get(callee) if local or tail else None,
                      "result": target.results.get(callee) if local or tail else None,
                      "fnptr": fnptr, "fsnap": fsnap, "nf": nf, "nfhi": nfhi,
                      "since": sorted(ints), "unread": unread, "prepared": prepared,
                      "measured": measured, "stacked": sorted(stacked),
                      "read": read, "pads": pads,
                      "copied": [i for i in range(8) if ("r", 3 + i) in copied],
                      "direct": [i for i in range(8) if ("r", 3 + i) in direct]})
        events.append(("call", idx))
        event_at.append(at)
        mark[0] = len(events)
        for cr in ("cr0", "cr1", "cr5", "cr6", "cr7"):
            crs.pop(cr, None)
            merged.pop(cr, None)
        for r in VOLATILE:
            regs.pop(r, None)
            copied.discard(r)
            direct.discard(r)
        regs[("r", 3)] = Node("C", idx)
        regs[("f", 1)] = Node("C", idx)     # a callee that returns a float
        written.add(("r", 3))
        since.clear()

    # the last row that does something: after it, a conversion's rows
    # (long_conversions) at most
    final = max((k for k, (mn, _o) in enumerate(insns) if mn != "nop"), default=0)
    for k, (mn, ops) in enumerate(insns):
        last = k == len(insns) - 1 or k == final and set(words[k + 1:]) <= {0, NOP_WORD}
        w = words[k]
        here = addrs[k]
        if mn == "?br":
            cr, bit, value = ops
            if cr not in crs:
                raise Unknown("branch on an unknown condition")
            bit, invert = merged.get(cr, {}).get(bit, (bit, False))
            sense = (value == "1") != invert
            if crs[cr][0] in VECTOR_COMPARE:
                test = vector_test(*crs[cr], bit)
                # Function.build later restores the original branch sense.
                # Equality with one means the selected CR6 bit was set.
                events.append(("cond", Node("CMP", "w", test, Node("K", 1)), "eq", sense))
            else:
                events.append(("cond", Node("CMP", *crs[cr]), bit, sense))
            event_at.append(here)
            since.branch()
            continue
        if mn == "?ctr":
            continue
        if mn == ppu_inline.FIND:
            # an entry looked up by its handle (ppu_inline.lookups): a
            # load, from the place the inline routine finds
            table = get(reg(ops[2]))
            if table.kind != "G":
                raise Unknown("a table that is no global")
            node = Node("L", "unsigned int", Node("LK", get(reg(ops[1])), table, *map(int, ops[3:])),
                        0)
            events.append(("load", node))
            event_at.append(here)
            regs[reg(ops[0])] = node
            # the register that only leads to the table is no argument
            since.difference_update({r for r in since if regs.get(r) is table})
            continue
        if mn == "?loop":
            loop = loops[int(ops[0])]   # ops[1:] == ["skip"]: around it
            init = {r: regs.get(r) for r in sorted(loop["carried"])}
            counter = regs.get(("ctr", 0))
            positive = any(e[0] == "cond" and e[2:] == ("gt", True)
                           and e[1].args[0] == "w" and e[1].args[1] is counter
                           and e[1].args[2].kind == "K" and e[1].args[2].args[0] == 0
                           for e in events) if counter is not None else False
            snapshot = {"regs": dict(regs), "crs": dict(crs), "written": set(written),
                        "ctr_positive": positive,
                        "cr_bits": {cr: bits.copy() for cr, bits in merged.items()},
                        "skip": ops[1:] == ["skip"], "frame": frame, "sp": sp,
                        "homes": dict(homes), "saved_at": set(saved_at)}
            events.append(("loop", int(ops[0]), init, snapshot))
            event_at.append(here)
            for r in loop["written"]:
                regs.pop(r, None)
            for r, v in loop["carried"].items():
                regs[r] = Node("V", v)
                written.add(r)
            crs.clear()
            merged.clear()
            since.clear()
            continue
        if mn == "?join":
            # paths meet here: each register they reach the place with
            # different values holds a variable, or a word read again
            meets = joins[int(ops[0])]
            for node in meets["loads"]:
                events.append(("load", node))
                event_at.append(here)
            for r, node in meets["regs"].items():
                if node is None:
                    regs.pop(r, None)
                else:
                    regs[r] = node
            continue
        if mn == "mtctr":
            regs[("ctr", 0)] = get(reg(ops[0]))
            continue
        # a call through a pointer: the pointer is the address of the
        # function's descriptor, whose first word is the code's address and
        # whose second is the callee's TOC; the caller's TOC is saved in the
        # link area around the call
        if mn == "std" and ops[0] == "r2" and frame is not None and sp == -frame \
                and mem(ops[1]) == (TOC_SAVE, ("r", 1)):
            continue
        if mn == "lwz" and ops[0] == "r2" and not ops[1].endswith(("(r1)", "(r2)")):
            d, b = mem(ops[1])
            if d != 4:
                raise Unknown("a load of r2")
            descriptor = get(b)
            continue
        if mn == "bctrl":
            code = regs.get(("ctr", 0))
            if descriptor is None or code is None or code.kind != "L" or code.args[2] != 0 \
                    or code.args[1] is not descriptor:
                raise Unknown("bctrl")
            for j in range(len(events) - 1, -1, -1):   # the code's address: the call's own
                if events[j][0] == "load" and events[j][1] is code:
                    del events[j], event_at[j]
                    break
            # the registers that only lead to the function - the code's
            # address, the descriptor, the table the descriptor is read
            # from - are not its arguments
            chain = {id(code), id(descriptor)}
            if descriptor.kind == "L":
                chain.add(id(descriptor.args[1]))
            since.difference_update({r for r in since if id(regs.get(r)) in chain})
            call(None, here, fnptr=descriptor)
            regs.pop(("ctr", 0), None)
            descriptor = None
            continue
        if mn in COMPARES:
            if not ops[0].startswith("cr"):
                ops = ["cr0"] + ops
            a = get(reg(ops[1]))
            b = Node("K", int(ops[2], 0)) if mn.endswith("i") else get(reg(ops[2]))
            crs[ops[0]] = (COMPARES[mn], a, b)
            merged.pop(ops[0], None)
            continue
        if mn == "crnot":
            (dest, bit), (src, original) = (cr_bit(o) for o in ops)
            if (dest != src or bit not in ("lt", "gt", "eq") or original not in ("lt", "gt", "eq")
                    or src not in crs or not preceding_compare(insns, addrs, k, src)):
                raise Unknown("crnot")
            changes = merged.setdefault(dest, {})
            relation, inverted = changes.get(original, (original, False))
            changes[bit] = (relation, not inverted)
            continue
        if mn == "cror":
            # `a <= b` and `a >= b` of floats: the equal bit made the union of
            # itself and the less-than or the greater-than bit
            (cd, bd), (ca, ba), (cb, bb) = (cr_bit(o) for o in ops)
            other = {ba, bb} - {"eq"}
            if not (cd == ca == cb and bd == "eq" and "eq" in (ba, bb) and other <= {"lt", "gt"}
                    and len(other) == 1 and crs.get(cd, ("",))[0] == "f"):
                raise Unknown("cror")
            changes = merged.setdefault(cd, {})
            if ba in changes or bb in changes:
                raise Unknown("cror of a modified condition bit")
            changes[bd] = ("le" if other == {"lt"} else "ge", False)
            continue
        dot = mn.endswith(".") and mn != "andi."
        if dot:
            mn = mn[:-1]
        if mn == "blr":
            if not last:
                raise Unknown("early blr")
            break
        if mn == "b" and last and not open_end:
            t = branch_target(w, here)
            if address <= t < end:
                raise Unknown("loop")
            call(t, here, tail=True)
            break
        if last and not open_end:
            raise Unknown("no final blr")
        # the frame
        if mn == "stdu" and ops[1].endswith("(r1)") and ops[0] == "r1":
            if frame is not None or sp:
                raise Unknown("a second frame")
            frame = -mem(ops[1])[0]
            sp = -frame
            continue
        if mn == "mflr":
            r = reg(ops[0])
            regs.pop(r, None)
            saved.add(r)
            continue
        if mn in ("mtlr", "nop"):
            continue
        if mn == "addi" and ops[0] == "r1" and ops[1] == "r1":
            sp += int(ops[2], 0)
            continue
        if mn == "ld" and ops == ["r1", "0(r1)"]:
            sp = 0                  # the frame left through its back chain
            continue
        if mn == "addi" and ops[1] == "r1":
            # the address of a local, or of an argument stored in its home
            e = int(ops[2], 0) + sp
            if ahead(k, lambda m, o: m == "stfiwx" and o[2] == ops[0]):
                regs[reg(ops[0])] = Node("RZ", e)   # the slot of a conversion
                continue
            i = home(e)
            if i is not None and i in homes:
                node = Node("AP", i)
            elif i is not None and ahead(k, lambda m, o: m in HOME_STORES and o[1].endswith("(r1)")
                                         and at(o[1]) == e):
                node = Node("AP", i)        # the home stored just after
                early.add(i)
            elif local(e):
                node = Node("SA", e)
            else:
                raise Unknown("stack address")
            dst = reg(ops[0])
            regs[dst] = node
            written.add(dst)
            since.add(dst)
            continue
        if mn in STORES and ops[1].endswith("(r1)"):
            r, e = reg(ops[0]), at(ops[1])
            # a save: of the return address while the register still holds
            # it, or of a register the function has not written yet
            if mn in ("std", "stw", "stfd") and (
                    r in saved and r not in regs or (r[1] >= 14 and r not in written) or
                    r == ("r", 0) and r not in written and e == LR_SAVE):
                saved.add(r)
                saved_at.add(e)
                continue
            val = get(r)
            if mn == "stfd" and val.kind == "OP" and val.args[0] in ("fctiwz", "fctidz"):
                conv64[e] = val
                continue
            if mn == "stfs" and ahead(
                    k, lambda m, o: m == "lwz" and o[1].endswith("(r1)") and at(o[1]) == e, 12):
                fwords[e] = val
                continue
            if mn == "stfs" and e in fwords and moves_only(ops[1]):
                continue
            if mn == "std" and r[0] == "r" and ahead(
                    k, lambda m, o: m == "lfd" and o[1].endswith("(r1)") and at(o[1]) == e, 4):
                bits[e] = val
                continue
            if mn == "stw" and struct_field(val) is not None and ahead(
                    k, lambda m, o: m == "lfs" and o[1].endswith("(r1)") and at(o[1]) == e, 4):
                sfields[e] = struct_field(val)
                continue
            if mn == "std" and val.kind == "L" and val.args[0] == "unsigned long long" and before_call(
                    k, lambda m, o: m == "lfs" and o[1].endswith("(r1)")
                    and at(o[1]) in (e, e + 4), 4):
                sdwords[e] = val
                continue
            if mn == "stw" and val.kind == "K" and ahead(
                    k, lambda m, o: m == "lfs" and o[1].endswith("(r1)") and at(o[1]) == e, 4):
                bits[e] = val           # a float constant built from its bits
                continue
            i = home(e)
            if i is not None and i not in homes and val.kind == "P" and val.args[0] == i \
                    and mn in HOME_STORES:
                homes[i] = STORES[mn]       # the argument whose address is taken
                continue
            if not (local(e) or i in homes):
                raise Unknown("stack store")
            if val.kind == "PAIR":
                if mn != "std" or not local(e):
                    raise Unknown("a doubleword of two words")
                pair_store(events, event_at, here, stack, e, val)
                continue
            if mn == "stw" and val.kind == "L" and val.args[0] == SHORTS:
                events.append(("store", SHORTS, stack, e, val))
            else:
                events.append(("store", STORES[mn], stack, e, val))
            event_at.append(here)
            continue
        if mn in LOADS and ops[1].endswith("(r1)"):
            r, e = reg(ops[0]), at(ops[1])
            if r == ("r", 2):
                continue
            if e in saved_at:
                # a saved register restored, or the return address read
                # back, into another register too
                regs.pop(r, None)
                saved.add(r)
                continue
            node = None
            if mn == "lwz" and e in conv:
                node = conv[e]
            elif mn == "lwz" and e - 4 in conv64:
                v = conv64[e - 4]           # the low word
                node = v if v.args[0] == "fctiwz" else Node("OP", "fctiduz", v.args[1])
            elif mn == "ld" and e in conv64:
                node = conv64[e]
            elif mn == "lfd" and e in bits:
                node = Node("OP", "bits", bits[e])
            elif mn == "lfs" and e in sfields:
                node = sfields[e]
            elif mn == "lfs" and (e in sdwords or e - 4 in sdwords):
                node = Node("SF", sdwords[e], 0) if e in sdwords else Node("SF", sdwords[e - 4], 4)
            elif mn == "lwz" and e in fwords:
                node = Node("FW", fwords[e])
            elif mn == "lfs" and e in bits and bits[e].kind == "K":
                node = Node("KF", bits[e].args[0] & 0xFFFFFFFF)
            elif mn == "ld" and local(e):
                node = stored_pair(events[mark[0]:], stack, e)
            elif mn == "lwz" and local(e) and reads[e - sp] == 1:
                node = stored_halves(events, event_at, mark[0], stack, e, handed)
            if node is not None:
                regs[r] = node
                written.add(r)
                since.add(r)
                continue
            if not (local(e) or inside(e) in homes):
                raise Unknown("stack load")
            node = Node("L", LOADS[mn], stack, e)
            events.append(("load", node))
            event_at.append(here)
            regs[r] = node
            written.add(r)
            since.add(r)
            if mn == "ld":
                pair_regs[id(node)] = (node, r[1])
            continue
        if mn == "bl":
            # the compiler leaves no nop after a call to a function that
            # binds locally
            call(branch_target(w, here), here,
                 local=k + 1 < len(words) and words[k + 1] not in (NOP_WORD, TOC_RESTORE_WORD))
            continue
        # the TOC: the address of a global, or a float or double constant
        if mn in ("lwz", "lfs", "lfd") and len(ops) == 2 and ops[1].endswith("(r2)"):
            if base is None:
                raise Unknown("no TOC base")
            d, _ = mem(ops[1])
            slot = base + d
            if slot not in slots:
                slots.append(slot)
            if mn == "lwz" and target.file_toc(target.entry(slot)) is not None:
                # the pointer to the file's own TOC
                start = target.file_toc(target.entry(slot))
                if file_toc[0] not in (None, start):
                    raise Unknown("two file TOCs")
                file_toc[0] = start
                node = Node("FT", target.entry(slot))
            elif mn == "lwz":
                node = Node("G", target.entry(slot))
            elif mn == "lfd":
                node = Node("KD", target.entry(slot, 8))
                double_literal(node.args[0])
            else:
                node = Node("KF", target.entry(slot))
                float_literal(node.args[0])
            dst = reg(ops[0])
            regs[dst] = node
            written.add(dst)
            since.add(dst)
            continue
        # an entry of the file's own TOC: the address of a global, or a
        # float constant, on a doubleword
        if mn in ("lwz", "lfs", "lfd") and len(ops) == 2 and ops[1].endswith(")") \
                and get(mem(ops[1])[1]).kind == "FT":
            d, b = mem(ops[1])
            e = get(b).args[0] + d
            if all(e != x for x, _k in file_slots):
                file_slots.append((e, {"lwz": "G", "lfs": "KF", "lfd": "KD"}[mn]))
            if mn == "lwz":
                node = Node("G", target.entry(e))
            elif mn == "lfd":
                node = Node("KD", target.entry(e, 8))
                double_literal(node.args[0])
            else:
                node = Node("KF", target.entry(e))
                float_literal(node.args[0])
            dst = reg(ops[0])
            regs[dst] = node
            written.add(dst)
            since.add(dst)
            continue
        if any(o == "r1" or o.endswith("(r1)") or o == "r2" or o.endswith("(r2)") or o == "r13"
               for o in ops):
            raise Unknown("stack or toc")
        if mn in LOADS:
            d, b = mem(ops[1])
            node = Node("L", LOADS[mn], get(b), d)
            events.append(("load", node))
            event_at.append(here)
            dst = reg(ops[0])
            if mn == "ld":
                pair_regs[id(node)] = (node, dst[1])
        elif mn in STORES:
            d, b = mem(ops[1])
            val = get(reg(ops[0]))
            if mn == "stwf":
                val = Node("KF", 0)
            if val.kind == "PAIR":
                if mn != "std":
                    raise Unknown("a doubleword of two words")
                pair_store(events, event_at, here, get(b), d, val)
                continue
            if mn == "stw":
                val = word_store(get(b), d, val)
            shorts = mn == "stw" and val.kind == "L" and val.args[0] in (SHORTS, SHORTS_ALIGNED)
            events.append(("store", SHORTS_ALIGNED if shorts else STORES[mn], get(b), d, val))
            event_at.append(here)
            if mn == "std":
                pair_regs[id(events[-1])] = (events[-1], reg(ops[0])[1])
            continue
        elif mn in VECTOR_COMPARE:
            left, right = get(reg(ops[1])), get(reg(ops[2]))
            node = Node("OP", "vector", mn, left, right)
            dst = reg(ops[0])
            if dot:
                crs["cr6"] = (mn, left, right)
                merged.pop("cr6", None)
                dot = False    # this record form does not write CR0
        elif mn == "vxor" and ops[1] == ops[2]:
            # A register can be cleared without a previous definition.
            dst, node = reg(ops[0]), Node("OP", "vector", "zero")
        elif mn == "vspltw":
            lane = int(ops[2], 0)
            if not 0 <= lane < 4:
                raise Unknown("vector word lane")
            dst = reg(ops[0])
            node = Node("OP", "vector", mn, get(reg(ops[1])), lane)
        elif mn in VECTOR_FLOAT or mn in VECTOR_BITS:
            dst = reg(ops[0])
            node = Node("OP", "vector", mn, *(get(reg(s)) for s in ops[1:]))
        elif mn in ("lvx", "stvx"):
            # the address is the second register, plus the first unless it
            # is r0, which reads as zero there
            b = get(reg(ops[2])) if ops[1] == "r0" else Node("X", get(reg(ops[1])), get(reg(ops[2])))
            if mn == "stvx":
                events.append(("store", VECTOR, b, 0, get(reg(ops[0]))))
                event_at.append(here)
                continue
            node = Node("L", VECTOR, b, 0)
            events.append(("load", node))
            event_at.append(here)
            dst = reg(ops[0])
        elif mn in LOADS_X:
            node = Node("L", LOADS_X[mn], Node("X", get(reg(ops[1])), get(reg(ops[2]))), 0)
            events.append(("load", node))
            event_at.append(here)
            dst = reg(ops[0])
        elif mn == "stfiwx":
            val, b = get(reg(ops[0])), get(reg(ops[2]))
            if not (val.kind == "OP" and val.args[0] == "fctiwz"):
                raise Unknown("stfiwx")
            if ops[1] != "0":
                b = Node("X", get(reg(ops[1])), b)
            if b.kind == "RZ":
                conv[b.args[0]] = val
            elif b.kind == "A":
                events.append(("store", "int", b.args[0], b.args[1], val))
            else:
                events.append(("store", "int", b, 0, val))
                event_at.append(here)
            continue
        elif mn == "llcvt":
            # a doubleword converted to a float (long_conversions)
            node, dst = Node("OP", "ll", get(reg(ops[1]))), reg(ops[0])
        elif mn == "fcfid":
            src = get(reg(ops[1]))
            if not (src.kind == "OP" and src.args[0] == "bits"):
                raise Unknown("fcfid")
            node, dst = Node("OP", "fcfid", src.args[1]), reg(ops[0])
        elif mn in STORES_X:
            events.append(("store", STORES_X[mn], Node("X", get(reg(ops[1])), get(reg(ops[2]))),
                           0, get(reg(ops[0]))))
            event_at.append(here)
            continue
        elif mn == "mfocrf":
            if k + 1 >= len(insns) or here + 4 != addrs[k + 1]:
                raise Unknown("a condition field without its extraction")
            field, bit = comparison_bit(int(ops[1], 0), ops[0], insns[k + 1])
            if not preceding_compare(insns, addrs, k, field):
                raise Unknown("a condition field without its comparison")
            bit, inverted = merged.get(field, {}).get(bit, (bit, False))
            rel = PREDICATE_RELATIONS[bit]
            kind, left, right = crs[field]
            if kind in ("d", "ld"):
                left, right = wide_operand(left), wide_operand(right)
            if kind in VECTOR_COMPARE:
                node = vector_test(kind, left, right, bit)
            else:
                node = Node("OP", "comparison", kind, rel, left, right)
            if inverted:
                node = Node("OP", "!", node)
            dst = reg(ops[0])
            insns[k + 1] = ("nop", [])
        elif mn == "li":
            node, dst = Node("K", int(ops[1], 0)), reg(ops[0])
        elif mn == "lis":
            # the listing writes the immediate signed or not: its 16 bits
            v = (int(ops[1], 0) & 0xFFFF) << 16
            if v & 0x80000000:
                v -= 1 << 32
            node, dst = Node("K", v), reg(ops[0])
        elif mn in ("mr", "fmr"):
            if ops[0] == ops[1]:
                # `or rN,rN,rN`: a hint to the processor, which C does not write
                raise Unknown("a hint")
            node, dst = get(reg(ops[1])), reg(ops[0])
            if node.kind == "K" and node.args[0] == 0:
                node = FloatZero()
        elif mn in ("addi", "ori", "oris", "xori", "xoris", "andi.", "mulli"):
            src = get(reg(ops[1]))
            imm = int(ops[2], 0)
            if mn in ("oris", "xoris"):
                imm <<= 16
            if src.kind == "K":
                v = src.args[0]
                v = {"addi": v + imm, "ori": v | imm, "oris": v | imm, "xori": v ^ imm, "xoris": v ^ imm,
                     "andi.": v & imm, "mulli": v * imm}[mn]
                node = Node("K", v)
            elif mn == "addi" and src.kind in ("P", "L", "C", "G"):
                node = Node("A", src, imm)
            else:
                sym = {"addi": "+", "ori": "|", "oris": "|", "xori": "^", "xoris": "^", "andi.": "&",
                       "mulli": "*"}[mn]
                node = Node("OP", sym, src, Node("K", imm))
            dst = reg(ops[0])
        elif mn == "clrldi":
            src, n = get(reg(ops[1])), int(ops[2])
            if n == 32:
                node = Node("Z", src)
                if src.kind == "A":
                    events.append(("mat", src))
                    event_at.append(here)
            elif n in (56, 48):
                node = Node("OP", "zext", src, n)
            else:
                node = Node("OP", "&", src, Node("K", (1 << (64 - n)) - 1))
            dst = reg(ops[0])
        elif mn in ("extsw", "extsh", "extsb", "fneg", "fabs", "frsp", "fctiwz", "fctidz"):
            node, dst = Node("OP", mn, get(reg(ops[1]))), reg(ops[0])
        elif mn in ("not", "neg"):
            node, dst = Node("OP", "~" if mn == "not" else "neg", get(reg(ops[1]))), reg(ops[0])
        elif mn == "addis":
            src, imm = get(reg(ops[1])), int(ops[2], 0) << 16
            if src.kind == "K":
                node = Node("K", src.args[0] + imm)
            elif src.kind in ("P", "L", "C", "G"):
                node = Node("A", src, imm)
            else:
                node = Node("OP", "+", src, Node("K", imm))
            dst = reg(ops[0])
        elif mn in ("divw", "divwu", "divd", "divdu") and not dot:
            t = {"divw": "int", "divwu": "unsigned int",
                 "divd": "long long", "divdu": "unsigned long long"}[mn]
            a, b = get(reg(ops[1])), get(reg(ops[2]))
            if mn in ("divd", "divdu"):
                a, b = wide_operand(a), wide_operand(b)
            node, dst = Node("OP", "quotient", t, a, b), reg(ops[0])
        elif mn == "mulhwu" and not dot:
            node = Node("OP", "mulhwu", get(reg(ops[1])), get(reg(ops[2])))
            dst = reg(ops[0])
        elif mn == "addic" and not dot and int(ops[2], 0) == -1 and ops[0] != ops[1]:
            if (k + 1 >= len(insns) or addrs[k + 1] != here + 4 or insns[k + 1][0] != "subfe"
                    or insns[k + 1][1][1:] != ops[:2]):
                raise Unknown("an unconsumed carry from addic")
            node, dst = Node("OP", "minus-one64", wide_operand(get(reg(ops[1])))), reg(ops[0])
        elif mn in ("subfe", "adde") and not dot:
            if k == 0 or addrs[k - 1] + 4 != here:
                raise Unknown("an unknown incoming carry")
            producer, args = insns[k - 1]
            if (mn == "subfe" and producer == "addic" and int(args[2], 0) == -1
                    and args[0] != args[1] and ops[1:] == args[:2]):
                relation = "!="
            elif (mn == "adde" and producer == "subfic" and int(args[2], 0) == 0
                    and args[0] != args[1] and set(ops[1:]) == set(args[:2])):
                relation = "=="
            else:
                raise Unknown("an unknown incoming carry")
            src = wide_operand(get(reg(args[1])))
            node, dst = Node("OP", "comparison", "ld", relation, src, Node("K", 0)), reg(ops[0])
        elif mn == "subfic":
            node = Node("OP", "-", Node("K", int(ops[2], 0)), get(reg(ops[1])))
            dst = reg(ops[0])
        elif mn == "addze":
            # after `srawi`, the carry rounds a signed division toward zero
            src = get(reg(ops[1]))
            if not (src.kind == "OP" and src.args[0] == ">>s" and src.args[2].kind == "K"):
                raise Unknown("addze")
            node, dst = Node("OP", "/", src.args[1], Node("K", 1 << src.args[2].args[0])), \
                reg(ops[0])
        elif mn in ("sld", "srd"):
            node = Node("OP", "<<64" if mn == "sld" else ">>64", get(reg(ops[1])),
                        get(reg(ops[2])))
            dst = reg(ops[0])
        elif mn == "sradi":
            node = Node("OP", ">>s64", get(reg(ops[1])), Node("K", int(ops[2])))
            dst = reg(ops[0])
        elif mn == "rldimi" and not dot:
            dst = reg(ops[0])
            old, src = get(dst), get(reg(ops[1]))
            if ops[2:] in (["32", "0"], ["0", "32"]) and (
                    old.kind == "PAIR" or old.kind == "K" and old.args[0] == 0):
                # Two words of a struct passed in one register.
                hi, lo = old.args if old.kind == "PAIR" else (old, old)
                word = struct_word(src, target)
                node = Node("PAIR", word, lo) if ops[2] == "32" else Node("PAIR", hi, word)
            else:
                shift, begin = int(ops[2]), int(ops[3])
                if begin <= 63 - shift and old.kind != "PAIR":
                    node = Node("OP", "insert64", old, src, shift, begin)
                    has_inserts = True
                else:
                    node = insert_field64(old, src, shift, begin)
        elif mn == "rldicl" and ops[2:] == ["32", "32"]:
            # the high word of a doubleword
            node, dst = Node("OP", "hi32", get(reg(ops[1]))), reg(ops[0])
        elif mn == "rldicl" and 0 < 64 - int(ops[2]) < 32 <= int(ops[3]) - (64 - int(ops[2])):
            # a word shifted right and masked, as a doubleword: the compiler
            # zero-extends a word it converts or hands on this way
            k, width = 64 - int(ops[2]), 64 - int(ops[3])
            src = get(reg(ops[1]))
            node = reciprocal_quotient(src, k, width)
            if node is None:
                node = Node("OP", ">>", src, Node("K", k))
                if width < 32 - k:
                    node = Node("OP", "&", node, Node("K", (1 << width) - 1))
                elif nonzero(node) is not node:
                    # the top bit of the negated absolute value, as a
                    # doubleword: a word converted to `_Bool`, which is
                    # handed on or returned zero-extended
                    node = Node("OP", "truth", nonzero(node).args[1])
            dst = reg(ops[0])
        elif mn in ("rldic", "rldicr", "rldicl", "rotldi") and not dot:
            shift = int(ops[2])
            begin = int(ops[3]) if mn in ("rldic", "rldicl") else 0
            end = int(ops[3]) if mn == "rldicr" else 63
            if mn == "rldic":
                end = 63 - shift
            node = field64(wide_operand(get(reg(ops[1]))), shift, doubleword_mask(begin, end))
            dst = reg(ops[0])
        elif mn == "andc":
            node = Node("OP", "&", get(reg(ops[1])), Node("OP", "~", get(reg(ops[2]))))
            dst = reg(ops[0])
        elif mn.rstrip("s") in FUSED:
            sym, negated = FUSED[mn.rstrip("s")]
            a, c, b = (get(reg(o)) for o in ops[1:4])
            node = Node("OP", sym, Node("OP", "f*", a, c), b)
            if negated:
                node = Node("OP", "fneg", node)
            dst = reg(ops[0])
        elif mn in ("add", "subf", "and", "or", "xor", "mullw", "slw", "srw"):
            a, b = get(reg(ops[1])), get(reg(ops[2]))
            if mn == "subf":
                a, b, sym = b, a, "-"
            else:
                sym = {"add": "+", "and": "&", "or": "|", "xor": "^", "mullw": "*",
                       "slw": "<<", "srw": ">>"}[mn]
            if sym == "|" and any(x.kind == "OP" and x.args[0] in ("field64", "|64")
                                  for x in (a, b)):
                if dot:
                    raise Unknown("a doubleword condition")
                sym, a, b = "|64", wide_operand(a), wide_operand(b)
            node, dst = product(sym, a, b) or Node("OP", sym, a, b), reg(ops[0])
        elif mn in ("slwi", "srwi", "clrlwi", "srawi"):
            src, n = get(reg(ops[1])), int(ops[2])
            if mn == "clrlwi":
                node = Node("OP", "&", src, Node("K", (1 << (32 - n)) - 1))
            else:
                node = Node("OP", {"slwi": "<<", "srwi": ">>", "srawi": ">>s"}[mn],
                            src, Node("K", n))
            node, dst = nonzero(node), reg(ops[0])
        elif mn in ("fadds", "fsubs", "fmuls", "fdivs", "fadd", "fsub", "fmul", "fdiv"):
            a, b = get(reg(ops[1])), get(reg(ops[2]))
            node = Node("OP", "f" + {"a": "+", "s": "-", "m": "*", "d": "/"}[mn[1]], a, b)
            if not mn.endswith("s"):
                doubles[id(node)] = node
            dst = reg(ops[0])
        elif mn in ("fsqrt", "fsqrts"):
            node = Node("OP", "sqrt" if mn == "fsqrt" else "sqrtf", get(reg(ops[1])))
            dst = reg(ops[0])
        elif mn == "fsel":
            # fsel d,a,c,b: a >= 0 ? c : b; the difference of two values
            # in `a` compares them, in double precision after a `fsub`
            a, c, b = (get(reg(o)) for o in ops[1:4])
            node, dst = Node("OP", "sel", a, c, b, id(a) in doubles), reg(ops[0])
        elif mn == "rlwinm":
            src = get(reg(ops[1]))
            sh, mb, me = int(ops[2]), int(ops[3]), int(ops[4])
            if mb > me:
                raise Unknown("rlwinm wrap")
            mask = ((1 << (32 - mb)) - 1) & ~((1 << (31 - me)) - 1) & 0xFFFFFFFF
            if sh == 0:
                node = Node("OP", "&", src, Node("K", mask))
            elif mask == (0xFFFFFFFF << sh) & 0xFFFFFFFF:
                node = Node("OP", "<<", src, Node("K", sh))
            elif mask == 0xFFFFFFFF >> (32 - sh):
                node = Node("OP", ">>", src, Node("K", 32 - sh))
            elif mask & ((1 << sh) - 1) == 0:
                node = Node("OP", "&", Node("OP", "<<", src, Node("K", sh)), Node("K", mask))
            elif mask < (1 << sh):
                node = Node("OP", "&", Node("OP", ">>", src, Node("K", 32 - sh)), Node("K", mask))
            else:
                # a rotation, which only a rotation back makes a value
                node = Node("ROT", src, Node("K", sh), Node("K", mask))
            node, dst = nonzero(node), reg(ops[0])
        elif mn == "rotlwi":
            # rotated, masked and rotated back: the bits the mask clears
            # cleared, which the compiler writes this way where a register
            # for the constant costs more
            src, n = get(reg(ops[1])), int(ops[2])
            if src.kind != "ROT" or (src.args[1].args[0] + n) % 32:
                raise Unknown("rotlwi")
            mask = src.args[2].args[0]
            mask = ((mask << n) | (mask >> (32 - n))) & 0xFFFFFFFF
            node, dst = Node("OP", "&", src.args[0], Node("K", mask)), reg(ops[0])
        else:
            raise Unknown(mn)
        regs[dst] = node
        written.add(dst)
        direct.discard(dst)
        if mn == "lwz" and ops[1].endswith("(%s)" % ops[0]) and dst in since:
            direct.add(dst)
        since.add(dst)
        if mn == "mr" and ops[1] in SAVED:
            copied.add(dst)
        else:
            copied.discard(dst)
        if mn == "andi." or dot:
            crs["cr0"] = ("w", node, Node("K", 0))
            merged.pop("cr0", None)
    if early - set(homes):
        raise Unknown("stack address")
    if any(e[0] == "store" and e[1] == "PAIR" for e in events):
        raise Unknown("a doubleword of two words")
    returned_records(events, event_at, calls, regs)
    if start is None and not open_end:
        record_copies(events, event_at, pair_regs, calls, regs)
        if len(events) == len(event_at):
            stack_records([events], calls, [regs.get(("r", 3)), regs.get(("f", 1))], [event_at])
    if any(x.kind == "ROT" for e in events for a in e[1:] for x in nodes_in(a)):
        raise Unknown("rlwinm rotate")
    area_end = min([e for e in saved_at if e < 0], default=0)
    sizes: dict = {}
    if any(tree_size(n, sizes) > MAX_TREE for n in
           [a for e in events for a in e[1:]] + list(regs.values())):
        raise Unknown("an expression too large to write")
    # Paths through a shared instruction agree on its load. A later load
    # of the same field has its own value, even if the intervening write
    # goes through a different pointer (for example a stack cursor).
    for event, site in zip(events, event_at):
        if event[0] == "load" and event[1].kind == "L":
            event[1].at = site
    return Lifted(address, events, regs, written, calls, base, slots, event_at,
                  frame, homes, area_end, fast_of([m for m, _o in insns]),
                  file_toc[0], file_slots, has_inserts,
                  start is None and toc_room([t for _w, t in rows]),
                  frozenset(e for kept in (conv, conv64, bits, fwords, sfields, sdwords)
                            for e in kept if e < 0))


# ---------------------------------------------------------------- types
def word_store(base, displacement, value):
    """Recover word arithmetic that addi alone can make look like a pointer.

    For the low word of a sum, the high bits of each addend drop out.
    Keep a relative offset read from its own object as a word even when
    the object address is held in a doubleword register.
    """
    if value.kind == "A" and base.kind == "G":
        load, delta = value.args
        if (load.kind == "L" and load.args[0] == "unsigned int"
                and load.args[2] == displacement and same_value(base, load.args[1])):
            return Node("OP", "+", load, Node("K", delta))
    if value.kind == "OP" and value.args[0] == "+":
        pointer, adjusted = value.args[1:]
        if pointer.kind == "L" and pointer.args[0] == "unsigned int" and adjusted.kind == "A":
            load, delta = adjusted.args
            if load.kind == "L" and load.args[0] == "unsigned int":
                owner = load.args[1]
                if owner.kind == "Z":
                    owner = owner.args[0]
                if owner is pointer:
                    return Node("OP", "relative-word", pointer, load, delta)
    return value


def same_value(a, b) -> bool:
    """Whether two values are made the same way."""
    if a is b:
        return True
    if not (isinstance(a, Node) and isinstance(b, Node)):
        return not isinstance(a, Node) and not isinstance(b, Node) and a == b
    return a.kind == b.kind and len(a.args) == len(b.args) and \
        all(same_value(x, y) for x, y in zip(a.args, b.args))


def reciprocal_quotient(src, shift, width):
    """Recover (u32)x / d from the high word of x*m followed by a shift.

    If m*d = 2**(32+shift) + e and 0 <= e <= 2**shift, the excess for
    any unsigned word is strictly less than 1/d. It cannot change the
    integer quotient, even at the last input before a multiple of d.
    """
    if src.kind != "OP" or src.args[0] != "mulhwu":
        return None
    a, b = src.args[1:]
    if a.kind == "K":
        a, b = b, a
    if b.kind != "K":
        return None
    magic = b.args[0] & 0xffffffff
    if magic == 0:
        return None
    scale = 1 << (32 + shift)
    d = (scale + magic - 1) // magic
    if (d > 0xffffffff or magic * d - scale > 1 << shift
            or (0xffffffff // d).bit_length() > width):
        return None
    return Node("OP", "quotient", "unsigned int", a, Node("K", d))


def struct_word(n, target: "Target"):
    """A word the code puts in a struct value: a float it moved to an
    integer register (`FW`), a float constant it read from the TOC as a
    word, or an integer."""
    if n.kind == "G":
        if target.elf.segment_for(n.args[0]) is None:
            float_literal(n.args[0])
            return Node("KF", n.args[0])
        raise Unknown("an address in a struct value")
    if n.kind == "PAIR":
        raise Unknown("a doubleword in a struct value")
    return n


def struct_values(snap: dict, takes: set, events, event_at) -> set:
    """The structures of four floats a call hands over by value, each in
    two registers, the first at an even position: at the positions
    `takes`, where the callee's own code reads one, and where the caller
    built both halves.  The first register of each gets the structure in
    `snap`, the second `TAIL`; returns the positions."""
    found = set()
    for j in range(0, 8, 2):
        a, b = snap.get(j), snap.get(j + 1)
        if a is None or b is None:
            continue
        built = a.kind == b.kind == "PAIR"
        if built:
            value = Node("SV", *(a.args + b.args))
            if "f" not in struct_kinds(value):
                continue
            SIZES["struct " + struct_name(struct_kinds(value))] = 16
        elif j not in takes:
            continue
        elif a.kind == b.kind == "P" and not a.args[0] % 2 and b.args[0] == a.args[0] + 1:
            value = Node("PS", a.args[0])
        elif a.kind == b.kind == "L" and a.args[0] == b.args[0] == "unsigned long long" \
                and not a.args[2] % 16 and b.args[2] == a.args[2] + 8 \
                and same_value(a.args[1], b.args[1]):
            SIZES[VEC4] = 16
            value = Node("L", VEC4, *a.args[1:])
            for i in [i for i, e in enumerate(events)
                      if e[0] == "load" and (e[1] is a or e[1] is b)][::-1]:
                if events[i][1] is a:
                    events[i] = ("load", value)
                else:
                    del events[i], event_at[i]
        else:
            continue
        snap[j], snap[j + 1] = value, TAIL
        found.add(j)
    return found


def struct_field(n):
    """The float a word of a loaded doubleword is (`SF`: the doubleword,
    the word's offset in it), or None.  A word loaded alone is a float of
    the struct too: a struct of three floats on 16 bytes, or of four
    whose last the code does not read, is copied as a doubleword and a
    word.  The doubleword may be one of the stack, where a call returned
    the struct (`returned_records`)."""
    if n.kind == "L" and n.args[0] == "unsigned int":
        return Node("SF", n, 0)
    if n.kind == "OP" and n.args[0] == "hi32":
        n, at = n.args[1], 0
    else:
        at = 4
    if n.kind == "P":
        # of a struct the caller handed over in two registers
        return Node("SF", n, at)
    if n.kind == "L" and n.args[0] == "unsigned long long":
        return Node("SF", n, at)
    return None


# a structure of two halfwords, as the code keeps it on the stack and hands
# it over, and the same at an address the compiler knows to be a word's
SHORTS = "struct " + "{fn}_halves"
SHORTS_ALIGNED = "struct " + "{fn}_aligned"
SHORTS_DECL = SHORTS + " {\n    unsigned short f_0;\n    unsigned short f_2;\n};\n\n"
ALIGNED_DECL = SHORTS_ALIGNED + " {\n    " + SHORTS + " h;\n} __attribute__((aligned(4)));\n\n"


def stored_halves(events, event_at, since: int, stack, at: int, handed: list):
    """The structure of two halfwords the code reads as a word at `at` on
    the stack, after it stored the two there: GCC keeps a structure that
    needs only the alignment of a halfword in memory, and copies or hands
    it over as a word (docs/COMPILER.md, a structure of two halfwords).
    The two halves read next to each other are the copy of a structure in
    memory; None when the code did not store both.  `handed` gains the
    halves copied, which the registers still hold."""
    found = {}
    for i, e in enumerate(events):
        if e[0] == "store" and e[2] is stack and at - 8 < e[3] < at + 4:
            if e[3] in (at, at + 2) and e[1] == "unsigned short" and i >= since:
                found[e[3] - at] = i
            elif e[3] + SIZES.get(e[1], 16) > at:
                return None
    if len(found) != 2:
        return None
    hi, lo = (events[found[d]][4] for d in (0, 2))
    if hi.kind == lo.kind == "L" and hi.args[0] == lo.args[0] == "unsigned short" \
            and lo.args[2] == hi.args[2] + 2 and same_value(hi.args[1], lo.args[1]):
        used = [e for i, e in enumerate(events) if i not in found.values()
                and not (e[0] == "load" and (e[1] is hi or e[1] is lo))
                and any(n is hi or n is lo for a in e[1:] for n in nodes_in(a))]
        if not used:
            whole = Node("L", SHORTS, hi.args[1], hi.args[2])
            first, last = sorted(found.values())
            events[last] = ("store", SHORTS, stack, at, whole)
            loads = [i for i, e in enumerate(events) if e[0] == "load" and (e[1] is hi or e[1] is lo)]
            for i in loads[:1]:
                events[i] = ("load", whole)
            for i in sorted(loads[1:] + [first], reverse=True):
                del events[i], event_at[i]
            handed += [hi, lo]
    return Node("L", SHORTS, stack, at)


def wordless(n):
    """A value without the extensions to a doubleword around it."""
    while n.kind == "Z":
        n = n.args[0]
    return n


def halves_value(word, events, since: int, stack, unread):
    """The structure of a word's size whose bytes the code puts below a
    zero in the register of an argument: one that needs less than a word's
    alignment, whose copy on the stack nothing reads again, or that the
    code hands over from where it is; None when `word` is no load."""
    word = wordless(word)
    if word.kind != "L" or word.args[0] in (SHORTS, SHORTS_ALIGNED):
        return word if word.kind == "L" else None
    if word.args[0] != "unsigned int" or word.args[1].kind == "SB":
        return None
    whole = Node("L", SHORTS_ALIGNED, *word.args[1:])
    at = next((i for i, e in enumerate(events) if i >= since and e[0] == "store" and e[2] is stack
               and e[1] == "unsigned int" and wordless(e[4]) is word and unread(e[3])), None)
    for i, e in enumerate(events):
        if i != at and any(n is word for a in e[1:] for n in nodes_in(a)) and e != ("load", word):
            return None                 # a word the code uses alone too
    for i, e in enumerate(events):
        if e[0] == "load" and e[1] is word:
            events[i] = ("load", whole)
    if at is None:
        return whole
    events[at] = ("store", SHORTS, stack, events[at][3], whole)
    return Node("L", SHORTS, stack, events[at][3])


def with_lookup(code: str, events) -> str | None:
    """The code with the inline routine it looks an entry up with, before
    the first declaration that is no structure's; None when the code
    reaches the table, or finds entries of two tables, itself too."""
    if "{fn}_find(" not in code:
        return code
    found = {n.args[1].args[0]: n.args[2:] for e in events for a in e[1:] for n in nodes_in(a)
             if n.kind == "LK"}
    if len(found) != 1:
        return None
    (table, (last, entries, handle, size, order)), = found.items()
    plain = "extern char g_%08X[];\n" % table
    if plain not in code or code.count("g_%08X" % table) > 1 or entries or last < 4:
        return None
    sides = ["item->f_%x - h" % handle, "h - item->f_%x" % handle]
    code = code.replace(plain, "extern struct {fn}_table g_%08X[];\n" % table)
    routine = ("static inline char *{fn}_find(unsigned int h)\n{\n"
               "    unsigned int i = h & 0xffff;\n    struct {fn}_item *item;\n\n"
               "    if (i > g_%08X->f_%x) {\n        return 0;\n    }\n"
               "    item = g_%08X->f_0 + i;\n"
               "    return (char *)((unsigned int)item & ~((int)((%s) | (%s)) >> 31));\n}\n\n"
               % (table, last, table, *(sides[::-1] if order else sides)))
    structs = ("struct {fn}_item {\n    char pad_0[0x%x];\n    unsigned int f_%x;\n"
               "    char pad_%x[0x%x];\n};\n\nstruct {fn}_table {\n    struct {fn}_item *f_0;\n"
               % (handle, handle, handle + 4, size - handle - 4))
    if last > 4:
        structs += "    char pad_4[0x%x];\n" % (last - 4)
    structs += "    unsigned int f_%x;\n};\n\n" % last
    at = re.search(r"^[^\n]*\{fn\}\([^;]*\)\n\{\n", code, re.M).start()
    return structs + code[:at] + routine + code[at:]


def with_halves(code: str) -> str:
    """The code with the structures of two halfwords it uses declared."""
    head = "" if SHORTS_ALIGNED + " " not in code else ALIGNED_DECL
    head = SHORTS_DECL + head if head or SHORTS + " " in code else ""
    return head + code


def stored_pair(events, stack, at: int):
    """The doubleword read at `at` on the stack where `events`, those since
    the last call, stored two words: the two in one register; None when
    they did not."""
    words = {}
    for e in events:
        if e[0] == "store" and e[2] is stack and at - 8 < e[3] < at + 8:
            words[e[3]] = e[4] if e[1] == "unsigned int" else None
    if sorted(words) != [at, at + 4] or None in words.values():
        return None
    return Node("OP", "|64", words[at + 4],
                Node("OP", "field64", words[at], 32, 0xFFFFFFFF00000000))


def returned_records(events, event_at, calls, regs) -> None:
    """A struct of floats a call returns: GCC hands the callee the address
    of the stack slot that receives it as a hidden first argument (`r3`),
    and the caller reads the slot back as a doubleword and a doubleword
    or a word, whose words it moves to float registers through the stack
    (`struct_field`).  When the code reads the slot only so, after the
    call, and uses its address for nothing else, the call returns the
    struct: `sret` (the slot, the struct's kinds - three floats when the
    second half is read as a word), the hidden argument dropped, and the
    loads read the struct the call returns (`RS`, the call).  The two
    doublewords may instead be stored as they are to a local of 16 bytes
    the code hands on: the struct the call returns is assigned to that
    local (`RV`, the call), whose words the code reads as its fields."""
    if len(events) != len(event_at):
        return
    for c in calls:
        a = (c.get("snap") or {}).get(0)
        if not isinstance(a, Node) or a.kind != "SA" or a.args[0] % 16 or c.get("stacked"):
            continue
        x = a.args[0]
        at = next((i for i, e in enumerate(events) if e[0] == "call" and e[1] == c["id"]), None)
        if at is None:
            continue
        here = [e[1] for e in events if e[0] == "load" and e[1].args[1].kind == "SB"
                and x <= e[1].args[2] < x + 16]
        loads = [e[1] for e in events[at + 1:] if e[0] == "load"
                 and e[1].args[1].kind == "SB" and x <= e[1].args[2] < x + 16]
        if not loads or len(loads) != len(here) or any(
                (n.args[0], n.args[2] - x) not in (("unsigned long long", 0),
                                                   ("unsigned long long", 8),
                                                   ("unsigned int", 8)) for n in loads):
            continue
        offsets = [n.args[2] - x for n in loads]
        if len(set(offsets)) != len(offsets):
            continue
        ids = {id(n) for n in loads}
        # the slot copied whole to a local: each doubleword stored once, to
        # the same place of a local on 16 bytes
        copies = [e for e in events if e[0] == "store" and e[1] == "unsigned long long"
                  and e[2].kind == "SB" and id(e[4]) in ids]
        into = None
        if copies:
            places = {e[3] - (e[4].args[2] - x) for e in copies}
            if len(copies) != 2 or len(loads) != 2 or len(places) != 1 \
                    or sorted(n.args[2] - x for n in loads) != [0, 8]:
                continue
            into = places.pop()
            if into % 16 or len({id(e[4]) for e in copies}) != 2:
                continue
        seen: set = set()

        def misused(n):
            """Whether `n` reads a load of the slot other than as a float
            of the struct, or the slot's address, or what the call
            returns in `r3`."""
            if not isinstance(n, Node) or id(n) in seen:
                return False
            seen.add(id(n))
            if n.kind == "SF" and id(n.args[0]) in ids and into is None:
                return False
            if id(n) in ids or n.kind == "SA" and n.args[0] == x \
                    or n.kind == "C" and n.args[0] == c["id"]:
                return True
            return any(misused(m) for m in n.args)
        if any(e[0] == "store" and e[2].kind == "SB" and x - 8 < e[3] < x + 16 for e in events):
            continue                    # the code writes the slot itself
        roots = [v for e in events if not (e[0] == "load" and id(e[1]) in ids)
                 and all(e is not y for y in copies) for v in e[1:]]
        for other in calls:
            snap = other.get("snap") or {}
            roots += [v for i, v in snap.items()
                      if not (other is c and i == 0) and i < max(other["arity"][1], 1)]
            fsnap = other.get("fsnap") or {}
            roots += [fsnap.get(i) for i in range(max(other.get("nf", 0), other.get("nfhi", 0)))]
            roots.append(other.get("fnptr"))
        # what the call left in r3 or f1 the function may return: not with
        # this call returning the struct, but a reason to refuse it only
        # when the code computes with it
        roots += [v for v in (regs.get(("r", 3)), regs.get(("f", 1)))
                  if not (isinstance(v, Node) and v.kind == "C" and v.args[0] == c["id"])]
        if any(misused(v) for v in roots):
            continue
        kinds = "fff" if ("unsigned int", 8) in [(n.args[0], n.args[2] - x) for n in loads] \
            else "ffff"
        record = Node("RS", c["id"])
        for n in loads:
            n.args = (n.args[0], record, n.args[2] - x)
        if into is not None:
            kinds = "ffff"
            t = "struct " + struct_name(kinds)
            SIZES[t] = 16
            first = min(copies, key=lambda e: e[3])
            gone = [i for i, e in enumerate(events)
                    if any(e is y for y in copies) or e[0] == "load" and id(e[1]) in ids]
            events[next(i for i, e in enumerate(events) if e is first)] = \
                ("store", t, first[2], into, Node("RV", c["id"]))
            for i in gone[::-1]:
                if events[i][0] != "store" or events[i][1] != t:
                    del events[i]
                    del event_at[i]
        lo, hi = c["arity"]
        c["snap"] = {i - 1: v for i, v in c["snap"].items() if i >= 1}
        c["arity"] = (max(lo - 1, 0), max(hi - 1, 0))
        c["fewer"] = [n - 1 for n in c["fewer"] if n >= 1]
        c["since"] = [i - 1 for i in c["since"] if i >= 1]
        if c["read"] is not None:
            c["read"] = {i - 1 for i in c["read"] if i >= 1}
        for field in ("unread", "prepared"):
            c[field] = [i - 1 for i in c[field] if i >= 1]
        c["sret"] = (x, kinds)


def struct_copies(nodes) -> list:
    """The doublewords whose words the code reads as floats, by the struct
    of four floats each is part of: [(load, the struct's first load, the
    doubleword's offset in it)], the struct starting on 16 bytes."""
    loads = []
    for root in nodes:
        for n in nodes_in(root):
            if n.kind == "SF" and n.args[0].kind != "P" \
                    and all(n.args[0] is not x for x in loads):
                loads.append(n.args[0])
    out, firsts = [], []
    for ld in loads:
        _t, b, d = ld.args
        start = d - d % 16
        first = next((f for f in firsts if f.args[2] - f.args[2] % 16 == start
                      and same_value(f.args[1], b)), None)
        if first is None:
            firsts.append(ld)
            first = ld
        out.append((ld, first, d - start))
    return out


def copied(copies: list) -> bool:
    """Whether the code copies a struct from memory, not one a call
    returns."""
    return any(first.args[1].kind != "RS" for _ld, first, _at in copies)


def copy_of(copies: list, load):
    """(the struct's first load, the offset) of a doubleword of a struct
    copy, or None."""
    if load.kind != "L" or load.args[0] not in ("unsigned long long", "unsigned int"):
        return None
    return next(((first, at) for ld, first, at in copies
                 if ld is load or same_value(ld, load)), None)


def copy_lines(load, copies: list, named: dict, ctx) -> list[str] | None:
    """The copy of a struct the code reads floats of, where its first
    doubleword is loaded; None when `load` is none of its doublewords."""
    got = copy_of(copies, load)
    if got is None:
        return None
    first, at = got
    lines = []
    name = next((v for f, v in named.items() if same_value(f, first)), None)
    if name is None and first.args[1].kind == "RS":
        # the struct a call returns: named where the call is
        name = named[first] = "r%d" % first.args[1].args[0]
    if name is None:
        if first.args[1].kind == "SB":
            raise Unknown("a struct copied on the stack")
        name = named[first] = "s%d" % len(named)
        _t, b, d = first.args
        start = d - d % 16
        lines.append("struct %s %s = %s;" % (
            struct_name("ffff"), name,
            "%s->%s" % (base_expr(b, ctx), field_name(b, start, VEC4, ctx))
            if ctx.fields is not None and struct_of(b, ctx) else
            "*(struct %s const *)%s" % (struct_name("ffff"), address_text(b, start, ctx))))
    ctx.copies[load] = (name, at)
    return lines


RECORD = "struct " + "{fn}_ivec4"


def record_copies(events, event_at, pair_regs, calls, regs) -> None:
    """A struct of 16 bytes aligned on 16 the code copies whole: the
    compiler moves it in two registers that follow each other (TImode),
    `ld rN` and `ld rN+1` from 16 bytes, then `std rN` and `std rN+1` to
    16 bytes.  The two loads and the two stores become the copy of a
    struct of four words, when neither doubleword is used anywhere else.
    Two doublewords copied apart take any two registers (DImode)."""
    if len(events) != len(event_at):
        return
    uses = collections.Counter()
    for e in events:
        for a in e[1:] if e[0] != "load" else e[1].args[1:]:
            for n in nodes_in(a) if isinstance(a, Node) else ():
                uses[id(n)] += 1
    for c in calls:
        for v in list((c.get("snap") or {}).values()) + list((c.get("fsnap") or {}).values()):
            for n in nodes_in(v) if isinstance(v, Node) else ():
                uses[id(n)] += 1
    for r in (("r", 3), ("f", 1)):
        for n in nodes_in(regs[r]) if isinstance(regs.get(r), Node) else ():
            uses[id(n)] += 1

    def loaded(n):
        got = pair_regs.get(id(n))
        return got[1] if got is not None and got[0] is n else None

    def stored(e):
        got = pair_regs.get(id(e))
        return got[1] if got is not None and got[0] is e else None
    stores = [e for e in events if e[0] == "store" and e[1] == "unsigned long long"
              and stored(e) is not None and isinstance(e[4], Node) and e[4].kind == "L"
              and e[4].args[0] == "unsigned long long" and loaded(e[4]) is not None]
    for first in stores:
        _s, _t, b, y, lo = first
        if y % 16 or lo.args[2] % 16 or first not in events:
            continue
        second = next((e for e in stores if e is not first and e[3] == y + 8
                       and same_value(e[2], b) and e[4].args[2] == lo.args[2] + 8
                       and same_value(e[4].args[1], lo.args[1])), None)
        if second is None or second not in events:
            continue
        hi = second[4]
        if loaded(hi) != loaded(lo) + 1 or stored(second) != stored(first) + 1 \
                or stored(first) != loaded(lo) or uses[id(lo)] != 1 or uses[id(hi)] != 1:
            continue
        SIZES[RECORD] = 16
        whole = Node("L", RECORD, lo.args[1], lo.args[2])
        for i, e in enumerate(events):
            if e[0] == "load" and e[1] is lo:
                events[i] = ("load", whole)
            elif e is first:
                events[i] = ("store", RECORD, b, y, whole)
        for gone in [i for i, e in enumerate(events)
                     if e is second or (e[0] == "load" and e[1] is hi)][::-1]:
            del events[gone]
            del event_at[gone]


VEC4 = "struct " + "{fn}_vec4"
# the second register of a structure of 16 bytes passed by value
TAIL = Node("TAIL")


def stack_records(blocks: list, calls, ends, sites=None) -> None:
    """A struct of four floats in the frame the code copies whole, in the
    events of `blocks`: the compiler moves it as two doublewords, in any
    two registers (DImode), from 16 bytes to 16 bytes, one side or both a
    local whose floats the code reads or writes, or that holds a struct
    the code makes.  The two loads and the two stores become the copy of
    the struct, when neither doubleword is used anywhere else.  `ends`
    are the values the function returns, and `sites`, when given, the
    addresses of the events of each block, kept in step."""
    def slot(b, d):
        return d if isinstance(b, Node) and b.kind == "SB" else None

    def where(n):
        return getattr(n, "at", None) or id(n)

    def doubles(n):
        return isinstance(n, Node) and n.kind == "L" and n.args[0] == "unsigned long long"
    floats, uses = set(), collections.Counter()
    for events in blocks:
        for e in events:
            if e[0] == "store" and e[1] in ("float", VEC4) and slot(e[2], e[3]) is not None:
                floats.add(e[3] // 16 * 16)
            roots = e[1].args[1:] if e[0] == "load" else e[1:]
            if e[0] == "load" and e[1].args[0] == "float":
                roots = (e[1],)
            for a in roots:
                for n in nodes_in(a) if isinstance(a, Node) else ():
                    if n.kind != "L":
                        continue
                    uses[where(n)] += 1
                    if n.args[0] == "float" and slot(*n.args[1:]) is not None:
                        floats.add(n.args[2] // 16 * 16)
    for c in calls:
        snap = c.get("snap") or {}
        roots = [v for i, v in snap.items() if i < max(c["arity"][1], 1)]
        for v in roots + list((c.get("fsnap") or {}).values()) + [c.get("fnptr")]:
            for n in nodes_in(v) if isinstance(v, Node) else ():
                uses[where(n)] += 1
    for v in ends:
        for n in nodes_in(v) if isinstance(v, Node) else ():
            uses[where(n)] += 1

    def pair(events):
        """(the two stores, the two loads) of a copy, or None."""
        stores = [e for e in events if e[0] == "store" and e[1] == "unsigned long long"
                  and doubles(e[4]) and uses[where(e[4])] == 1]
        for first in stores:
            _s, _t, b, y, lo = first
            _u, source, d = lo.args
            if y % 16 or d % 16:
                continue
            second = next((e for e in stores if e[3] == y + 8 and same_value(e[2], b)
                           and e[4].args[2] == d + 8
                           and same_value(e[4].args[1], source)), None)
            if second is not None and {slot(b, y), slot(source, d)} & floats:
                return first, second, lo, second[4]
        return None
    found = True
    while found:
        # a local a struct of floats is copied to is one too
        found = False
        for k, events in enumerate(blocks):
            got = pair(events)
            if got is None:
                continue
            found = True
            first, second, lo, hi = got
            SIZES[VEC4] = 16
            whole = Node("L", VEC4, lo.args[1], lo.args[2])
            whole.at = where(lo)
            new, done = [], set()
            for i, e in enumerate(events):
                if e[0] == "load" and where(e[1]) in (where(lo), where(hi)):
                    e = ("load", whole)
                elif e is first or e is second:
                    e = ("store", VEC4, first[2], first[3], whole)
                else:
                    new.append((i, e))
                    continue
                if e[0] not in done:            # where its first half is
                    new.append((i, e))
                done.add(e[0])
            if sites is not None:
                sites[k][:] = [sites[k][i] for i, _e in new]
            events[:] = [e for _i, e in new]
            floats |= {x for x in (slot(first[2], first[3]), slot(*lo.args[1:]))
                       if x is not None}


RETURNED = re.compile(r"^(?P<rt>char \*|struct \{fn\}_s\d+ \*)\{fn\}\((?P<t0>[^,()]*?)p0"
                      r"(?:, (?P<rest>[^()]*))?\)\n\{\n(?P<body>.*)\n\}\n\Z", re.S | re.M)
FILLED = re.compile(r"^    (?:p0->f_0|\*\(struct \{fn\}_ivec4 \*\)\(p0 \+ 0x0\)) = (?P<value>[^;]+);"
                    r"\n    return (?:\(char \*\))?p0;\Z")


def record_return(code: str) -> str | None:
    """The function that returns a record of 16 bytes, for the code that
    fills one at its first argument and returns that argument: GCC passes
    the address a function returns a record at as a hidden first argument
    (`r3`), and returns it.  The record is filled last and the argument is
    used for nothing else; None for any other code."""
    sig = RETURNED.search(code)
    if sig is None:
        return None
    body = sig.group("body")
    filled = FILLED.search(body)
    if filled is None or re.search(r"\bp0\b", body[:filled.start()]):
        return None
    head = code[:sig.start()]
    t0 = sig.group("t0").strip()
    if t0 != "char *":
        # the struct the hidden argument points to: the record alone
        tag = re.fullmatch(r"struct (\{fn\}_s\d+) \*", t0)
        if tag is None:
            return None
        whole = "struct %s {\n    struct {fn}_ivec4 f_0;\n};\n" % tag.group(1)
        if whole not in head:
            return None
        head = head.replace(whole, "").replace("struct %s;\n" % tag.group(1), "")
        if re.search(r"\b%s\b" % re.escape(tag.group(1)), head + body):
            return None
    params = sig.group("rest") or "void"
    lines = body[:filled.start()] + "    return %s;" % filled.group("value")
    return "%sstruct {fn}_ivec4 {fn}(%s)\n{\n%s\n}\n" % (head, params, lines)


def struct_return(code: str) -> str | None:
    """The function that returns a structure, for the code that writes the
    fields of the one its first argument points to and returns that
    argument on each of its paths: the compiler gives a local that every
    `return` names the place the caller gives (`out`), and returns that
    place.  None when the argument is used for anything but its fields."""
    sig = RETURNED.search(code)
    if sig is None:
        return None
    tag = re.fullmatch(r"struct (\{fn\}_s\d+) \*", sig.group("t0").strip())
    if tag is None:
        return None
    body, name = sig.group("body"), "struct " + tag.group(1)
    back = re.compile(r"\breturn (?:\(char \*\))?p0;")
    if not back.search(body) or len(re.findall(r"\breturn\b", body)) != len(back.findall(body)):
        return None
    body = re.sub(r"(?<!&)\bp0->", "out.", back.sub("return out;", body))
    if re.search(r"\bp0\b", body) or not re.search(r"\bout\.\w+ = ", body):
        return None
    return "%s%s {fn}(%s)\n{\n    %s out;\n%s\n}\n" % (
        code[:sig.start()], name, sig.group("rest") or "void", name, body)


# a statement that writes the record at the first argument, whole or a
# word of it, and one that writes a half of it
WHOLE = re.compile(r"^( *)\*\(struct \{fn\}_(\w+) \*\)\(p0 \+ 0x0\) = (.*);$", re.M)
WORD = re.compile(r"\*\((float|unsigned int|int)(?: const)? \*\)\(p0 \+ 0x([048c])\)")
HALVES = re.compile(r"^( *)\*\(unsigned long long \*\)\(p0 \+ 0x([08])\) = (.*);\n"
                    r"\1\*\(unsigned long long \*\)\(p0 \+ 0x([08])\) = (.*);$", re.M)
HALF_OF = re.compile(r"(?P<whole>l\d+)\.f_(?P<at>[08])\Z|"
                     r"(?P<base>\w+)->f_(?P<field>[0-9a-f]+)\Z|"
                     r"\*\(unsigned long long const \*\)\((?P<text>.*) \+ 0x(?P<off>[0-9a-f]+)\)\Z")


def halves_joined(code: str, record: str) -> str:
    """The two halves of a record copied one after the other to the first
    argument written as the copy of the whole `record`."""
    locals_ = {}

    def join(m):
        lo, hi = (m.group(3), m.group(5)) if m.group(2) == "0" else (m.group(5), m.group(3))
        if m.group(2) == m.group(4):
            return m.group(0)
        a, b = HALF_OF.match(lo), HALF_OF.match(hi)
        if a is None or b is None or a.lastgroup != b.lastgroup:
            return m.group(0)
        if a.group("whole"):
            if (a.group("whole"), a.group("at"), b.group("at")) != (b.group("whole"), "0", "8"):
                return m.group(0)
            value = a.group("whole")
            locals_[value] = locals_.get(value, 0) + 1
        elif a.group("base"):
            at = int(a.group("field"), 16)
            if a.group("base") != b.group("base") or int(b.group("field"), 16) != at + 8:
                return m.group(0)
            value = "*(struct %s const *)((char *)%s + 0x%x)" % (record, a.group("base"), at)
        else:
            at = int(a.group("off"), 16)
            if a.group("text") != b.group("text") or int(b.group("off"), 16) != at + 8:
                return m.group(0)
            value = "*(struct %s const *)(%s + 0x%x)" % (record, a.group("text"), at)
        return "%s*(struct %s *)(p0 + 0x0) = %s;" % (m.group(1), record, value)
    out = HALVES.sub(join, code)
    for name, n in locals_.items():
        # the local a call fills is a record too
        decl = re.search(r"^    struct (\{fn\}_\w+) %s;$" % name, out, re.M)
        if decl is None or len(re.findall(r"\b%s\.f_" % name, code)) != 2 * n:
            return code
        out = re.sub(r"\bstruct %s\b(?! \{)" % re.escape(decl.group(1)), "struct " + record, out)
        out = re.sub(r"^struct %s \{\n(?:    .*\n)*\};\n\n?" % re.escape(decl.group(1)), "", out, flags=re.M)
    return out


def one_record(code: str, kind: str = "vec4") -> str:
    """The code with the records it copies whole declared as those whose
    words it reads: one type for one object."""
    record, kinds = "{fn}_" + kind, kind[5:] or "ffff"
    code = re.sub(r"\{fn\}_ivec4\(0, 0, 0, 0\)", record + "(%s)" % ", ".join(
        "0" if k == "i" else "0.0f" for k in kinds), code)
    maker = "static inline struct %s %s(" % (record, record)
    if "static inline struct {fn}_ivec4 " in code and maker not in code:
        # the function that makes one goes with the declaration left
        code = code.replace(struct_decls(kinds, False), "")
    for made in (True, False):
        code = code.replace(struct_decls("iiii", made), "" if "struct %s {" % record in code
                            else struct_decls(kinds, made), 1)
    return code.replace("{fn}_ivec4", record)


def path_returns(code: str) -> list:
    """[(form, code)] of the function that returns a record of 16 bytes for
    the code that writes the one its first argument points to, whole or
    word by word, on several paths, and returns that argument: a local
    that every `return` names (`local`), and each whole record returned
    where it is written last (`each`)."""
    sig = RETURNED.search(code)
    if sig is None or sig.group("t0").strip() != "char *":
        return []
    names = set(re.findall(r"\{fn\}_(i?vec4(?:_\w+)?)\b", code))
    floats = "float" in {m.group(1) for m in WORD.finditer(code)} or \
        any(n != "ivec4" for n in names)
    typed = sorted(n for n in names if n not in ("ivec4", "vec4"))
    if len(typed) > 1 or typed and "vec4" in names:
        return []
    kind = typed[0] if typed else "vec4" if floats else "ivec4"
    record = "{fn}_" + kind
    code = halves_joined(code, record)
    if kind != "ivec4" and "ivec4" in names:
        code = one_record(code, kind)
    if "struct %s {" % record not in code:
        code = struct_decls({"ivec4": "iiii", "vec4": "ffff"}.get(kind, kind[5:]), False) + code
    sig = RETURNED.search(code)
    if sig is None:
        return []
    head, body = code[:sig.start()], sig.group("body")
    line = "struct %s {fn}(%s)\n{\n" % (record, sig.group("rest") or "void")
    out = []
    words = body
    each = re.sub(WHOLE.pattern + r"\n\1return (?:\(char \*\))?p0;", r"\1return \3;", body, flags=re.M)
    if not re.search(r"\bp0\b", each):
        out.append(("each", head + line + each + "\n}\n"))
    words = WHOLE.sub(r"\1out = \3;", body)
    words = WORD.sub(lambda m: "out." + "xyzw"[int(m.group(2), 16) // 4], words)
    words = re.sub(r"\breturn (?:\(char \*\))?p0;", "return out;", words)
    if not re.search(r"\bp0\b", words) and set(re.findall(r"\breturn\b[^;]*;", words)) == {"return out;"}:
        out.append(("local", "%s%s    struct %s out;\n%s\n}\n" % (head, line, record, words)))
    return out


ZERO_STORE = re.compile(r"\*\(unsigned int \*\)(\(.*\)|\w+) = 0;$", re.M)
ZERO_FIELD = re.compile(r"\b(\w+)->f_(\w+) = 0;")


def zero_floats(code: str) -> str | None:
    """The code with the words it sets to 0 written as floats, for one that
    sets the floats of a structure to 0 too: the register of the zeros is
    then a float's, and the compiler copies it for an integer.  A field
    the code also reads, or sets to something else, keeps its type.  None
    when there is nothing to change."""
    if not re.search(r"\{fn\}_vec4\w*\([^;]*\b0\.0f\b", code):
        return None
    out = ZERO_STORE.sub(r"*(float *)\1 = 0.0f;", code)
    owner = {m.group(2): m.group(1) for m in
             re.finditer(r"\bstruct (\{fn\}_s\d+) \*(?:const )?(\w+)\b", out)}
    fields = {(owner[m.group(1)], m.group(2)) for m in ZERO_FIELD.finditer(out)
              if m.group(1) in owner}
    for tag, field in sorted(fields):
        names = "|".join(sorted(re.escape(v) for v, t in owner.items() if t == tag))
        uses = re.findall(r"\b(?:%s)->f_%s\b(?! = 0;)" % (names, field), out)
        body = re.search(r"^struct %s \{\n(?:    .*\n)*?    (unsigned int) f_%s;\n"
                         % (re.escape(tag), field), out, re.M)
        if uses or body is None or re.search(r"\)->f_%s\b" % field, out):
            continue
        out = out[:body.start(1)] + "float" + out[body.end(1):]
        out = re.sub(r"\b(%s)->f_%s = 0;" % (names, field), r"\1->f_%s = 0.0f;" % field, out)
    return out if out != code else None


def with_record_returns(found: list) -> list:
    """The variants, and for each that fills a record or a structure at its
    first argument and returns it, the same function returning it."""
    out = list(found)
    for key, flags, code in found:
        for form, text in (("record-return", record_return(code)),
                           ("struct-return", struct_return(code))):
            if text is not None:
                out.append((key + "|" + form, flags, text))
        out += [("%s|%s-return" % (key, form), flags, text) for form, text in path_returns(code)]
        zeros = zero_floats(code)
        if zeros is not None:
            out.append((key + "|zeros", flags, zeros))
    return out


def pair_store(events, event_at, here, b, d, val) -> None:
    """A doubleword of two words stored: with the doubleword next to it,
    the store of a struct of four words (`SV`), where the first of the
    two is stored; alone, a store the lifter does not know yet."""
    for i, e in enumerate(events):
        if e[0] == "store" and e[1] == "PAIR" and abs(e[3] - d) == 8 \
                and same_value(e[2], b):
            first, second = (e[4], val) if e[3] < d else (val, e[4])
            sv = Node("SV", *(first.args + second.args))
            t = "struct " + struct_name(struct_kinds(sv))
            SIZES[t] = 16
            events[i] = ("store", t, e[2], min(e[3], d), sv)
            return
    events.append(("store", "PAIR", b, d, val))
    event_at.append(here)


# a struct of four words, as the code builds it: by its fields, float (f)
# or integer (i), its name
def struct_kinds(n) -> str:
    """The fields of a struct value: a float moved through the stack or a
    float constant is a float, a zero a float when another field is, or
    when the code copied it to another register first."""
    ks = ["f" if w.kind in ("FW", "KF") or isinstance(w, FloatZero)
          else "z" if w.kind == "K" and w.args[0] == 0 else "i" for w in n.args]
    zero = "f" if "f" in ks else "i"
    return "".join(zero if k == "z" else k for k in ks)


def struct_name(kinds: str) -> str:
    """A file defines its own (the name starts with the function's)."""
    return "{fn}_" + {"ffff": "vec4", "iiii": "ivec4", "fff": "vec3"}.get(kinds, "vec4_" + kinds)


def struct_value_text(n, ctx) -> str:
    kinds = struct_kinds(n)
    words = []
    for w, k in zip(n.args, kinds):
        if w.kind == "FW":
            w = w.args[0]
        if k == "f" and w.kind == "K":
            words.append("0.0f")
        else:
            words.append(c_expr(w, ctx))
    return "%s(%s)" % (struct_name(kinds), ", ".join(words))


def struct_decls(kinds: str, made: bool = True) -> str:
    """A struct of four words aligned on 16 bytes, and, when the code
    `made` one, the function that makes one."""
    name = struct_name(kinds)
    types = ["float" if k == "f" else "unsigned int" for k in kinds]
    fields = "xyzw"
    text = "struct %s {\n" % name
    text += "".join("    %s %s;\n" % (t, f) for t, f in zip(types, fields))
    text += "} __attribute__((aligned(16)));\n\n"
    if not made:
        return text
    text += "static inline struct %s %s(%s)\n{\n" % (
        name, name, ", ".join("%s %s" % (t, f) for t, f in zip(types, fields)))
    text += "    struct %s v;\n" % name
    text += "".join("    v.%s = %s;\n" % (f, f) for f in fields)
    text += "    return v;\n}\n\n"
    return text


def ptr_name(t: str) -> str:
    return t if t.endswith("*") else t + " "


# the most operations one expression of a function is written with: a value
# the code computes once and uses many times is written as often as it is
# used, and a source that big writes its values in variables
MAX_TREE = 4000


def tree_size(n, sizes: dict) -> int:
    """The number of values `n` is written with, counted up to past
    MAX_TREE; `sizes` keeps those of the values already counted."""
    if not isinstance(n, Node):
        return 0
    got = sizes.get(id(n))
    if got is None:
        got = 1
        for a in n.args:
            got = min(got + tree_size(a, sizes), MAX_TREE + 1)
        sizes[id(n)] = got
    return got


def scaled(n) -> tuple:
    """(value, factor): a value shifted left or multiplied by constants is
    that value times their product; any other value is itself times 1."""
    if isinstance(n, Node) and n.kind == "OP" and n.args[0] in ("<<", "*")             and isinstance(n.args[2], Node) and n.args[2].kind == "K":
        x, c = scaled(n.args[1])
        k = n.args[2].args[0]
        return x, (c << k if n.args[0] == "<<" else c * k)
    return n, 1


def product(sym, a, b):
    """The sum or the difference of two multiples of one value as that
    value times a constant, or None: the compiler writes a product by a
    constant as shifts and sums of the value when they are cheaper than a
    multiplication, and the order it computes them in is its own."""
    if sym not in ("+", "-"):
        return None
    (x, i), (y, j) = scaled(a), scaled(b)
    if x is not y or i == j == 1:
        return None
    k = i + j if sym == "+" else i - j
    if not 1 < k < 1 << 31:
        return None
    return Node("OP", "*", x, Node("K", k))


def float_count(fsnap, since, events) -> int:
    """How many floating point arguments a call takes: f1 up to the
    highest register written since the last call, when every register
    below it holds a value; a top register whose value another argument
    is computed from, or that a store since the last call wrote, is a
    temporary."""
    written = sorted((r[1] - 1 for r in since if r[0] == "f" and 1 <= r[1] <= 13),
                     reverse=True)
    nf = next((w + 1 for w in written if all(fsnap[i] is not None for i in range(w + 1))), 0)
    # the words of a struct the code built, and what they are computed
    # from, are temporaries too; below them, a register nothing wrote
    # since is no argument either
    words = {id(x) for e in events if e[0] == "store" and e[4].kind == "SV"
             for w in e[4].args for x in nodes_in(w.args[0] if w.kind == "FW" else w)}
    below_words = False
    while nf:
        top = fsnap[nf - 1]
        # an integer only read back to be converted is no argument
        temp = top.kind == "OP" and top.args[0] == "bits"
        if not temp and nf - 1 in written:
            used = {id(e[4]) for e in events if e[0] == "store"} | words
            for i in range(nf - 1):
                used |= {id(x) for x in nodes_in(fsnap[i]) if x is not fsnap[i]}
            temp = id(top) in used
            below_words = below_words or id(top) in words
        elif below_words and nf - 1 not in written:
            temp = True
        if not temp:
            break
        nf -= 1
    return nf


def call_args(c, layout="pack") -> list:
    """The arguments of a call in the callee's order, (node, whether a
    float).  An argument takes the doubleword slot of its position, an
    integer the register r3 + slot; a float takes the next floating point
    register, and the slot of an integer that the callee's own code does
    not read or, when that is not measured, that the caller did not write
    - the first ones (`pack`) or the last ones (`high`) - or one after the
    integers (`after`)."""
    n, nf = c["n"], c.get("nfn", c.get("nf", 0))
    pads = c.get("pads") or set()
    slots = {j: (c["snap"][j], False) for j in range(n) if j not in pads}
    if n < 8 and c["snap"].get(n) is TAIL:
        raise Unknown("half a structure")
    if any(a is None for a, _f in slots.values()):
        layout = "pack"         # a float's position, whose register holds no value
    read = c.get("read")
    taken = c["since"] if read is None else read | set(c["unread"]) - set(c["prepared"])
    stacked = c.get("stacked") or ()
    free = [j for j in range(n) if j not in taken and j not in stacked] if layout != "after" else []
    if pads & set(free):
        # the register that aligns a structure is the last a float takes
        some = [j for j in free if j not in pads][:nf]
        free = sorted(some + sorted(pads & set(free))[:nf - len(some)])
    if layout == "high":
        free = free[-nf:] if nf else []
    for i in range(nf):
        j = free.pop(0) if free else max(slots, default=-1) + 1
        slots[j] = (c["fsnap"][i], True)
    if any(a is None for a, _f in slots.values()):
        raise Unknown("an argument that holds no value")
    return [slots[j] for j in sorted(slots) if slots[j][0] is not TAIL]


def arity_choices(c, more=False) -> list:
    """A call's arities, the number of its integer arguments; with `more`,
    the fewer ones, and the (integers, floats) pairs that pass on floats
    the function received unchanged."""
    out = list(range(c["arity"][0], c["arity"][1] + 1))
    if more:
        out += c["fewer"] + [(n, k) for k in range(c["nf"] + 1, c.get("nfhi", 0) + 1)
                             for n in range(c["arity"][0], c["arity"][1] + 1)][:4]
    return out


def agreeing_arities(calls, more=False, count=8, skip=()) -> list[tuple]:
    """The first `count` sets of arities, one for each call, in the order
    of the product of their choices (`arity_choices`), that give the calls
    of one callee one arity, since a callee has one prototype - but a
    variadic one, whose calls may each hand another number; with `more`,
    from the choices with fewer arguments too, and none of the sets in
    `skip`.  A call through a pointer agrees with no other."""
    owner, groups = [], {}
    for i, c in enumerate(calls):
        key = c["target"] if c.get("fnptr") is None and not c.get("named") else ("alone", i)
        owner.append(groups.setdefault(key, len(groups)))
    # each choice as (integers, floats); where the calls of one callee
    # pass on different numbers of floats, a call may pass fewer: a float
    # register the code wrote for its own use holds no argument
    floats = {}
    for c, g in zip(calls, owner):
        floats.setdefault(g, set()).add(c.get("nf", 0))
    shared = [None] * len(groups)
    for c, g in zip(calls, owner):
        nf = c.get("nf", 0)
        mine = [x if isinstance(x, tuple) else (x, nf) for x in arity_choices(c, more)]
        if len(floats[g]) > 1:
            mine += [(n, k) for k in range(nf - 1, min(floats[g]) - 1, -1)
                     for n in range(c["arity"][0], c["arity"][1] + 1)]
        shared[g] = mine if shared[g] is None else [n for n in shared[g] if n in mine]
    out = []
    for pick in itertools.product(*shared):
        arities = tuple(pick[g] if pick[g][1] != c.get("nf", 0) else pick[g][0]
                        for c, g in zip(calls, owner))
        if arities not in skip:
            out.append(arities)
            if len(out) == count:
                break
    return out


def global_offset(n):
    return n is not None and n.kind == "A" and n.args[0].kind == "G" and n.args[1] != 0


def has_global_offset(calls, returns=()):
    return (any(global_offset(n) for n in returns)
            or any(global_offset(n) for c in calls for n in c["snap"].values()))


def offset_modes(calls, returns):
    returns = list(returns)
    values = returns + [v for c in calls for v in c["snap"].values()]
    globals_used = has_global_offset(calls, returns)
    modes = [(False, False)]
    if globals_used:
        modes.append((True, False))
        if any(n is not None and n.kind == "G" for c in calls for n in c["snap"].values()):
            modes.append(("every", False))
    if any(n is not None and n.kind == "A" and n.args[0].kind in ("P", "L", "C")
           and n.args[1] != 0 for n in values):
        modes.append((globals_used, True))
    return modes


def wide_offset(n, globals_used, registers):
    if globals_used and global_offset(n):
        return Node("OP", "global-offset", *n.args)
    if globals_used == "every" and n is not None and n.kind == "G":
        # the global itself, handed as the doublewords of its sums are
        return Node("OP", "global-offset", n, 0)
    if (registers and n is not None and n.kind == "A" and n.args[0].kind in ("P", "L", "C")
            and n.args[1] != 0):
        return Node("OP", "register-offset", *n.args)
    return n


def set_arity(c, n, layout, wide_globals=False, wide_registers=False) -> None:
    """Give a call the arity of a plan."""
    c["n"], c["nfn"] = n if isinstance(n, tuple) else (n, c.get("nf", 0))
    args = call_args(c, layout)
    if wide_globals or wide_registers:
        # A sum reaching the call without truncation can be a doubleword
        # argument even when the callee subsequently uses it as an address.
        args = [(a if f else wide_offset(a, wide_globals, wide_registers), f) for a, f in args]
    c["args"] = args


def float_type(n, roles, ctype) -> str:
    """The type of a float argument."""
    t = "float"
    if n.kind == "F":
        t = roles.get(("f", n.args[0]), "float")
    elif n.kind == "L":
        t = n.args[0]
    elif n.kind == "C":
        t = ctype.get(n.args[0], "float")
    elif n.kind == "OP" and n.args[0] == "fcfid":
        t = "double"
    return t if t in ("float", "double") else "float"


def arg_types(c, roles, ptrloads, ctype) -> list[str]:
    """The types of a call's arguments, in the callee's order."""
    return [float_type(a, roles, ctype) if f else arg_type(a, roles, ptrloads, ctype)
            for a, f in c["args"]]


# what a compare says of its operands' types
COMPARE_TYPES = {"w": "int", "lw": "unsigned int", "d": "ptr", "ld": "ptr", "f": "float"}


# the types a caller extends to the register
NARROW = ("unsigned char", "signed char", "unsigned short", "short", "_Bool")
WORDS = ("unsigned int", "unsigned long long")


def wide_arguments(events, calls, rets) -> set:
    """The arguments the code reads above their low halfword: shifted down
    by sixteen bits or more, or masked there.  The caller extends an
    argument of eight or sixteen bits, so those bits say nothing of one."""
    out, seen = set(), set()
    roots = [a for e in events for a in e[1:]] + list(rets) + \
        [a for c in calls for a, _f in c.get("args", ())]
    for root in roots:
        for n in nodes_in(root, seen):
            if n.kind == "OP" and n.args[0] in (">>", "&") and len(n.args) == 3 \
                    and n.args[1].kind == "P" and isinstance(n.args[2], Node) \
                    and n.args[2].kind == "K" \
                    and n.args[2].args[0] >= (16 if n.args[0] == ">>" else 0x10000):
                out.add(n.args[1].args[0])
    return out


def analyse(events, calls, ret, more_rets=(), extra=(), counters=None, plain=None):
    """Parameter roles, pointer loads, call result types; `more_rets` are
    the values the other returns of a function with branches give, and
    `extra` (value, the type it is wanted as) pairs the code reads
    elsewhere - where a loop's variables start, and what a round makes
    of them.  `counters` gives the type of the variables that hold a
    number: a counter plus a constant is no address.  `plain` gives those
    of other variables, and of arguments (("p", i))."""
    looped = counters is not None
    counters = dict(counters or {})
    plain = plain or {}
    counters.update((v, t) for v, t in plain.items() if type(v) is int)
    roles, ptrloads, ctype = {("v", v): t for v, t in counters.items()}, set(), {}
    for v, t in plain.items():
        if type(v) is not int:
            roles[v[1]], roles[("plain", v[1])] = t, True
    # a value many others share is walked once for each type it is wanted
    # as: walked again, it changes nothing but the type of a float
    # argument, which the last walk sets - `done` keeps the types the walk
    # set last, and `floats` every one set, in order
    done, floats = {}, []

    def walk(n, want):
        again = done.get((id(n), want))
        if again is not None:
            roles.update(again)
            floats.extend(again.items())
            return
        start = len(floats)
        visit(n, want)
        done[(id(n), want)] = dict(floats[start:])

    def visit(n, want):
        k = n.kind
        if k == "P":
            i = n.args[0]
            if ("p", i) in plain:
                pass
            elif want == "ptr" or roles.get(i) == "char *":
                roles[i] = "char *"
            elif i not in roles:
                roles[i] = want
        elif k == "F":
            roles[("f", n.args[0])] = want
            floats.append((("f", n.args[0]), want))
        elif k == "V":
            i = ("v", n.args[0])
            if n.args[0] in counters:
                pass
            elif want == "ptr" or roles.get(i) == "char *":
                roles[i] = "char *"
            elif i not in roles or roles[i] == "load":
                roles[i] = want
        elif k == "LK":
            walk(n.args[0], "unsigned int")
        elif k == "L":
            walk(n.args[1], "ptr")
            if (want == "ptr" or n.args[1].kind == "LK") and n.args[0] == "unsigned int":
                ptrloads.add(n)         # a pointer is a word: a byte plus a constant is a number
        elif k == "A":
            walk(n.args[0], "ptr")
        elif k == "X":
            walk(n.args[0], "ptr")
            walk(n.args[1], "int")
        elif k == "Z":
            walk(n.args[0], "ptr" if n.args[0].kind in ("A", "C") else want)
        elif k in ("G", "KF", "KD"):
            pass
        elif k == "SV":
            for w, t in zip(n.args, struct_kinds(n)):
                walk(w, "float" if t == "f" else "unsigned int")
        elif k == "FW":
            walk(n.args[0], want)
        elif k == "SF" and n.args[0].kind == "P" or k == "PS":
            # a structure passed by value: one parameter, two registers
            i = n.args[0] if k == "PS" else n.args[0].args[0] // 2 * 2
            roles[i], roles[("tail", i + 1)] = VEC4, True
        elif k == "SF":
            walk(n.args[0], "load")
        elif k == "C":
            i = n.args[0]
            t = "char *" if want == "ptr" else want
            if ctype.get(i) in (None, "int"):
                ctype[i] = t
        elif k == "OP" and want == "ptr" and index_parts(n) is not None:
            # a base plus a sign-extended index: the element of an array
            base, i, scale, c = index_parts(n)
            walk(base, "ptr")
            if scale == 1 and not c:
                # only extended: an unsigned value converted to `int`
                walk(i, "unsigned int")
            else:
                walk(next(a for a in n.args[1:] if a is not base), "int")
        elif k == "OP" and want == "ptr" and n.args[0] == "+" and n.args[1].kind == "V" \
                and n.args[2].kind == "K":
            walk(n.args[1], "ptr")
        elif k == "OP" and want == "ptr" and n.args[0] == "+" and looped \
                and n.args[1].kind in ("P", "V", "L") and not number(n.args[1], roles):
            # the compiler adds an index to a pointer, not the other way
            walk(n.args[1], "ptr")
            walk(n.args[2], "int")
        elif k == "OP":
            op = n.args[0]
            if op == "extsw":
                walk(n.args[1], "int")
            elif op in ("nonzero", "truth", "equal"):
                for a in both_of(n.args[1]):
                    walk(a, "int")
            elif op == "frsp":
                walk(n.args[1], "double")   # rounded to single: it was a double
            elif op == "fcfid":
                # an integer the code did not sign-extend: an unsigned one,
                # a call's result whose high word is cleared too
                a = n.args[1]
                walk(a.args[0] if a.kind == "Z" and a.args[0].kind == "C" else a, "unsigned int")
            elif op in ("sqrt", "sqrtf", "sel"):
                # a `fsel` after a `fsub` compares doubles: -ffast-math
                # computes the difference of floats in single precision
                double = op == "sqrt" or op == "sel" and n.args[4]
                for a in n.args[1:4]:
                    if double and a.kind == "OP" and a.args[0] == "f-":
                        walk(a.args[1], "double")
                        walk(a.args[2], "double")
                    elif isinstance(a, Node):
                        walk(a, "double" if double else "float")
            elif op == "insert64":
                walk(n.args[1], "unsigned long long")
                walk(n.args[2], "unsigned long long")
            elif op == "minus-one64":
                walk(n.args[1], "unsigned long long")
            elif op == "relative-word":
                walk(n.args[1], "ptr")
                walk(n.args[2], "unsigned int")
            elif op == "register-offset":
                walk(n.args[1], "unsigned long long")
            elif op == "quotient":
                walk(n.args[2], n.args[1])
                walk(n.args[3], n.args[1])
            elif op == "mulhwu":
                walk(n.args[1], "unsigned int")
                walk(n.args[2], "unsigned int")
            elif op == "comparison":
                for operand in n.args[3:]:
                    walk(operand, PREDICATE_TYPES[n.args[1]])
            elif op in ("field64", "|64"):
                walk(n.args[1], "unsigned long long")
                if op == "|64":
                    walk(n.args[2], "unsigned long long")
            elif op in ("<<64", ">>64", "hi32", ">>s64"):
                walk(n.args[1], "long long" if op == ">>s64" else "unsigned long long")
                if len(n.args) > 2:
                    walk(n.args[2], "int")
            elif op == "zext":
                walk(n.args[1], "unsigned char" if n.args[2] == 56 else "unsigned short")
            elif op == "ll":
                walk(n.args[1], "long long")
            else:
                for a in n.args[1:]:
                    if isinstance(a, Node):
                        walk(a, "float" if op.startswith("f") else "int")
    for c in calls:
        # an argument a variadic routine does not name keeps its own type:
        # one the code cuts to 32 bits is unsigned, or a pointer
        for a, _f in c["args"][c.get("named") or len(c["args"]):]:
            if a.kind == "Z":
                walk(a, "unsigned int")
    for e in events:
        if e[0] == "load":
            walk(e[1], "load")
        elif e[0] == "store":
            walk(e[2], "ptr")
            walk(e[4], e[1])
        elif e[0] == "cond":
            kind, a, b = e[1].args
            for n in (a, b):
                if n.kind == "A" and kind in ("w", "lw"):
                    # an integer plus a constant, compared as an integer
                    walk(n.args[0], COMPARE_TYPES[kind])
                elif n.kind == "P" and kind in ("d", "ld"):
                    # an argument compared in its 64 bits: one of eight or
                    # sixteen, which the caller extends to the register; a
                    # word is compared in 32, and a pointer is one
                    if roles.get(n.args[0]) not in NARROW + ("char *",):
                        roles[n.args[0]] = "unsigned char"
                else:
                    walk(n, COMPARE_TYPES[kind])
    for c in calls:
        for a, f in c["args"]:
            walk(a, "float" if f else "int")
        if c.get("fnptr") is not None:
            walk(c["fnptr"], "ptr")
    for r in (ret,) + tuple(more_rets):
        if r is not None:
            walk(r, "unsigned long long" if r.kind == "C" else "unsigned int")
    for n, want in extra:
        walk(n, want)
    wide = wide_arguments(events, calls, (ret,) + tuple(more_rets))
    for i in wide:
        if roles.get(i) in NARROW:
            roles[i] = "unsigned int"
    agree_on_pointers(calls, walk, roles, ptrloads, ctype)
    for i in range(len(calls)):
        ctype.setdefault(i, "void")
        # the type its own code returns, for a routine of the same file
        if ctype[i] in WORDS and i in pointed_at(events):
            ctype[i] = "char *"         # stored as a word, and read through
        known = calls[i].get("result")
        if known and (ctype[i] in ("int", "unsigned int") or ctype[i] == "char *"
                      and known == "int" and i not in pointed_at(events)):
            ctype[i] = known
        if calls[i].get("sret") is not None:
            ctype[i] = "struct " + struct_name(calls[i]["sret"][1])
    return roles, ptrloads, ctype


def pointed_at(events) -> set[int]:
    """The calls whose result the events read or write through."""
    found = set()
    for e in events:
        bases = [e[2]] if e[0] == "store" else []
        bases += [m.args[1] for x in e[1:] if isinstance(x, Node) for m in nodes_in(x)
                  if m.kind == "L" and isinstance(m.args[1], Node)]
        for b in bases:
            while isinstance(b, Node) and b.kind in ("A", "Z"):
                b = b.args[0]
            if isinstance(b, Node) and b.kind == "C":
                found.add(b.args[0])
    return found


def agree_on_pointers(calls, walk, roles, ptrloads, ctype) -> None:
    """The calls of one callee give it one prototype (`agreeing`): a value
    one call passes where another passes a pointer is a pointer, and so is
    a result one call tests where another's is used as a pointer."""
    def pointer(n) -> bool:
        k = n.kind
        if k == "P":
            return roles.get(n.args[0]) == "char *"
        if k == "V":
            return roles.get(("v", n.args[0])) in ("char *", "ptr", "load")
        if k == "L":
            return n in ptrloads
        if k == "C":
            return ctype.get(n.args[0]) == "char *"
        return k in ("A", "Z", "G", "X", "SA", "AP")

    groups = {}
    for i, c in enumerate(calls):
        if c.get("fnptr") is None:
            groups.setdefault(c["target"], []).append(i)
    for _ in range(3):
        changed = False
        for idx in groups.values():
            if len(idx) < 2:
                continue
            if any(ctype.get(i) == "char *" for i in idx):
                for i in idx:
                    if ctype.get(i) in ("int", "unsigned int"):
                        ctype[i] = "char *"
                        changed = True
            n = len(calls[idx[0]]["args"])
            if any(len(calls[i]["args"]) != n for i in idx):
                continue
            for j in range(n):
                column = [calls[i]["args"][j] for i in idx]
                if any(f for _a, f in column) or not any(pointer(a) for a, _f in column):
                    continue
                for a, _f in column:
                    if not pointer(a) and a.kind in ("P", "V", "L", "C"):
                        walk(a, "ptr")
                        changed = True
        if not changed:
            break


def load_type(n) -> str:
    """The type of the value a load gives."""
    return SHORTS if n.args[0] == SHORTS_ALIGNED else n.args[0]


def number(n, roles) -> bool:
    """Whether a value is a variable that holds a number, plus a constant
    or not."""
    while n.kind in ("A", "Z"):
        n = n.args[0]
    if n.kind == "P":
        return ("plain", n.args[0]) in roles
    return n.kind == "V" and roles.get(("v", n.args[0])) in ("int", "unsigned int")


def arg_type(n, roles, ptrloads, ctype):
    k = n.kind
    if k == "P":
        return roles.get(n.args[0], "int")
    if k == "V":
        t = roles.get(("v", n.args[0]), "int")
        return "char *" if t in ("ptr", "load") else t
    if k == "OP" and n.args[0] in ("global-offset", "register-offset"):
        return "unsigned long long"
    if k == "OP" and n.args[0] == "truth":
        return "_Bool"
    if k == "OP" and n.args[0] in ("fctiwz", "fctiduz"):
        # the word read back after the conversion, passed as it is: the
        # compiler extends the sign of an `int` it passes
        return "unsigned int"
    if k == "OP" and n.args[0] == "zext" and roles.get("narrow"):
        return "unsigned char" if n.args[2] == 56 else "unsigned short"
    if k == "K" or k == "OP":
        return "int"
    if k == "L":
        return "char *" if n in ptrloads else load_type(n)
    if k == "C":
        return ctype[n.args[0]]
    if k in ("A", "Z") and number(n, roles):
        return "unsigned int"
    if k in ("A", "Z", "G", "X"):
        return "char *"
    if k == "KF":
        return "float"
    if k == "KD":
        return "double"
    if k in ("SA", "AP"):
        return roles[(k.lower(), n.args[0])]
    if k == "SV":
        return "struct " + struct_name(struct_kinds(n))
    if k == "PS":
        return VEC4
    raise Unknown("arg " + k)


# ---------------------------------------------------------------- C text
class Ctx:
    def __init__(self, ptrloads, ctype, roles=None):
        self.roles = roles or {}
        self.local = {}
        self.used = set()       # the choices of the plan the code looked at
        self.indexes = set()    # the variables loops are written with as indexes
        self.field_statements = None
        self.field_count = 0
        self.overlaid_words = []
        self.used_word_view = False
        self.wide_globals = False
        self.wide_registers = False
        self.large_fields = False
        self.ptrloads = ptrloads
        self.ctype = ctype
        # base -> the struct it points to, when the code names the fields
        # (ppu_branch.py); None: every access is a cast of the base plus
        # an offset
        self.structs = None
        # (base, offset, type) -> the name of the field, for those not named
        # after their offset (ppu_branch.united_fields); `key` identifies the
        # base.  None: every field is
        self.fields = None
        self.key = None
        self.records = set()    # the (base, offset) of the records
        # (base, offset) -> the struct the pointer that field holds points
        # to, "char" when the code names none
        self.pointees = None
        self.sizes = {}         # the bytes of the structures an array holds
        self.vtypes = None      # the variables' types, to write a comparison's sign
        # the locals on the stack: offset -> the C of what is there, and
        # ("sa", offset) -> the C of its address (StackLayout)
        self.stack = {}
        # a doubleword of a struct the code copied -> (the struct's name,
        # the doubleword's offset in it)
        self.copies = {}
        # the bases of struct stores at an offset (struct_views)
        self.views = []
        # the structs of the array members an access at an index names,
        # (name, fields) in order (index_access); None: no array members
        self.arrays = []

    def emit(self, body, line):
        if self.field_statements:
            body.extend(self.field_statements)
            self.field_statements.clear()
        body.append(line)


def struct_of(b, ctx):
    """The struct a base points to when the code names its fields, or None."""
    if ctx.structs is None:
        return None
    while b.kind == "Z":
        b = b.args[0]
    return ctx.structs.get(b)


def is_pointer(n, ctx) -> bool:
    """Whether the C text of a value is a pointer: a word the code keeps in
    a pointer, an address, or the sum of one and an integer."""
    k = n.kind
    if k in ("Z", "A"):
        return is_pointer(n.args[0], ctx)
    if k in ("G", "SA", "AP"):
        return True
    if k == "L":
        return n in ctx.ptrloads or bool(ctx.pointees) and n.args[1].kind != "SB" and \
            (ctx.key(unwidened(n.args[1])), n.args[2]) in ctx.pointees and \
            field_name(n.args[1], n.args[2], n.args[0], ctx) == "f_%x" % n.args[2]
    if k in ("P", "V", "C"):
        return arg_type(n, ctx.roles, ctx.ptrloads, ctx.ctype).endswith("*")
    if k == "X" or k == "OP" and n.args[0] == "+":
        return any(is_pointer(x, ctx) for x in n.args[-2:])
    return k == "OP" and n.args[0] == "-" and is_pointer(n.args[1], ctx) and \
        not is_pointer(n.args[2], ctx)


def unwidened(n):
    while n.kind == "Z":
        n = n.args[0]
    return n


def as_word(n, ctx) -> str:
    """A value as an operand of an integer operation, which C does not
    allow a pointer."""
    text = c_expr(n, ctx)
    return "(unsigned int)" + text if is_pointer(n, ctx) else text


# the operations C defines for integers only
INTEGER_OPS = ("&", "|", "^", "<<", ">>", "*", "/", "%")


def as_bytes(n, ctx) -> str:
    """A value in an address computation: a pointer to a struct is cast to
    `char *`, so that an offset counts bytes."""
    text = c_expr(n, ctx)
    return "(char *)" + text if struct_of(n, ctx) else text


def const(v: int) -> str:
    return str(v) if -10 < v < 10 else ("%#x" % v if v >= 0 else "-%#x" % -v)


def c_expr(n, ctx):
    k = n.kind
    if n in ctx.local:
        return ctx.local[n]
    if k in ("P", "PS"):
        return "p%d" % n.args[0]
    if k == "F":
        return "f%d" % n.args[0]
    if k == "V":
        return "x%d" % n.args[0]
    if k == "K":
        return const(n.args[0])
    if k == "G":
        return "g_%08X" % n.args[0]
    if k == "KF":
        return float_literal(n.args[0])
    if k == "KD":
        return double_literal(n.args[0])
    if k == "L":
        return load_expr(n, ctx)
    if k == "A":
        return "(%s + %#x)" % (as_bytes(n.args[0], ctx), n.args[1])
    if k == "Z":
        return c_expr(n.args[0], ctx)
    if k in ("C", "RV"):
        return "r%d" % n.args[0]
    if k == "X":
        both = is_pointer(n.args[0], ctx) and is_pointer(n.args[1], ctx)
        return "(%s + %s)" % (as_bytes(n.args[0], ctx),
                              (as_word if both else c_expr)(n.args[1], ctx))
    if k == "SA":
        return ctx.stack[("sa", n.args[0])]
    if k == "AP":
        return "&p%d" % n.args[0]
    if k == "SV":
        return struct_value_text(n, ctx)
    if k in ("FW", "PAIR"):
        raise Unknown("a struct word outside a struct value")
    if k == "ROT":
        raise Unknown("rlwinm rotate")
    if k == "SF" and n.args[0].kind == "P":
        i = n.args[0].args[0]
        return "p%d.%s" % (i // 2 * 2, "xyzw"[i % 2 * 2 + n.args[1] // 4])
    if k == "SF":
        got = ctx.copies.get(n.args[0])
        if got is None:
            raise Unknown("a float of a struct not copied")
        name, at = got
        return "%s.%s" % (name, "xyzw"[(at + n.args[1]) // 4])
    op = n.args[0]
    if op == "vector-test" or (op == "vector" and n.args[1] in VECTOR_COMPARE):
        relation, typ = VECTOR_COMPARE[n.args[1]]
        operands = ", ".join("(%s)%s" % (typ, c_expr(x, ctx)) for x in n.args[-2:])
        if op == "vector-test":
            return "__builtin_vec_vcmp%s_p(%d, %s)" % (relation, n.args[2], operands)
        return "(vector unsigned int)__builtin_vec_cmp%s(%s)" % (relation, operands)
    if op == "vector":
        mn = n.args[1]
        if mn == "zero":
            return "(vector unsigned int){0, 0, 0, 0}"
        if mn == "vspltw":
            return "__builtin_vec_splat(%s, %d)" % (c_expr(n.args[2], ctx), n.args[3])
        # Integer vectors carry the bits between operations. Equal-size
        # vector casts reinterpret lanes without converting their values.
        args = [c_expr(v, ctx) for v in n.args[2:]]
        if mn in VECTOR_FLOAT:
            values = ", ".join("(vector float)" + x for x in args)
            return "(vector unsigned int)__builtin_vec_%s(%s)" % (VECTOR_FLOAT[mn], values)
        return "__builtin_vec_%s(%s)" % (VECTOR_BITS[mn], ", ".join(args))
    if op in ("nonzero", "truth", "equal"):
        sides = both_of(n.args[1])
        return "(%s %s %s)" % (c_expr(sides[0], ctx), "==" if op == "equal" else "!=",
                               c_expr(sides[1], ctx) if len(sides) > 1 else "0")
    if op in ("~", "neg", "!"):
        return "(%s%s)" % ("-" if op == "neg" else op,
                           (c_expr if op == "!" else as_word)(n.args[1], ctx))
    if op == "zext":
        return "(%s)%s" % ("unsigned char" if n.args[2] == 56 else "unsigned short",
                           c_expr(n.args[1], ctx))
    if op in ("extsw", "extsh", "extsb"):
        return "(%s)%s" % ({"extsw": "int", "extsh": "short", "extsb": "signed char"}[op],
                           c_expr(n.args[1], ctx))
    if op == "frsp" and n.args[1].kind == "OP" and n.args[1].args[0] == "fcfid":
        word = n.args[1].args[1]        # C converts no pointer to a float
        return "(float)%s%s" % ("(int)" if is_pointer(word, ctx) else "", c_expr(word, ctx))
    if op in ("fneg", "fabs", "frsp"):
        return {"fneg": "-%s", "fabs": "__builtin_fabsf(%s)", "frsp": "(float)%s"}[op] % \
            c_expr(n.args[1], ctx)
    if op == "ll" and n.args[1].kind == "OP" and n.args[1].args[0] == "extsw":
        return c_expr(n.args[1], ctx)       # an int converted: no doubleword in the text
    if op in CONVERSIONS:
        return "(%s)%s" % (CONVERSIONS[op], c_expr(n.args[1], ctx))
    if op == "bits":
        raise Unknown("an integer read as a float")
    if op in ("sqrt", "sqrtf"):
        return "__builtin_%s(%s)" % (op, c_expr(n.args[1], ctx))
    if op == "sel":
        return sel_text(n, ctx)
    if op == ">>s":
        return "((int)%s >> %s)" % (c_expr(n.args[1], ctx), as_word(n.args[2], ctx))
    if op == "insert64":
        _, old, value, shift, begin = n.args
        if ctx.field_statements is None:
            return c_expr(insert_field64(old, value, shift, begin), ctx)
        initial, assigned = c_expr(old, ctx), c_expr(value, ctx)
        name = "bits%d" % ctx.field_count
        ctx.field_count += 1
        width = 64 - begin - shift
        lines = ["union {", "    unsigned long long word;", "    struct {"]
        if begin:
            lines.append("        unsigned long long : %d;" % begin)
        lines.append("        unsigned long long value : %d;" % width)
        if shift:
            lines.append("        unsigned long long : %d;" % shift)
        lines += ["    } field;", "} %s;" % name, "%s.word = %s;" % (name, initial),
                  "%s.field.value = %s;" % (name, assigned)]
        ctx.field_statements.extend(lines)
        ctx.local[n] = name + ".word"
        return ctx.local[n]
    if op == "minus-one64":
        return "((unsigned long long)%s - 1)" % c_expr(n.args[1], ctx)
    if op == "relative-word":
        _, pointer, load, delta = n.args
        return "(unsigned int)((unsigned long long)(unsigned int)%s + (%s + %s))" % (
            c_expr(pointer, ctx), c_expr(load, ctx), const(delta))
    if op in ("global-offset", "register-offset"):
        _, base, offset = n.args
        value = c_expr(base, ctx)
        if op == "global-offset" or arg_type(base, ctx.roles, ctx.ptrloads, ctx.ctype).endswith("*"):
            value = "(unsigned int)" + value
        if offset == 0:
            return "((unsigned long long)%s)" % value
        return "((unsigned long long)%s %s %s)" % (
            value, "+" if offset >= 0 else "-", const(abs(offset)))
    if op == "quotient":
        _, t, a, b = n.args
        return "((%s)%s / (%s)%s)" % (t, c_expr(a, ctx), t, c_expr(b, ctx))
    if op == "mulhwu":
        return "((unsigned int)(((unsigned long long)(unsigned int)%s * (unsigned int)%s) >> 32))" % (
            c_expr(n.args[1], ctx), c_expr(n.args[2], ctx))
    if op == "comparison":
        _, kind, rel, a, b = n.args
        left, right = c_expr(a, ctx), c_expr(b, ctx)
        if kind != "f":
            t = PREDICATE_TYPES[kind]
            left, right = "(%s)%s" % (t, left), "(%s)%s" % (t, right)
        return "(%s %s %s)" % (left, rel, right)
    if op == "|64":
        return "(%s | %s)" % (as_word(n.args[1], ctx), as_word(n.args[2], ctx))
    if op == "field64":
        _, src, shift, mask = n.args
        value = "(unsigned long long)%s" % c_expr(src, ctx)
        if shift:
            wrapped = (1 << shift) - 1
            if not (mask & wrapped):
                value = "(%s << %d)" % (value, shift)
                if mask == (WORD64 ^ wrapped):
                    mask = WORD64
            elif not (mask & ~wrapped):
                value = "(%s >> %d)" % (value, 64 - shift)
                if mask == wrapped:
                    mask = WORD64
            else:
                raise Unknown("a doubleword rotation with both halves live")
        return value if mask == WORD64 else "(%s & %#xULL)" % (value, mask)
    if op == "hi32":
        return "(unsigned int)(%s >> 32)" % as_word(n.args[1], ctx)
    if op == ">>s64" and n.args[2].kind == "K" and n.args[2].args[0] == 63 and not wide_value(n.args[1]):
        return "(%s >> 63)" % sign_source(n.args[1], ctx)
    if op in ("<<64", ">>64", ">>s64"):
        value = as_word(n.args[1], ctx)
        if narrow_value(n.args[1], ctx):
            value = ("(long long)" if op == ">>s64" else "(unsigned long long)") + value
        return "(%s %s %s)" % (value, op[:2], as_word(n.args[2], ctx))
    sym = op[1:] if op.startswith("f") and len(op) == 2 else op
    if sym in ("+", "-"):
        a, b = (is_pointer(x, ctx) for x in n.args[1:3])
        return "(%s %s %s)" % (as_bytes(n.args[1], ctx), sym,
                               (as_word if b and (sym == "+") == a else as_bytes)(n.args[2], ctx))
    if sym == "/" and unsigned_value(n.args[1], ctx):
        # the code divides with the sign, whatever the type of the words
        return "((int)%s / %s)" % (as_word(n.args[1], ctx), as_word(n.args[2], ctx))
    if sym in INTEGER_OPS and op == sym:
        return "(%s %s %s)" % (as_word(n.args[1], ctx), sym, as_word(n.args[2], ctx))
    return "(%s %s %s)" % (c_expr(n.args[1], ctx), sym, c_expr(n.args[2], ctx))


def narrow_value(n, ctx) -> bool:
    """Whether the C text of a value has 32 bits at most, which a shift of
    the whole register converts first."""
    if n.kind == "K":
        return True
    if n.kind == "L":
        return SIZES.get(n.args[0], 8) < 8
    if n.kind == "V":
        return ctx.roles.get(("v", n.args[0]), "int") in ("int", "unsigned int")
    return n.kind == "OP" and n.args[0] in INTEGER_OPS and not wide_value(n)


def wide_value(n) -> bool:
    """Whether the code computes a value in the whole register: a shift or
    a mask of 64 bits, a doubleword loaded, or what is made of one."""
    if n.kind == "L":
        return n.args[0] == "unsigned long long"
    if n.kind != "OP":
        return False
    return n.args[0] in ("<<64", ">>64", ">>s64", "field64", "|64", "insert64") or \
        n.args[0] in ("&", "|", "^", "+", "-", "~", "neg") and \
        any(isinstance(a, Node) and wide_value(a) for a in n.args[1:])


def sign_source(n, ctx) -> str:
    """The doubleword whose sign the code spreads over a mask: the sums and
    differences of the words are made in the whole register, where the sign
    is the answer of a comparison of two words without a branch."""
    if n.kind == "K":
        return const(n.args[0])
    if n.kind == "OP" and n.args[0] in ("+", "-", "|") and not is_pointer(n, ctx):
        parts = [sign_source(a, ctx) for a in n.args[1:3]]
        if n.args[1].kind == "K" and n.args[2].kind == "K":
            parts[0] = "(long long)" + parts[0]
        return "(%s %s %s)" % (parts[0], n.args[0], parts[1])
    if n.kind == "OP" and n.args[0] in ("+", "-"):
        return "(%s %s %s)" % (sign_source(n.args[1], ctx), n.args[0], sign_source(n.args[2], ctx))
    if n.kind == "OP" and n.args[0] == "neg":
        return "(-%s)" % sign_source(n.args[1], ctx)
    if n.kind == "OP" and n.args[0] in ("extsw", "extsh", "extsb") or \
            n.kind == "L" and n.args[0] == "int":
        return "(long long)%s" % as_word(n, ctx)
    if n.kind == "OP" and (n.args[0] in ("zext", "ll", "fctidz") or wide_value(n)):
        return "(long long)%s" % c_expr(n, ctx)
    return "(long long)(%sint)%s" % ("unsigned " if n.kind in ("Z", "L") else "", c_expr(n, ctx))


def unsigned_value(n, ctx) -> bool:
    """Whether the C text of an integer is an `unsigned int`: a word the
    code loads without its sign, or a sum or a product of one."""
    if n.kind == "L":
        return load_type(n) == "unsigned int"
    if n.kind == "P":
        return ctx.roles.get(n.args[0]) == "unsigned int"
    return n.kind == "OP" and n.args[0] in ("+", "-", "*", "<<") and any(
        isinstance(a, Node) and unsigned_value(a, ctx) for a in n.args[1:3])


def sel_text(n, ctx) -> str:
    """A `fsel` as the conditional expression that -ffast-math compiles to
    one: the comparison of two values, or of one with zero."""
    a, c, b, double = n.args[1:]

    if a.kind == "OP" and a.args[0] == "f-":
        test = "%s - %s >= %s" % (c_expr(a.args[1], ctx), c_expr(a.args[2], ctx),
                                  "0.0" if double else "0.0f")
    else:
        test = "%s >= %s" % (c_expr(a, ctx), "0.0" if double else "0.0f")
    return "(%s ? %s : %s)" % (test, c_expr(c, ctx), c_expr(b, ctx))


def c_expr_c(n, ctx):
    if n.kind == "C":
        return "r%d" % n.args[0]
    return c_expr(n, ctx)


def base_expr(b, ctx):
    if b in ctx.local:
        return ctx.local[b]
    if b.kind == "Z":
        return base_expr(b.args[0], ctx)
    if b.kind == "L":
        tag = struct_of(b, ctx)
        if tag is None:
            return "(%s)" % load_expr(b, ctx, as_ptr=True)
        text = load_expr(b, ctx, as_ptr=True, ptype="struct %s *" % tag)
        # a field declared as the pointer another load of it gives
        given = (ctx.pointees or {}).get((ctx.key(unwidened(b.args[1])), b.args[2])) \
            if ctx.pointees and b.args[1].kind != "SB" else None
        if given is not None and given != tag or b.args[1].kind == "LK":
            text = "(struct %s *)%s" % (tag, text)
        return "(%s)" % text
    if b.kind in ("A", "LK", "X", "OP"):
        # no variable holds it: the code computes the address where it reads
        tag = struct_of(b, ctx)
        if tag is not None:
            return "((struct %s *)%s)" % (tag, c_expr(b, ctx))
    return c_expr(b, ctx)


WORD_VIEW = ["union packed_word {", "    unsigned long long whole;",
             "    unsigned int words[2];", "};"]


def overlaid_words(events):
    """Find an eight-byte store also accessed as one of its two words."""
    stores = [(e[1], e[2], e[3]) for e in events if e[0] == "store"]
    accesses = stores + [e[1].args for e in events if e[0] == "load"]
    parts = [(b, d) for t, b, d in accesses if t == "unsigned int"]
    return [(b, d) for t, b, d in stores if t == "unsigned long long" and b.kind != "SB"
            and any(off - d in (0, 4) and same_value(b, base) for base, off in parts)]


def word_access(t, b, d, ctx):
    if t not in ("unsigned int", "unsigned long long"):
        return None
    for base, start in ctx.overlaid_words:
        if d - start not in ((0, 4) if t == "unsigned int" else (0,)) or not same_value(b, base):
            continue
        address = base_expr(base, ctx) if start == 0 else address_text(base, start, ctx)
        member = "whole" if t == "unsigned long long" else "words[%d]" % ((d - start) // 4)
        ctx.used_word_view = True
        return "((union packed_word *)%s)->%s" % (address, member)
    return None


def field_location(base, offset):
    """Rejoin the high displacement in addis with the memory operand's low
    displacement. A truncation between those operations must stay visible."""
    if base.kind == "A" and base.args[1] and base.args[1] % 0x10000 == 0:
        parent, high = base.args
        if parent.kind in ("P", "L", "C", "G"):
            return parent, high + offset
    return base, offset


def field_name(base, d: int, t: str, ctx) -> str:
    """The field of a structure the code reaches at `d` as the type `t`:
    named after its offset, or as `ppu_branch.united_fields` says."""
    if ctx.fields is None:
        return "f_%x" % d
    k = ctx.key(unwidened(base))
    name = ctx.fields.get((k, d, t))
    if name is None and (k, d) in ctx.records and not t.startswith("struct "):
        raise Unknown("a doubleword of a record apart from it")
    return name or "f_%x" % d


def load_expr(n, ctx, as_ptr=False, ptype=None):
    """A load as C; `ptype` is the pointer type a loaded pointer is read
    as, `char *` when none is given."""
    t, b, d = n.args
    text = access_expr(n, ctx, as_ptr, ptype)
    return text if t != SHORTS_ALIGNED else ("(%s).h" if text[0] == "*" else "%s.h") % text


def access_expr(n, ctx, as_ptr, ptype):
    t, b, d = n.args
    if b.kind == "LK":
        return "{fn}_find(%s)" % c_expr(b.args[0], ctx)
    if ctx.overlaid_words and not as_ptr and n not in ctx.ptrloads:
        access = word_access(t, b, d, ctx)
        if access is not None:
            return access
    if b.kind == "SB":
        return ctx.stack.get(("whole", d), ctx.stack.get(d)) if t.startswith("struct ") \
            else ctx.stack[d]
    pointer = as_ptr or n in ctx.ptrloads
    indexed = index_access(t, b, d, ctx, (ptype or "char *") if pointer else None)
    if indexed is not None:
        return indexed
    owner, field = field_location(b, d) if ctx.large_fields else (b, d)
    if struct_of(owner, ctx):
        return "%s->%s" % (base_expr(owner, ctx),
                           field_name(owner, field, "ptr" if pointer else t, ctx))
    if pointer:
        t = ptype or "char *"
    return "*(%sconst *)%s" % (ptr_name(t), address_text(b, d, ctx))


def call_text(c, rt, roles, ptrloads, ctype, ctx) -> str:
    """A call as a C expression: to a callee's placeholder, or through a
    pointer, cast to the type of the function the code calls."""
    args = ", ".join(c_expr(a, ctx) for a, _f in c["args"])
    if c.get("fnptr") is None:
        return "{callee:%X}(%s)" % (c["target"], args)
    types = arg_types(c, roles, ptrloads, ctype)
    return "((%s(*)(%s))%s)(%s)" % (ptr_name(rt), ", ".join(types) or "void",
                                    c_expr(c["fnptr"], ctx), args)


def store_text(t, b, d, val, ctx) -> str:
    """A store as a C statement."""
    if ctx.overlaid_words:
        access = word_access(t, b, d, ctx)
        if access is not None:
            return "%s = %s;" % (access, c_expr(val, ctx))
    if t == SHORTS_ALIGNED:
        return "%s = %s;" % (load_expr(Node("L", t, b, d), ctx).replace(" const *)", " *)", 1),
                             c_expr(val, ctx))
    if val.kind == "SV" and d and b.kind != "SB" and not struct_of(b, ctx):
        name = next(v[1] for v in ctx.views if same_value(v[0], b))
        return "((struct %s *)%s)->f_%x = %s;" % (name, base_expr(b, ctx), d, c_expr(val, ctx))
    if b.kind == "SB":
        place = ctx.stack[("whole", d)] if ("whole", d) in ctx.stack and t.startswith("struct ") \
            else ctx.stack[d]
        return "%s = %s;" % (place, c_expr(val, ctx))
    indexed = index_access(t, b, d, ctx)
    if indexed is not None:
        return "%s = %s;" % (indexed, c_expr(val, ctx))
    owner, field = field_location(b, d) if ctx.large_fields else (b, d)
    if struct_of(owner, ctx):
        zero = t == "unsigned int" and val.kind == "K" and val.args[0] == 0
        return "%s->%s = %s;" % (base_expr(owner, ctx),
                                 field_name(owner, field, "zero" if zero else t, ctx),
                                 c_expr(val, ctx))
    return "*(%s*)%s = %s;" % (ptr_name(t), address_text(b, d, ctx), c_expr(val, ctx))


def index_parts(b):
    """For an address that adds a sign-extended 32-bit index to a base -
    `base + (long)(i * S + C)`, the `extsw` of the index - (base, i, S, C);
    None for any other."""
    if b.kind == "X":
        pair = b.args
    elif b.kind == "OP" and b.args[0] == "+":
        pair = b.args[1:]
    else:
        return None
    for base, index in (pair, pair[::-1]):
        if isinstance(index, Node) and index.kind == "OP" and index.args[0] == "extsw" \
                and isinstance(base, Node) and not (base.kind == "OP" and base.args[0] == "extsw"):
            break
    else:
        return None
    i, c = index.args[1], 0
    if i.kind == "OP" and i.args[0] == "+" and i.args[2].kind == "K":
        i, c = i.args[1], i.args[2].args[0]
    elif i.kind == "A":
        i, c = i.args[0], i.args[1]
    scale = 1
    if i.kind == "OP" and i.args[0] == "<<" and i.args[2].kind == "K":
        i, scale = i.args[1], 1 << i.args[2].args[0]
    elif i.kind == "OP" and i.args[0] == "*" and i.args[2].kind == "K" and i.args[2].args[0] > 0:
        i, scale = i.args[1], i.args[2].args[0]
    return base, i, scale, c


def index_layout(width: int, scale: int, c: int, d: int):
    """How an array member reproduces an access of `width` bytes at
    `base + (long)(i * scale + c) + d`: GCC keeps the part of a field's
    offset that is a multiple of 16 with the index, inside the extension,
    and the rest - below 16 - as the displacement.  (e, levels, q, k): the
    field `e` of an element of `scale` bytes (0: the element is the
    value), the remainders below 16 of the members that lead to the
    array (one or two), the multiple of 16 of the array's offset, and the
    constant of the index; None when no layout gives the access."""
    if scale % width or c % min(width, 16) or d < 0:
        return None
    best = None
    for e in range(0, scale - width + 1, width) if scale > width else (0,):
        r = d - e % 16
        if r < 0 or r % width:
            continue
        if r < 16:
            levels = (r,)
        elif r <= 30:
            first = min(15 - 15 % width, r - width)
            levels = (first, r - first)
            if any(x < 0 or x >= 16 or x % width for x in levels):
                continue
        else:
            continue
        rest = c - 16 * (e // 16)
        for q in range(0, max(0, rest) // 16 + 1):
            if (rest - 16 * q) % scale == 0:
                found = (len(levels), q, e, levels, (rest - 16 * q) // scale)
                if best is None or found < best:
                    best = found
                break
    if best is None:
        return None
    _n, q, e, levels, k = best
    return e, levels, q, k


def array_struct(text: str, ctx) -> str:
    """The name of the struct with the members `text`."""
    for name, known in ctx.arrays:
        if known == text:
            return name
    name = "{fn}_a%d" % len(ctx.arrays)
    ctx.arrays.append((name, text))
    return name


def looped_parts(n, indexes: set):
    """For an address a loop's index moves, a sum of a base, of indexes
    times a number and of a constant: (the base, [(index, its number)],
    the largest first, the constant); None for any other."""
    base, times, total = [], {}, 0
    todo = [(n, 1)]
    while todo:
        n, by = todo.pop()
        kind, op = n.kind, n.args[0] if n.args else None
        if kind == "Z":
            todo.append((n.args[0], by))
        elif kind == "K":
            total += by * n.args[0]
        elif kind == "A":
            todo.append((n.args[0], by))
            total += by * n.args[1]
        elif kind == "X":
            todo += [(a, by) for a in n.args]
        elif kind == "OP" and op == "extsw":
            todo.append((n.args[1], by))
        elif kind == "OP" and op == "+":
            todo += [(a, by) for a in n.args[1:]]
        elif kind == "OP" and op in ("<<", "*") and n.args[2].kind == "K" \
                and any(x.kind == "V" and x.args[0] in indexes for x in nodes_in(n.args[1])):
            k = n.args[2].args[0]
            todo.append((n.args[1], by * (1 << k if op == "<<" else k)))
        elif kind == "V" and n.args[0] in indexes:
            times[n.args[0]] = times.get(n.args[0], 0) + by
        elif by == 1:
            base.append(n)
        else:
            return None
    if len(base) != 1 or not times or min(times.values()) <= 0:
        return None
    return base[0], sorted(times.items(), key=lambda x: (-x[1], x[0])), total


def looped_access(t, b, d, ctx, element_type=None) -> str | None:
    """An access at the index of a loop, or of two, as the element of an
    array member of the structure at the base: `((struct a *)base)->a[i]`,
    `->a[i][j]`, with a field where the index counts more bytes than the
    value has.  The compiler keeps the whole address in a pointer that
    goes round the loop, however the source splits its constant, so the
    constant is the array's place in the structure."""
    parts = looped_parts(b, ctx.indexes)
    width = SIZES[t]
    if parts is None or len(parts[1]) > 2:
        return None
    base, times, at = parts
    at += d
    step = times[-1][1]
    if step < width or step % width or len(times) == 2 and times[0][1] < step:
        return None
    e = at % step if step > width else 0
    if e % width or e + width > step:
        return None
    at, k = at - e, 0
    if at < 0:
        k = at // step
        at -= k * step
    if at % min(width, 16):
        return None
    element, field = element_type or t, ""
    if step > width:
        lines = (["char pad_0[0x%x];" % e] if e else []) + ["%sf_%x;" % (ptr_name(element), e)]
        if step - e - width:
            lines.append("char pad_%x[0x%x];" % (e + width, step - e - width))
        element = "struct " + array_struct("".join("    %s\n" % x for x in lines), ctx)
        field = ".f_%x" % e
    index = "[x%d%s]" % (times[-1][0], " %s %d" % ("+" if k > 0 else "-", abs(k)) if k else "")
    if len(times) == 1:
        member = "%sa[1];" % ptr_name(element)
    elif not times[0][1] % step:
        member = "%sa[1][%#x];" % (ptr_name(element), times[0][1] // step)
        index = "[x%d]%s" % (times[0][0], index)
    else:
        n, rest = divmod(times[0][1], step)
        member = "struct %s r[1];" % array_struct(
            "    %sa[%#x];\n    char pad_%x[0x%x];\n" % (ptr_name(element), n, n * step, rest), ctx)
        index = "r[x%d].a%s" % (times[0][0], index)
    if not index.startswith("r"):
        index = "a" + index
    outer = array_struct(("    char pad_0[0x%x];\n" % at if at else "") + "    %s\n" % member, ctx)
    if base.kind == "G":
        return "(*(struct %s *)g_%08X).%s%s" % (outer, base.args[0], index, field)
    return "((struct %s *)%s)->%s%s" % (outer, base_expr(base, ctx), index, field)


def index_access(t, b, d, ctx, element_type=None) -> str | None:
    """An access at a sign-extended index as the element of an array
    member: `((struct a *)base)->a[i + k]`.  The array is a member, not a
    pointer the code indexes, because GCC adds the index to the base in
    64 bits for the element of an array, and computes the sum on 32 bits
    and extends it (`clrldi`) for a pointer plus an integer
    (docs/COMPILER.md, an element of an array member); None for any other
    access."""
    if b in ctx.local or ctx.arrays is None:
        return None
    width = SIZES.get(t)
    if ctx.indexes and width:
        text = looped_access(t, b, d, ctx, element_type)
        if text:
            return text
    parts = index_parts(b)
    if parts is None or not width:
        return None
    base, i, scale, c = parts
    layout = index_layout(width, scale, c, d)
    if layout is None:
        return None
    e, levels, q, k = layout

    def named(text):
        return array_struct(text, ctx)
    element, field = element_type or t, ""
    if scale > width:
        lines = (["char pad_0[0x%x];" % e] if e else []) + ["%sf_%x;" % (ptr_name(element), e)]
        if scale - e - width:
            lines.append("char pad_%x[0x%x];" % (e + width, scale - e - width))
        element = "struct " + named("".join("    %s\n" % x for x in lines))
        field = ".f_%x" % e
    inner = "    %sa[1];\n" % ptr_name(element)
    if len(levels) == 2:
        if levels[1]:
            inner = "    char pad_0[0x%x];\n" % levels[1] + inner
        inner = "    char pad_0[0x%x];\n    struct %s s;\n" % (16 * q + levels[0], named(inner)) \
            if 16 * q + levels[0] else "    struct %s s;\n" % named(inner)
        member = "s.a"
    else:
        at = 16 * q + levels[0]
        if at:
            inner = "    char pad_0[0x%x];\n" % at + inner
        member = "a"
    outer = named(inner)
    index = as_word(i, ctx)
    if scale == 1 and not c:
        # an index the code only extends: an `int` argument or result is
        # extended already, so the value is an unsigned one converted
        index = "(int)%s" % index
    elif k:
        index = "%s %s %d" % (index, "+" if k > 0 else "-", abs(k))
    if base.kind == "G":
        # a global: the array is a member of the global itself, which
        # finish_arrays declares as the struct
        return "(*(struct %s *)g_%08X).%s[%s]%s" % (outer, base.args[0], member, index, field)
    return "((struct %s *)%s)->%s[%s]%s" % (outer, base_expr(base, ctx), member, index, field)


GLOBAL_ARRAY = re.compile(r"\(\*\(struct (\{fn\}_a\d+) \*\)(g_[0-9A-F]{8})\)\.")


def finish_arrays(text: str) -> str:
    """The function's text with each global an access at an index casts
    to a struct declared as that struct, when the code names it no other
    way: GCC adds the index to the address of an object before its base,
    as the disc does, and the base first for a pointer it is cast to."""
    for sym in sorted({m.group(2) for m in GLOBAL_ARRAY.finditer(text)}):
        names = {m.group(1) for m in GLOBAL_ARRAY.finditer(text) if m.group(2) == sym}
        decl = "extern char %s[];" % sym
        rest = GLOBAL_ARRAY.sub("", text).replace(decl, "")
        if len(names) == 1 and text.count(decl) == 1 and not re.search(r"\b%s\b" % sym, rest):
            text = text.replace(decl, "extern struct %s %s;" % (names.pop(), sym))
            text = GLOBAL_ARRAY.sub(lambda m: m.group(2) + "." if m.group(2) == sym else m.group(0),
                                    text)
    return text


def arrays_head(ctx) -> str:
    """The structs of the array members the accesses at an index name."""
    if not ctx.arrays:
        return ""
    return "".join("struct %s {\n%s};\n" % (name, text) for name, text in ctx.arrays) + "\n"


def address_text(b, d, ctx) -> str:
    """A base and an offset as an address; an indexed address (`X`) at
    offset 0 is the sum of its two registers."""
    if b.kind == "X" and not d:
        return base_expr(b, ctx)
    return "(%s + %#x)" % (base_expr(b, ctx), d)


def globals_of(events, calls, rets) -> set[int]:
    """The addresses of the globals the code names, `rets` the values it
    returns or tests."""
    found, seen = set(), set()

    def walk(n):
        # a value many others share is walked once
        if not isinstance(n, Node) or id(n) in seen:
            return
        seen.add(id(n))
        if n.kind == "G":
            found.add(n.args[0])
        for a in n.args:
            walk(a)
    for e in events:
        for a in e[1:]:
            walk(a)
    for c in calls:
        for a, _f in c.get("args", ()):
            walk(a)
        walk(c.get("fnptr"))
    for ret in rets:
        walk(ret)
    return found


def return_text(r, ret_kind, ctx, roles, ptrloads, ctype, written):
    """(type, expression) of a returned value, or None when it makes no
    sense."""
    if r.kind == "C":
        rtype = ctype[r.args[0]]
        expr = "r%d" % r.args[0]
    elif ret_kind == "f1":
        rtype = r.args[0] if r.kind == "L" else "float"
        expr = c_expr(r, ctx)
    elif r.kind == "OP" and r.args[0] == "extsw":
        rtype, expr = "int", c_expr_c(r.args[1], ctx)
        inner = r.args[1]
        if inner.kind == "OP" and inner.args[0] == "nonzero" and len(both_of(inner.args[1])) == 1:
            # returned, `x != 0` is written with a branch; the conversion
            # to a truth value is not
            expr = "(_Bool)%s" % c_expr(inner.args[1], ctx)
    elif r.kind == "OP" and r.args[0] == "zext":
        rtype = "unsigned char" if r.args[2] == 56 else "unsigned short"
        expr = c_expr_c(r.args[1], ctx)
    elif r.kind == "Z":
        inner = r.args[0]
        pointer = inner.kind == "A" and not number(inner, roles) or inner.kind == "C" or (
            inner.kind == "L" and inner in ptrloads) or (
            inner.kind == "V" and roles.get(("v", inner.args[0])) in ("char *", "ptr", "load")) \
            or (inner.kind == "P" and roles.get(inner.args[0]) in ("char *", "ptr"))
        rtype = "char *" if pointer else "unsigned int"
        expr = c_expr_c(inner, ctx)
        if inner.kind == "OP" and inner.args[0] == "fctidz":
            expr = "(unsigned int)%s" % c_expr(inner.args[1], ctx)
    elif r.kind == "L":
        rtype = "char *" if r in ptrloads else r.args[0]
        if rtype in ("float", "double"):
            return None
        expr = c_expr(r, ctx)
    elif r.kind == "K":
        rtype, expr = "int", c_expr(r, ctx)
    elif r.kind == "A" and (ctx.wide_globals or ctx.wide_registers):
        value = wide_offset(r, ctx.wide_globals, ctx.wide_registers)
        rtype = "char *" if value is r else "unsigned long long"
        expr = c_expr(value, ctx)
    elif r.kind in ("G", "A"):
        rtype, expr = "char *", c_expr(r, ctx)
    elif r.kind == "V":
        rtype = roles.get(("v", r.args[0]), "int")
        rtype = "char *" if rtype in ("ptr", "load") else rtype
        expr = c_expr(r, ctx)
    elif r.kind == "P":
        if ("r", 3) not in written:
            return None
        rtype = roles.get(r.args[0], "unsigned int")
        rtype = "char *" if rtype == "ptr" else rtype
        expr = c_expr(r, ctx)
    elif r.kind == "OP" and r.args[0] == "truth":
        rtype, expr = "_Bool", c_expr(r, ctx)
    elif r.kind == "OP":
        rtype, expr = "unsigned long long", c_expr_c(r, ctx)
    else:
        return None
    if rtype == "void":
        return None
    return rtype, expr


def params_of(roles, layout) -> list[str]:
    """The parameters, from their roles; the floating point ones packed
    after the integers or in the first free slots (`layout`)."""
    ints = {k: ("char *" if t in ("ptr", "load") else t) for k, t in roles.items()
            if isinstance(k, int)}
    flts = {k[1]: t for k, t in roles.items() if isinstance(k, tuple) and k[0] == "f"}
    tails = {k[1] for k in roles if isinstance(k, tuple) and k[0] == "tail"}
    slots = {i: ("p", i, t) for i, t in ints.items() if i not in tails}
    slots.update((i, None) for i in tails)
    nxt = max(ints, default=-1) + 1 if layout == "after" else 0
    for i in range(max(flts, default=-1) + 1):
        while nxt in slots:
            nxt += 1
        t = flts.get(i, "float")
        slots[nxt] = ("f", i, t if t in ("float", "double") else "float")
        nxt += 1
    params = []
    for k in range(max(slots, default=-1) + 1):
        if k in tails:
            continue                    # the second register of a structure
        kind, i, t = slots.get(k, ("p", k, "int"))
        params.append("%s%s%d" % (ptr_name(t), kind, i))
    return params


def agreeing(old, new):
    """The prototype two calls of one callee agree on - (result type,
    argument types, which arguments are the constant 0) -, or None: a
    call that drops the result agrees with one that uses it, the constant
    0 with a pointer, and two pointers whose types differ on `char *`."""
    if old is None or old == new:
        return new
    (ra, ta, za), (rb, tb, zb) = old, new
    if len(ta) != len(tb) or ra != rb and "void" not in (ra, rb):
        return None
    types, zeros = [], []
    for x, y, zx, zy in zip(ta, tb, za, zb):
        if x == y:
            types.append(x)
            zeros.append(zx and zy)
        elif zy and x.endswith("*"):
            types.append(x)
            zeros.append(zx)
        elif zx and y.endswith("*"):
            types.append(y)
            zeros.append(zy)
        elif x.endswith("*") and y.endswith("*"):
            types.append("char *")      # the addresses of two locals
            zeros.append(False)
        else:
            return None
    return (rb if ra == "void" else ra), tuple(types), tuple(zeros)


def bool_results(code: str) -> str | None:
    """The code with each pure routine of its file that returns an `int`
    declared to return a `_Bool`, whose conversion the caller then writes;
    None when it calls none."""
    changed = re.sub(r"^extern int (\{callee:[0-9A-F]+\}\([^\n]*" + re.escape(HIDDEN)
                     + r" __attribute__\(\((?:pure|const)\)\);)$", r"extern _Bool \1", code,
                     flags=re.M)
    return changed if changed != code else None


PURE_POINTER = re.compile(r"^extern (char \*|struct [^\n(]*\*)(\{callee:[0-9A-F]+\})\(([^\n]*)\)"
                          + re.escape(HIDDEN) + r" __attribute__\(\((?:pure|const)\)\);$", re.M)
VALID = "%s_valid"


GOT = "%s_get"


def with_helper(code: str, prototype: str, text: str) -> str | None:
    """The code with the inline function `text` after the declarations
    that follow the line `prototype`; None when others stand between."""
    head, line, rest = code.partition(prototype)
    decls, blank, body = rest.partition("\n\n")
    if not blank or not all(x.startswith("extern ") for x in decls.split("\n") if x):
        return None
    return head + line + decls + "\n\n" + text + "\n" + body


def pointee(code: str, address: str) -> str | None:
    """The type of `address`, `&name`, from the declaration of `name`, a
    parameter or a local; None for another expression."""
    name = re.fullmatch(r"&(\w+)", address)
    found = name and re.search(r"(?:[(,] ?|^    )((?:unsigned |signed |struct )?[\w{}]+(?: long)?)"
                               r" (\**)%s[,;)]" % name[1], code, re.M)
    return "%s %s*" % (found[1], found[2]) if found else None


def accessed(code: str, calls: list) -> str | None:
    """The code with the calls to a pure routine of its file whose first
    argument, the address of a local, the code cuts to 32 bits made by an
    inline function, `static inline T *get(h) { return find(h); }`: the
    address of a local handed on at the call itself stays as the frame
    gives it, one that went through an inline function's parameter is
    cut.  The routine takes a pointer to the local's own type, since a
    conversion at the call would cut the address too.  None when no call
    has one, or the code writes other calls."""
    changed = False
    for found in list(PURE_POINTER.finditer(code)):
        result, callee, types = found[1], found[2], found[3]
        if "," in types or types == "void":
            continue
        mine = [c for c in calls if c.get("fnptr") is None and "{callee:%X}" % c["target"] == callee]
        firsts = [c["snap"].get(0) for c in mine]
        cut = [n is not None and n.kind == "Z" and isinstance(n.args[0], Node)
               and n.args[0].kind in ("AP", "SA") for n in firsts]
        start = found.end()
        parts = code[start:].split(callee + "(")
        if not any(cut) or len(parts) != len(cut) + 1:
            continue
        text = parts[0] + "".join((GOT % callee if z else callee) + "(" + p
                                  for z, p in zip(cut, parts[1:]))
        kinds = {pointee(code, p.split(")")[0]) for p in parts[1:]}
        kind = kinds.pop() if len(kinds) == 1 else None
        line = found[0]
        if kind and kind != types:
            line = line.replace("(%s)" % types, "(%s)" % kind, 1)
            types = kind
        head = code[:found.start()] + line
        code = with_helper(head + text, line, "static inline %s%s(%sh)\n{\n"
                           "    return %s(h);\n}\n" % (result, GOT % callee, ptr_name(types), callee))
        if code is None:
            return None
        changed = True
    return code if changed else None


def validated(code: str) -> str | None:
    """The code with each test of the pointer a pure routine of its file
    returns made by an inline function, `static inline _Bool valid(h)
    { return get(h) != 0; }`, as a class's `IsValid` is: the compiler
    makes one call of the two, and lays out the branch as on a truth
    value, not as on a pointer, which it takes for non-null.  None when
    the code tests no such pointer."""
    changed = False
    for found in list(PURE_POINTER.finditer(code)):
        callee, types = found[2], found[3]
        if "," in types or types == "void":
            continue
        helper, used = VALID % callee, False
        for got in list(re.finditer(r"^ *(?:char \*|struct \{fn\}_s\d+ \*)(r\d+) = "
                                    + re.escape(callee) + r"(?:_get)?\((.*)\);\n", code, re.M)):
            var, args = got[1], got[2]
            tested = re.sub(r"\b%s (!=|==) 0\b" % var, lambda m: "%s%s(%s)" % (
                "" if m[1] == "!=" else "!", helper, args), code)
            if tested == code:
                continue
            code, used = tested, True
            if len(re.findall(r"\b%s\b" % var, code)) == 1:
                code = code.replace(got[0], "", 1)      # read nowhere else
        if used:
            changed = True
            text = "static inline _Bool %s(%sh)\n{\n    return %s(h) != 0;\n}\n" % (
                helper, ptr_name(types), callee)
            code = with_helper(code, found[0], text)
            if code is None:
                return None
    return code if changed else None


def head_of(events, calls, rets, roles, ptrloads, ctype) -> str | None:
    """The declarations of the globals and the callees; None when two
    calls of one callee do not agree on its prototype (`agreeing`)."""
    protos, local, pure = {}, set(), {}
    for i, c in enumerate(calls):
        if c.get("fnptr") is not None:
            continue                    # its type is written at the call
        if c.get("pure"):
            pure[c["target"]] = c["pure"]
        types = tuple(arg_types(c, roles, ptrloads, ctype))
        zeros = tuple(a.kind == "K" and a.args[0] == 0 for a, _f in c["args"])
        if c.get("named"):
            if len(types) < c["named"]:
                return None
            types = types[:c["named"]] + ("...",)
            zeros = zeros[:c["named"]] + (False,)
        p = agreeing(protos.get(c["target"]), (ctype[i], types, zeros))
        if p is None:
            return None
        protos[c["target"]] = p
        if c["local"]:
            local.add(c["target"])
    head = ""
    for g in sorted(globals_of(events, calls, rets)):
        head += "extern char g_%08X[];\n" % g
    for t, (rt, types, _zeros) in sorted(protos.items()):
        head += "extern %s{callee:%X}(%s);\n" % (ptr_name(rt), t,
                                                 ", ".join(types) if types else "void")
        if t in local:
            head = head[:-2] + HIDDEN + (FOUND % pure[t] if t in pure else "") + ";\n"
    if head:
        head += "\n"
    return head


def struct_views(events) -> list:
    """The bases the code stores a struct of four words at an offset
    from: [(base, the name of the struct it is seen as, {offset: type})].
    A store through a pointer plus an offset makes the compiler compute
    the address; a store to a field of a struct, the code's own."""
    views = []
    for e in events:
        if e[0] == "store" and isinstance(e[4], Node) and e[4].kind == "SV" and e[3] \
                and e[2].kind != "SB":
            view = next((v for v in views if same_value(v[0], e[2])), None)
            if view is None:
                view = (e[2], "{fn}_v%d" % len(views), {})
                views.append(view)
            view[2][e[3]] = e[1]
    return views


def views_text(views: list) -> str:
    text = ""
    for _b, name, fields in views:
        text += "struct %s {\n" % name
        at = 0
        for d in sorted(fields):
            if d > at:
                text += "    char pad_%x[%#x];\n" % (at, d - at)
            text += "    %s f_%x;\n" % (fields[d], d)
            at = d + 16
        text += "};\n\n"
    return text


def struct_values_head(events, copies: bool = False, calls=(), roles=(), after: str = "") -> str:
    """The structs of four words the code builds or copies, or that its
    callees return, and the functions that make them, first in the file;
    `after`, the declarations that follow, may have one as a field."""
    made = {struct_kinds(e[4]) for e in events
            if e[0] == "store" and isinstance(e[4], Node) and e[4].kind == "SV"}
    whole = {ks for ks, t in (("iiii", RECORD), ("ffff", VEC4))
             if any(e[0] == "store" and e[1] == t for e in events)}
    returned = {c["sret"][1] for c in calls if c.get("sret") is not None}
    args = [a for c in calls for a, _f in c.get("args", ())]
    made |= {struct_kinds(a) for a in args if a.kind == "SV"}
    whole |= {"ffff" for a in args if a.kind == "PS" or a.kind == "L" and a.args[0] == VEC4}
    whole |= {"ffff" for t in dict(roles).values() if t == VEC4}
    whole |= {"ffff"} if VEC4 + " " in after else set()
    kinds = sorted(made | whole | returned | ({"ffff"} if copies else set()))
    return "".join(struct_decls(ks, ks in made) for ks in kinds) + \
        views_text(struct_views(events))


# the size of each type a load or a store gives; a pointer is 32 bits
SIZES = {SHORTS: 4, SHORTS_ALIGNED: 4, "unsigned char": 1, "signed char": 1, "unsigned short": 2, "short": 2, "unsigned int": 4, "int": 4,
         "char *": 4, "float": 4, "unsigned long long": 8, "double": 8}


def extended(n):
    """The value the extension `n` widens to a doubleword (`clrldi
    ...,32`, `extsw`), or None."""
    if isinstance(n, Node) and n.kind == "Z":
        return n.args[0]
    if isinstance(n, Node) and n.kind == "OP" and n.args[0] in ("extsw",):
        return n.args[1]
    return None


def nodes_in(n, seen=None):
    """The values `n` is made of, `n` first, each once: a value many
    others share is not walked again."""
    if seen is None:
        seen = set()
    if isinstance(n, Node) and id(n) not in seen:
        seen.add(id(n))
        yield n
        for a in n.args:
            yield from nodes_in(a, seen)


def held_loads(events, calls, key, seen: set, crossed: set, held: set) -> None:
    """Add to `held` the loads whose value the events use after a call that
    follows the load, by their `key`: the compiler moves no load across a
    call, so the source keeps such a value in a variable.  `seen` are the
    loads made so far and `crossed` those a call has followed, both kept
    up to date."""
    def use(n):
        if not isinstance(n, Node):
            return
        if n.kind == "L":
            # its address was used where it was loaded
            if key(n) in crossed:
                held.add(key(n))
            return
        for a in n.args:
            use(a)

    for e in events:
        if e[0] == "load":
            use(e[1].args[1])
            seen.add(key(e[1]))
            crossed.discard(key(e[1]))
        elif e[0] == "call":
            c = calls[e[1]]
            for a, _f in c.get("args", ()):
                use(a)
            use(c.get("fnptr"))
            crossed |= seen
        else:
            for a in e[1:]:
                use(a)


class StackLayout(NamedTuple):
    """The locals of a frame as C: the struct definitions, the declarations,
    and what Ctx.stack maps."""
    structs: str
    decls: list
    stack: dict


def stack_layout(events, calls, rets, homes, area_end, roles, ptrloads,
                 choice, temps=()) -> StackLayout | None:
    """The locals on the stack, from what the code does there: each address
    it takes starts a local, and the loads and stores from there up to the
    next one are its fields - one at the start, a scalar; more, a struct.
    `choice` = (order, padded): the order of the declarations, and whether
    each local fills the room up to the next one (the callee may use what
    the code does not show); None when the code makes no sense as locals.
    The roles get the type of each address the code hands over; an
    argument whose address is taken becomes a parameter, read and written
    as itself.  `temps` are the slots the conversions go through, which
    the compiler places after the locals."""
    order, padded = choice
    starts, accesses = set(), []
    for e in events:
        if e[0] == "store" and e[2].kind == "SB":
            accesses.append((e[3], e[1]))
        for n in (x for a in e[1:] for x in nodes_in(a)):
            if n.kind == "SA":
                starts.add(n.args[0])
            elif n.kind == "L" and n.args[1].kind == "SB":
                accesses.append((n.args[2], "char *" if n in ptrloads else n.args[0]))
    # so does each struct the code copies there or from there
    starts |= {e for e, t in accesses if t == VEC4}
    for c in calls:
        for a, _f in c.get("args", ()):
            starts |= {n.args[0] for n in nodes_in(a) if n.kind == "SA"}
            accesses += [(n.args[2], SHORTS) for n in nodes_in(a)
                         if n.kind == "L" and n.args[0] == SHORTS and n.args[1].kind == "SB"]
    shorts = {e for e, t in accesses if t == SHORTS and e < HOME}
    starts |= shorts
    for r in rets:
        starts |= {n.args[0] for n in nodes_in(r) if n.kind == "SA"}
    starts = sorted(starts)
    stack, structs = {}, []
    for i, t in (homes or {}).items():
        roles.setdefault(i, t)
        param = roles[i] if roles[i] not in ("ptr", "load") else "char *"
        roles[("ap", i)] = ptr_name(param) + "*"
        stack[HOME + 8 * i] = "p%d" % i
        # an argument of eight bytes the code reads part of: a struct the
        # caller passed by value, in one register
        h = HOME + 8 * i
        part = {}
        for e, t2 in accesses:
            if h <= e < h + 8 and part.setdefault(e - h, t2) != t2 \
                    and SIZES[part[e - h]] != SIZES[t2]:
                return None
        size = 4 if roles[i] in ("ptr", "load") else SIZES.get(roles[i], 8)
        if not part or list(part) == [0] and SIZES[part[0]] == size and part[0] != SHORTS:
            continue                        # the argument itself, read again
        if roles[i] == "unsigned int" and all(t2 == SHORTS and e == h
                                              or t2 == "unsigned short" and e - h in (0, 2)
                                              for e, t2 in accesses if h <= e < h + 8):
            # a structure of two halfwords the caller passed by value
            roles[i], roles[("ap", i)] = SHORTS, SHORTS + " *"
            stack[h], stack[h + 2], stack[("whole", h)] = (
                "p%d.f_0" % i, "p%d.f_2" % i, "p%d" % i)
            continue
        if roles[i] != "unsigned long long" or any(
                r + SIZES[t2] > r2 for (r, t2), r2 in zip(sorted(part.items()), sorted(part)[1:])) \
                or max(r + SIZES[t2] for r, t2 in part.items()) > 8:
            return None
        tag = "{fn}_p%d" % i
        lines, at = [], 0
        for r, t2 in sorted(part.items()):
            if r > at:
                lines.append("char pad_%x[%d];" % (at, r - at))
            lines.append("%sf_%x;" % (ptr_name(t2), r))
            stack[h + r] = "p%d.f_%x" % (i, r)
            at = r + SIZES[t2]
        if at < 8:
            lines.append("char pad_%x[%d];" % (at, 8 - at))
        structs.append("struct %s {\n%s};\n" % (tag, "".join("    %s\n" % x for x in lines)))
        roles[i], roles[("ap", i)] = "struct %s" % tag, "struct %s *" % tag
    fields = {s: {} for s in starts}
    # two words next to each other that the code stores and whose address
    # it does not take: the copy of a structure (`ppu_branch.paired`)
    loose = {e for e, t in accesses if e not in stack and not any(s <= e for s in starts)}
    kinds = {t for e, t in accesses if e in loose}
    pairs = [e for e in sorted(loose) if e + 4 in loose and (e - min(loose)) % 8 == 0]
    if loose and (kinds != {"unsigned int"} or len(loose) != 2 * len(pairs)):
        return None                         # a local whose address is not taken
    for k, e in enumerate(pairs):
        stack[e], stack[e + 4] = "u%d.f_0" % k, "u%d.f_4" % k
        structs.append("struct {fn}_u%d {\n    unsigned int f_0;\n    unsigned int f_4;\n};\n" % k)
    # a local a struct of four floats is stored to whole, and its words
    # read or written as floats: the struct, the floats its fields
    vec4 = "struct " + struct_name("ffff")
    whole = {e for e, t in accesses if e in fields and t == vec4
             and any(t2 == "float" and e <= e2 < e + 16 for e2, t2 in accesses)}
    for e, t in accesses:
        if e in stack:
            continue
        owner = max(s for s in starts if s <= e)
        if owner in whole:
            if t == vec4 and e == owner or t == "float" and (e - owner) % 4 == 0 \
                    and e - owner < 16:
                continue
            return None
        known = fields[owner].setdefault(e - owner, t)
        if SIZES[known] != SIZES[t] and owner not in shorts:
            return None
        if t == "char *":
            fields[owner][e - owner] = t
    bounds = starts[1:] + [area_end]
    if padded and starts:
        # the compiler gives the locals a multiple of 16 bytes: a local that
        # fills the room up to the saved registers ends where that keeps
        # the frame's size
        low = min(starts[:1] + pairs[:1])
        end = low + (area_end - low) // 16 * 16
        if end > starts[-1]:
            bounds[-1] = end
        # or at the first slot of a conversion
        bounds[-1] = min([bounds[-1]] + [t for t in temps if t > starts[-1]])
    decls = []
    names = {s: "l%d" % k for k, s in enumerate(starts)}
    for s, end in zip(starts, bounds):
        f = fields[s]
        span = end - s
        if s in shorts:
            name = names[s]
            if any(r not in (0, 2) or t not in (SHORTS, "unsigned short") for r, t in f.items()):
                return None
            decls.append((s, "%s %s;" % (SHORTS, name)))
            stack[s], stack[s + 2], stack[("whole", s)] = name + ".f_0", name + ".f_2", name
            stack[("sa", s)], roles[("sa", s)] = "&" + name, SHORTS + " *"
            continue
        if s in whole:
            if span < 16:
                return None
            name = names[s]
            decls.append((s, "%s %s;" % (vec4, name)))
            stack[("whole", s)] = name
            for k in range(4):
                stack[s + 4 * k] = "%s.%s" % (name, "xyzw"[k])
            stack[("sa", s)], roles[("sa", s)] = "&" + name, vec4 + " *"
            continue
        size = max((r + SIZES[t] for r, t in f.items()), default=0)
        if size > span or any(r + SIZES[t] > r2 for (r, t), r2 in
                                zip(sorted(f.items()), sorted(f)[1:])):
            return None
        name = names[s]
        if not f:
            if padded and span > 4:
                decls.append((s, "char %s[%d];" % (name, span)))
                stack[("sa", s)], roles[("sa", s)] = name, "char *"
            else:
                decls.append((s, "unsigned int %s;" % name))
                stack[("sa", s)], roles[("sa", s)] = "&" + name, "unsigned int *"
            continue
        if list(f) == [0] and (not padded or size == span):
            t = f[0]
            decls.append((s, "%s%s;" % (ptr_name(t), name)))
            stack[s], stack[("sa", s)], roles[("sa", s)] = name, "&" + name, ptr_name(t) + "*"
            continue
        tag = "{fn}_%s" % name
        lines, at = [], 0
        for r, t in sorted(f.items()):
            if r > at:
                lines.append("char pad_%x[%d];" % (at, r - at))
            lines.append("%sf_%x;" % (ptr_name(t), r))
            stack[s + r] = "%s.f_%x" % (name, r)
            at = r + SIZES[t]
        if padded and span > at:
            lines.append("char pad_%x[%d];" % (at, span - at))
        structs.append("struct %s {\n%s};\n" % (tag, "".join("    %s\n" % x for x in lines)))
        decls.append((s, "struct %s %s;" % (tag, name)))
        stack[("sa", s)], roles[("sa", s)] = "&" + name, "struct %s *" % tag
    decls = [decls[k][1] for k in order] if len(order) == len(decls) else [d for _s, d in decls]
    decls += ["struct {fn}_u%d u%d;" % (k, k) for k in range(len(pairs))]
    return StackLayout("".join(structs) + ("\n" if structs else ""), decls, stack)


def stack_choices(lifted: Lifted) -> list:
    """The choices `stack_layout` is given: every order of up to three
    locals, each with and without the room up to the next; [None] when the
    function keeps nothing on the stack."""
    values = [v for c in lifted.calls for v in list(c["snap"].values()) +
              list(c["fsnap"].values())[:c["nf"]]] + list(lifted.regs.values())
    return choices_of(lifted.frame, lifted.homes, lifted.events, values)


def choices_of(frame, homes, events, values) -> list:
    starts = {n.args[0] for e in events for a in e[1:] for n in nodes_in(a) if n.kind == "SA"}
    for v in values:
        starts |= {n.args[0] for n in nodes_in(v) if n.kind == "SA"}
    if not starts and not homes and not any(e[0] == "store" and e[2].kind == "SB"
                                            for e in events):
        return [None]
    k = len(starts)
    orders = list(itertools.permutations(range(k))) if k <= 3 else [tuple(range(k))]
    return [(o, p) for p in (False, True) for o in orders]


def render(lifted: Lifted, plan, bitfields=False, wide_globals=False, wide_registers=False) -> str | None:
    """One C variant for plan = (order per segment, arities, ret_kind,
    local_mode, layout, the stack's choice); None when the plan does not
    make sense."""
    events, regs, written, calls = lifted.events, lifted.regs, lifted.written, lifted.calls
    orders, arities, ret_kind, local_mode, layout, choice = plan
    for c, n in zip(calls, arities):
        set_arity(c, n, layout, wide_globals, wide_registers)
    ret = regs.get(("r", 3)) if ret_kind == "r3" else regs.get(("f", 1)) if ret_kind == "f1" \
        else None
    if ret_kind and ret is None:
        return None
    roles, ptrloads, ctype = analyse(events, calls, ret)
    ctx = Ctx(ptrloads, ctype, roles)
    ctx.wide_globals, ctx.wide_registers = wide_globals, wide_registers
    on_stack = None
    if choice is not None:
        on_stack = stack_layout(events, calls, [ret], lifted.homes, lifted.area_end, roles,
                                ptrloads, choice, lifted.temps)
        if on_stack is None:
            return None
        ctx.stack = on_stack.stack
    # the segments: the loads and stores before each call, then the call
    segs, cur = [], {"loads": [], "mats": [], "stores": [], "call": None}
    for e in events:
        if e[0] == "load":
            cur["loads"].append(e[1])
        elif e[0] == "mat":
            cur["mats"].append(e[1])
        elif e[0] == "store":
            cur["stores"].append(e)
        else:
            cur["call"] = e[1]
            segs.append(cur)
            cur = {"loads": [], "mats": [], "stores": [], "call": None}
    segs.append(cur)
    body, nv, nq = [], 0, 0
    held, crossed = set(), set()
    held_loads(events + [("return", ret)], calls, id, set(), crossed, held)
    if bitfields:
        ctx.field_statements = []
        ctx.overlaid_words = overlaid_words(events)

    ctx.views = struct_views(events)
    copies = struct_copies([a for e in events for a in e[1:] if isinstance(a, Node)]
                           + [a for c in calls for a, _f in c.get("args", ())] + [ret])
    named = {}
    for s, seg in enumerate(segs):
        for load in seg["loads"]:
            # a struct is copied where its first doubleword is loaded
            lines = copy_lines(load, copies, named, ctx)
            if lines is not None:
                for line in lines:
                    ctx.emit(body, line)
                continue
            if load.args[0] not in (SHORTS, SHORTS_ALIGNED) and (
                    local_mode == "all" or load.args[1].kind == "LK" or (local_mode == "ptr"
                                            and (load in ptrloads or id(load) in held))):
                t = "char *" if load in ptrloads else load.args[0]
                ctx.emit(body, "%sv%d = %s;" % (ptr_name(t), nv, load_expr(load, ctx)))
                ctx.local[load] = "v%d" % nv
                nv += 1
        for a in seg["mats"]:
            if a not in ctx.local:
                ctx.emit(body, "char *q%d = %s + %#x;" % (nq, base_expr(a.args[0], ctx), a.args[1]))
                ctx.local[a] = "q%d" % nq
                nq += 1
        for i in orders[s]:
            _, t, b, d, val = seg["stores"][i]
            ctx.emit(body, store_text(t, b, d, val, ctx))
        if seg["call"] is not None:
            i = seg["call"]
            c = calls[i]
            text = call_text(c, ctype[i], roles, ptrloads, ctype, ctx)
            if ctype[i] != "void":
                ctx.emit(body, "%sr%d = %s;" % (ptr_name(ctype[i]), i, text))
            else:
                ctx.emit(body, text + ";")
    rtype = "void"
    if ret is not None:
        got = return_text(ret, ret_kind, ctx, roles, ptrloads, ctype, written)
        if got is None:
            return None
        rtype, expr = got
        ctx.emit(body, "return %s;" % expr)
    params = params_of(roles, layout)
    head = head_of(events, calls, [ret], roles, ptrloads, ctype)
    if head is None:
        return None
    if on_stack is not None:
        head = on_stack.structs + head
        body = on_stack.decls + body
    head = struct_values_head(events, copied(copies), calls, roles,
                              "\n".join([head] + body)) + arrays_head(ctx) + head
    if ctx.used_word_view:
        body = WORD_VIEW + body
    sig = "%s{fn}(%s)" % (ptr_name(rtype), ", ".join(params) or "void")
    code = with_halves(finish_arrays(head + sig + "\n{\n" + "".join("    %s\n" % s for s in body)
                                     + "}\n"))
    return with_lookup(code, events + [("return", ret)])


def seg_orders(n: int) -> list[tuple[int, ...]]:
    """The orders of n stores the variants try: all of them up to four."""
    if n <= 4:
        return list(itertools.permutations(range(n)))
    base = list(range(n))
    out = [tuple(base), tuple(reversed(base))]
    for k in (1, 2, 3):
        out.append(tuple(base[k:] + base[:k]))
        out.append(tuple(base[-k:] + base[:-k]))
    return out


def natural_orders(stores: list) -> list[tuple[int, ...]]:
    """The orders a source writes a run of stores in, which the scheduler
    mixes: object by object, the fields of each upwards or downwards, the
    objects in the order the code reaches them or in the other.  `stores`
    are the run's events."""
    objects: list[tuple] = []           # (the pointer the object is reached from, its stores)
    for i, (_store, _type, base, offset, _value) in enumerate(stores):
        offset = offset if isinstance(offset, int) else 0
        while isinstance(base, Node) and base.kind == "A" and isinstance(base.args[1], int):
            base, offset = base.args[0], offset + base.args[1]
        for known, held in objects:
            if same_value(known, base):
                held.append((offset, i))
                break
        else:
            objects.append((base, [(offset, i)]))
    up = [[i for _o, i in sorted(held)] for _b, held in objects]
    down = [x[::-1] for x in up]
    out: list[tuple[int, ...]] = []
    for groups in (up, up[::-1], down, down[::-1]):
        order = tuple(i for g in groups for i in g)
        if order not in out:
            out.append(order)
    return out


def natural_sets(runs: list[list]) -> list[tuple]:
    """One order per run of stores: the code's own, then the natural ones,
    every run in the same kind of order."""
    natural = [natural_orders(r) for r in runs]
    return [tuple(tuple(range(len(r))) for r in runs)] + \
        [tuple(n[min(k, len(n) - 1)] for n in natural) for k in range(4)]


def run_orders(runs: list[list], most: int) -> list[tuple]:
    """The orders the variants try for several runs of stores, at most
    `most`, one order per run: the code's own, the natural ones, then the
    others, the last run's first."""
    out = natural_sets(runs)
    out += itertools.islice(itertools.product(*[seg_orders(len(r)) for r in runs]), most)
    return list(dict.fromkeys(out))[:most]


def indexed_table(lifted: Lifted):
    """A leaf returning one element of an external array. The indexed load
    supplies the width, its global base and the argument scaled to bytes."""
    if lifted.calls or not lifted.events or any(e[0] != "load" for e in lifted.events):
        return None
    loads = [e[1] for e in lifted.events]
    value = loads[-1]
    element, address, displacement = value.args
    width = {"unsigned char": 1, "signed char": 1, "unsigned short": 2, "short": 2, "unsigned int": 4,
             "int": 4, "float": 4, "unsigned long long": 8, "double": 8}.get(element)
    result = ("f", 1) if element in ("float", "double") else ("r", 3)
    if not width or lifted.regs.get(result) is not value or displacement or address.kind != "X":
        return None
    for base, index in (address.args, address.args[::-1]):
        signed = index.kind == "OP" and index.args[0] == "extsw"
        if signed:
            index = index.args[1]
        if width > 1:
            if not (index.kind == "OP" and index.args[0] == "<<" and index.args[2].kind == "K"
                    and index.args[2].args[0] == width.bit_length() - 1):
                continue
            index = index.args[1]
        if index.kind != "P":
            continue
        if base.kind == "Z":
            base = base.args[0]
        if base.kind in ("G", "P", "L"):
            break
    else:
        return None
    i = index.args[0]
    types = {i: "int" if signed else "unsigned int"}
    header = ""
    global_address = None
    if base.kind == "G" and loads == [value] and base.args[0] % width == 0:
        global_address = base.args[0]
        array = "g_%08X" % global_address
        header = "extern const %s %s[];\n\n" % (element, array)
    elif base.kind == "P" and loads == [value] and base.args[0] != i:
        j = base.args[0]
        types[j] = "const %s *" % element
        array = "p%d" % j
    elif base.kind == "L" and loads == [base, value]:
        t, owner, offset = base.args
        if owner.kind == "Z":
            owner = owner.args[0]
        if (t != "unsigned int" or owner.kind != "P" or owner.args[0] == i
                or offset < 0 or offset % 4):
            return None
        j = owner.args[0]
        types[j] = "const struct {fn}_source *"
        header = "struct {fn}_source {\n"
        if offset:
            header += "    char pad[0x%X];\n" % offset
        header += "    const %s *table;\n};\n\n" % element
        array = "p%d->table" % j
    else:
        return None
    params = [ptr_name(types.get(j, "int")) + "p%d" % j for j in range(max(types) + 1)]
    code = "%s%s {fn}(%s)\n{\n    return %s[p%d];\n}\n" % (
        header, element, ", ".join(params), array, i)
    return global_address, width, code


def variants(lifted: Lifted) -> list[tuple[str, str, str]]:
    """(key, flags, code) for each variant, every source with each set of
    flags, the plain flags first; at most MAX_VARIANTS."""
    events, written, calls = lifted.events, lifted.written, lifted.calls
    runs: list[list] = [[]]
    for e in events:
        if e[0] == "store":
            runs[-1].append(e)
        elif e[0] == "call":
            runs.append([])
    order_sets = run_orders(runs, 60)
    arity_sets = agreeing_arities(calls)
    # then the combinations with fewer arguments, after all the others
    arity_groups = (arity_sets, agreeing_arities(calls, True, skip=arity_sets))
    rets = [None]
    if ("r", 3) in written:
        rets = [None, "r3"]
    if ("f", 1) in written:
        # a float, or an integer the code converted from one
        rets = [None, "f1"] + (["r3"] if ("r", 3) in written else [])
    has_float = any(r[0] == "f" for r in written) or any(
        e[0] == "store" and e[1] in ("float", "double") for e in events) or any(
        c["nf"] or c["nfhi"] for c in calls)
    layouts = ("pack", "after", "high") if has_float else ("pack",)
    choices = stack_choices(lifted)
    out, seen = [], set()
    table = indexed_table(lifted)
    if table is not None:
        for flags in flag_sets(lifted.fast, lifted.file_toc is not None, lifted.room):
            out.append(("indexed-table", flags, table[2]))
            seen.add((flags, table[2]))
    field_modes = (False, True) if lifted.has_inserts else (False,)
    wide_modes = offset_modes(calls, [lifted.regs.get(("r", 3))])
    for group in arity_groups:
        for ret, arity in itertools.product(rets, group):
            for local_mode in ("ptr", "none", "all"):
                for orders, layout, choice, bits, (wide, registers) in itertools.product(
                        order_sets, layouts, choices, field_modes, wide_modes):
                    plan = (orders, arity, ret, local_mode, layout, choice)
                    try:
                        code = render(lifted, plan, bitfields=bits, wide_globals=wide, wide_registers=registers)
                    except (Unknown, KeyError, AttributeError):
                        code = None
                    if not code:
                        continue
                    for flags in flag_sets(lifted.fast, lifted.file_toc is not None, lifted.room):
                        if (flags, code) in seen:
                            continue
                        seen.add((flags, code))
                        key = "%s|%s|%s|%s|%s" % (
                            ret, ",".join(map(str, arity)), local_mode,
                            ";".join(",".join(map(str, o)) for o in orders), layout)
                        if choice is not None:
                            key += "|%s%s" % ("".join(map(str, choice[0])),
                                              "+" if choice[1] else "")
                        if registers:
                            key += "|wide-register"
                        elif wide:
                            key += "|wide-every-global" if wide == "every" else "|wide-global"
                        out.append((key + "|bitfield" if bits else key, flags, code))
                        if len(out) >= MAX_VARIANTS:
                            return out
    return out


def lift_variants(rows: list, address: int,
                  target: Target) -> tuple[Lifted | None, list[tuple[str, str, str]]]:
    """The lifted function and its variants; (None, []) when the lifter
    gives up."""
    rows = ppu_signed.signed_bytes(rows, address)
    try:
        lifted = lift(rows, address, target)
    except (Unknown, KeyError, ValueError, IndexError):
        return None, []
    found = with_record_returns(variants(lifted))
    for way in ppu_zeros.float_zeros(rows, address):
        try:
            found += [(k + "|float-zero", flags, c) for k, flags, c in
                      with_record_returns(variants(lift(way, address, target)))]
        except (Unknown, KeyError, ValueError, IndexError):
            pass
    found += [(k + "|bool-result", flags, w) for k, flags, w in
              ((k, flags, bool_results(c)) for k, flags, c in found) if w]
    found = ppu_blocks.with_blocks(found)
    if getattr(target, "compiler", None) == ppu_second.COMPILER:
        found = ppu_second.with_second(found, rows)
    return lifted, found


def callees(code: str) -> list[int]:
    """The callees a variant names, by address."""
    return sorted({int(x, 16) for x in re.findall(r"\{callee:([0-9A-F]+)\}", code)})


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("elf")
    parser.add_argument("disassembly")
    parser.add_argument("addresses", nargs="+", type=lambda s: int(s, 16))
    parser.add_argument("--show", type=int, default=4, help="variants shown per function")
    args = parser.parse_args(argv)
    with open(args.elf, "rb") as handle:
        target = Target(PpuElf(handle.read(), args.elf))
    with open(args.disassembly, encoding="utf-8") as handle:
        rows = json.load(handle)
    for a in args.addresses:
        lifted, vs = lift_variants(rows.get("%X" % a, []), a, target)
        print("// 0x%X: %d variants" % (a, len(vs)))
        for key, flags, code in vs[:args.show]:
            print("//", key, flags)
            print(code)
    return 0


if __name__ == "__main__":
    sys.exit(main())
