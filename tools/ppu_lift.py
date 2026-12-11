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

What the lifter does not know - a branch, a local on the stack, vector
code, a register read before it is written - makes it give up on the
function: no variant is better than a wrong one.

A variant's code names the function `{fn}` and a callee `{callee:XXXXXX}`
(its address); the caller puts the names in.

    python ppu_lift.py <eboot.elf> <disassembly.json> <address> [...]

prints the first variants of each function: the JSON is the one
`lift_bodies.py lift` writes in its work directory.
"""
from __future__ import annotations

import argparse
import itertools
import json
import os
import re
import struct
import sys
from typing import NamedTuple

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from ppu_elf import PpuElf  # noqa: E402
from ppu_modules import descriptor  # noqa: E402

LOADS = {"lwz": "unsigned int", "lbz": "unsigned char", "lhz": "unsigned short",
         "lha": "short", "ld": "unsigned long long", "lwa": "int",
         "lfs": "float", "lfd": "double"}
STORES = {"stw": "unsigned int", "stb": "unsigned char", "sth": "unsigned short",
          "std": "unsigned long long", "stfs": "float", "stfd": "double"}
# the same with the address the sum of two registers: `p[i]`
LOADS_X = {m + "x": t for m, t in LOADS.items() if m != "lwa"}
LOADS_X["lwax"] = "int"
STORES_X = {m + "x": t for m, t in STORES.items()}
# a multiply-add of floats: the product of the first two operands, then the
# third added or subtracted, and the whole negated for the `n` forms
FUSED = {"fmadd": ("f+", False), "fmsub": ("f-", False),
         "fnmadd": ("f+", True), "fnmsub": ("f-", True)}
# the flags of the build's family, in the order a match is preferred: the
# plain ones, then with the register-renaming pass (docs/COMPILER.md)
FLAGS = "-O2 -falign-functions=4"
FLAG_SETS = [FLAGS, FLAGS + " -frename-registers", "-O1 -falign-functions=4"]
# the strict aliasing rule off: tried only for the functions no variant
# matches with the sets above (docs/COMPILER.md, aliasing), so that a
# function claimed with it fails without it
ALIASING = "-fno-strict-aliasing"
SECOND_FLAG_SETS = [FLAGS + " " + ALIASING, FLAGS + " -frename-registers " + ALIASING]
ALL_FLAG_SETS = FLAG_SETS + SECOND_FLAG_SETS
MAX_VARIANTS = 400
# what follows a call to a function the compiler does not know: a nop, which
# the linker makes the restore of the TOC pointer when the callee needs it
NOP_WORD, TOC_RESTORE_WORD = 0x60000000, 0xE8410028
# how a callee is declared when the compiler knew it bound locally: no nop
# after its calls, and a call last in the function becomes a jump
HIDDEN = ' __attribute__((visibility("hidden")))'
# the stack, counted from r1 as the function finds it: the doubleword where
# the return address is saved, the home of the first argument, and the
# fixed area at the bottom of a frame (the link area and the parameter area)
LR_SAVE, TOC_SAVE, HOME, FIXED = 16, 40, 48, 112
# the registers a call does not preserve
VOLATILE = [("r", 0)] + [("r", i) for i in range(4, 13)] + [("f", i) for i in range(0, 14)]


class Unknown(Exception):
    """Something the lifter does not know: it gives up on the function."""


class Target:
    """What the lifter reads from the executable: the TOC base the module
    descriptor gives each function, and the TOC's entries."""

    def __init__(self, elf: PpuElf):
        self.elf = elf
        self.bases = dict(descriptor(elf))

    def entry(self, slot: int) -> int:
        return int.from_bytes(self.elf.read_vaddr(slot, 4), "big")


class Node:
    """A value: P argument, F float argument, K constant, L load, A pointer
    plus offset, Z the low 32 bits (clrldi), OP operation, C call result,
    G the address of a global (from the TOC), KF a float constant (from the
    TOC), V a variable a loop carries from one round to the next; on the
    stack, SB the frame (the base of a load or a store of a local), SA the
    address of a local, AP the address of an argument, which lives in its
    home in the caller's frame."""
    __slots__ = ("kind", "args")

    def __init__(self, kind, *args):
        self.kind, self.args = kind, args

    def __repr__(self):
        return "%s%r" % (self.kind, self.args)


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


# the compares, by mnemonic: the width and the signedness of the comparison
COMPARES = {"cmpwi": "w", "cmpw": "w", "cmplwi": "lw", "cmplw": "lw",
            "cmpdi": "d", "cmpd": "d", "cmpldi": "ld", "cmpld": "ld",
            "fcmpu": "f", "fcmpo": "f"}


def lift(rows: list, address: int, target: Target, addrs: list | None = None,
         end: int | None = None, ids: dict | None = None, start: dict | None = None,
         loops: dict | None = None, open_end: bool = False) -> Lifted:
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
    insns = [parse(t) for _, t in rows]
    words = [w for w, _ in rows]
    if addrs is None:
        addrs = [address + 4 * k for k in range(len(rows))]
    if end is None:
        end = address + 4 * len(rows)
    regs = {}
    for i in range(8):
        regs[("r", 3 + i)] = Node("P", i)
        regs[("f", 1 + i)] = Node("F", i)
    written, since = set(), set()
    events, calls = [], []
    event_at = []
    crs = {}
    merged = {}             # cr -> {bit: "le" or "ge"}: a `cror` of a float compare
    if start is not None:
        regs = dict(start["regs"])
        crs = dict(start["crs"])
        written = set(start["written"])
    saved = set()
    saved_at = set()        # the frame offsets that hold a saved register
    slots = []
    base = target.bases.get(address)
    # The stack: every offset from r1 is counted from r1 as the function
    # finds it (`at`), so that a save before the frame is made and its
    # restore after meet.  The locals lie from FIXED above the bottom of
    # the frame up to the saved registers; an argument whose address is
    # taken is stored in its home, a doubleword of the caller's parameter
    # area, from HOME on.
    frame, sp = None, 0
    homes = {}
    if start is not None and start.get("frame") is not None:
        frame, sp, homes = start["frame"], start["sp"], dict(start["homes"])
    stack = Node("SB")
    descriptor = None       # the descriptor of a function called through a pointer

    def at(text):
        return mem(text)[0] + sp

    def home(e):
        """The argument whose home is at `e`, or None."""
        i, rem = divmod(e - HOME, 8)
        return i if e >= HOME and rem == 0 and i < 8 else None

    def local(e):
        return frame is not None and FIXED - frame <= e < 0

    def get(r):
        if r not in regs:
            raise Unknown("dead register %s%d" % r)
        return regs[r]

    def call(callee, at, tail=False, local=False, fnptr=None):
        snap = {i: regs.get(("r", 3 + i)) for i in range(8)}
        lo = max([r[1] - 3 + 1 for r in since if r[0] == "r" and 3 <= r[1] <= 10], default=0)
        hi = lo
        while hi < 8 and hi < lo + 2 and snap.get(hi) is not None and snap[hi].kind in ("P", "C"):
            hi += 1
        # The highest register written before the call may be a temporary
        # (a copy, or a value just stored), not an argument: fewer arguments
        # are tried too, down to two less, and never past a register that
        # holds no value.
        live = next((i for i in range(8) if snap[i] is None), 8)
        fewer = [n for n in range(lo - 1, lo - 3, -1) if 0 <= n <= live]
        if lo > live:
            fewer = sorted(set(fewer) | {live}, reverse=True)
        idx = len(calls) if ids is None else ids.setdefault(at, len(ids))
        calls.append({"target": callee, "snap": snap, "arity": (lo, hi), "fewer": fewer,
                      "tail": tail, "local": local or tail, "at": at, "id": idx,
                      "fnptr": fnptr,
                      "since": sorted(r[1] - 3 for r in since
                                      if r[0] == "r" and 3 <= r[1] <= 10)})
        events.append(("call", idx))
        event_at.append(at)
        for r in VOLATILE:
            regs.pop(r, None)
        regs[("r", 3)] = Node("C", idx)
        written.add(("r", 3))
        since.clear()

    for k, (mn, ops) in enumerate(insns):
        last = k == len(insns) - 1
        w = words[k]
        here = addrs[k]
        if mn == "?br":
            cr, bit, value = ops
            if cr not in crs:
                raise Unknown("branch on an unknown condition")
            bit = merged.get(cr, {}).get(bit, bit)
            events.append(("cond", Node("CMP", *crs[cr]), bit, value == "1"))
            event_at.append(here)
            continue
        if mn == "?ctr":
            continue
        if mn == "?loop":
            loop = loops[int(ops[0])]   # ops[1:] == ["skip"]: around it
            init = {r: regs.get(r) for r in sorted(loop["carried"])}
            snapshot = {"regs": dict(regs), "crs": dict(crs), "written": set(written),
                        "skip": ops[1:] == ["skip"], "frame": frame, "sp": sp,
                        "homes": dict(homes)}
            events.append(("loop", int(ops[0]), init, snapshot))
            event_at.append(here)
            for r in loop["written"]:
                regs.pop(r, None)
            for r, v in loop["carried"].items():
                regs[r] = Node("V", v)
                written.add(r)
            crs.clear()
            since.clear()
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
        if mn == "cror":
            # `a <= b` and `a >= b` of floats: the equal bit made the union of
            # itself and the less-than or the greater-than bit
            (cd, bd), (ca, ba), (cb, bb) = (cr_bit(o) for o in ops)
            other = {ba, bb} - {"eq"}
            if not (cd == ca == cb and bd == "eq" and "eq" in (ba, bb) and other <= {"lt", "gt"}
                    and len(other) == 1 and crs.get(cd, ("",))[0] == "f"):
                raise Unknown("cror")
            merged[cd] = {"eq": "le" if other == {"lt"} else "ge"}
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
            i = home(e)
            if i is not None and i in homes:
                node = Node("AP", i)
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
            if mn in ("std", "stw", "stfd") and (
                    r in saved or (r[1] >= 14 and r not in written) or r == ("r", 0) and
                    r not in written and e == LR_SAVE):
                saved.add(r)
                saved_at.add(e)
                continue
            val = get(r)
            i = home(e)
            if i is not None and i not in homes and val.kind == "P" and val.args[0] == i \
                    and mn in ("stw", "std"):
                homes[i] = STORES[mn]       # the argument whose address is taken
                continue
            if not (local(e) or i in homes):
                raise Unknown("stack store")
            events.append(("store", STORES[mn], stack, e, val))
            event_at.append(here)
            continue
        if mn in LOADS and ops[1].endswith("(r1)"):
            r, e = reg(ops[0]), at(ops[1])
            if r == ("r", 2) or r in saved:
                continue
            if e in saved_at:
                # the return address, read back into another register
                regs.pop(r, None)
                saved.add(r)
                continue
            if not (local(e) or home(e) in homes):
                raise Unknown("stack load")
            node = Node("L", LOADS[mn], stack, e)
            events.append(("load", node))
            event_at.append(here)
            regs[r] = node
            written.add(r)
            since.add(r)
            continue
        if mn == "bl":
            # the compiler leaves no nop after a call to a function that
            # binds locally
            call(branch_target(w, here), here,
                 local=words[k + 1] not in (NOP_WORD, TOC_RESTORE_WORD))
            continue
        # the TOC: the address of a global, or a float constant
        if mn in ("lwz", "lfs") and len(ops) == 2 and ops[1].endswith("(r2)"):
            if base is None:
                raise Unknown("no TOC base")
            d, _ = mem(ops[1])
            slot = base + d
            if slot not in slots:
                slots.append(slot)
            if mn == "lwz":
                node = Node("G", target.entry(slot))
            else:
                node = Node("KF", target.entry(slot))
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
        elif mn in STORES:
            d, b = mem(ops[1])
            events.append(("store", STORES[mn], get(b), d, get(reg(ops[0]))))
            event_at.append(here)
            continue
        elif mn in LOADS_X:
            node = Node("L", LOADS_X[mn], Node("X", get(reg(ops[1])), get(reg(ops[2]))), 0)
            events.append(("load", node))
            event_at.append(here)
            dst = reg(ops[0])
        elif mn in STORES_X:
            events.append(("store", STORES_X[mn], Node("X", get(reg(ops[1])), get(reg(ops[2]))),
                           0, get(reg(ops[0]))))
            event_at.append(here)
            continue
        elif mn == "li":
            node, dst = Node("K", int(ops[1], 0)), reg(ops[0])
        elif mn == "lis":
            v = int(ops[1], 0) << 16
            if v & 0x80000000:
                v -= 1 << 32
            node, dst = Node("K", v), reg(ops[0])
        elif mn in ("mr", "fmr"):
            if ops[0] == ops[1]:
                # `or rN,rN,rN`: a hint to the processor, which C does not write
                raise Unknown("a hint")
            node, dst = get(reg(ops[1])), reg(ops[0])
        elif mn in ("addi", "ori", "oris", "xori", "andi.", "mulli"):
            src = get(reg(ops[1]))
            imm = int(ops[2], 0)
            if mn == "oris":
                imm <<= 16
            if src.kind == "K":
                v = src.args[0]
                v = {"addi": v + imm, "ori": v | imm, "oris": v | imm, "xori": v ^ imm,
                     "andi.": v & imm, "mulli": v * imm}[mn]
                node = Node("K", v)
            elif mn == "addi" and src.kind in ("P", "L", "C", "G"):
                node = Node("A", src, imm)
            else:
                sym = {"addi": "+", "ori": "|", "oris": "|", "xori": "^", "andi.": "&",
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
        elif mn in ("extsw", "extsh", "extsb", "fneg", "fabs", "frsp"):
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
        elif mn == "rldicl" and ops[2:] == ["32", "32"]:
            # the high word of a doubleword
            node, dst = Node("OP", "hi32", get(reg(ops[1]))), reg(ops[0])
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
            node, dst = Node("OP", sym, a, b), reg(ops[0])
        elif mn in ("slwi", "srwi", "clrlwi", "srawi"):
            src, n = get(reg(ops[1])), int(ops[2])
            if mn == "clrlwi":
                node = Node("OP", "&", src, Node("K", (1 << (32 - n)) - 1))
            else:
                node = Node("OP", {"slwi": "<<", "srwi": ">>", "srawi": ">>s"}[mn],
                            src, Node("K", n))
            dst = reg(ops[0])
        elif mn in ("fadds", "fsubs", "fmuls", "fdivs", "fadd", "fsub", "fmul", "fdiv"):
            a, b = get(reg(ops[1])), get(reg(ops[2]))
            node = Node("OP", "f" + {"a": "+", "s": "-", "m": "*", "d": "/"}[mn[1]], a, b)
            dst = reg(ops[0])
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
                raise Unknown("rlwinm rotate")
            dst = reg(ops[0])
        else:
            raise Unknown(mn)
        regs[dst] = node
        written.add(dst)
        since.add(dst)
        if mn == "andi." or dot:
            crs["cr0"] = ("w", node, Node("K", 0))
    area_end = min([e for e in saved_at if e < 0], default=0)
    return Lifted(address, events, regs, written, calls, base, slots, event_at,
                  frame, homes, area_end)


# ---------------------------------------------------------------- types
def ptr_name(t: str) -> str:
    return t if t.endswith("*") else t + " "


# what a compare says of its operands' types
COMPARE_TYPES = {"w": "int", "lw": "unsigned int", "d": "ptr", "ld": "ptr", "f": "float"}


def analyse(events, calls, ret, more_rets=(), extra=()):
    """Parameter roles, pointer loads, call result types; `more_rets` are
    the values the other returns of a function with branches give, and
    `extra` (value, the type it is wanted as) pairs the code reads
    elsewhere - where a loop's variables start, and what a round makes
    of them."""
    roles, ptrloads, ctype = {}, set(), {}

    def walk(n, want):
        k = n.kind
        if k == "P":
            i = n.args[0]
            if want == "ptr" or roles.get(i) == "char *":
                roles[i] = "char *"
            elif i not in roles:
                roles[i] = want
        elif k == "F":
            roles[("f", n.args[0])] = want
        elif k == "V":
            i = ("v", n.args[0])
            if want == "ptr" or roles.get(i) == "char *":
                roles[i] = "char *"
            elif i not in roles or roles[i] == "load":
                roles[i] = want
        elif k == "L":
            walk(n.args[1], "ptr")
            if want == "ptr":
                ptrloads.add(n)
        elif k == "A":
            walk(n.args[0], "ptr")
        elif k == "X":
            walk(n.args[0], "ptr")
            walk(n.args[1], "int")
        elif k == "Z":
            walk(n.args[0], "ptr" if n.args[0].kind in ("A", "C") else want)
        elif k in ("G", "KF"):
            pass
        elif k == "C":
            i = n.args[0]
            t = "char *" if want == "ptr" else want
            if ctype.get(i) in (None, "int"):
                ctype[i] = t
        elif k == "OP":
            op = n.args[0]
            if op == "extsw":
                walk(n.args[1], "int")
            elif op in ("<<64", ">>64", "hi32", ">>s64"):
                walk(n.args[1], "long long" if op == ">>s64" else "unsigned long long")
                if len(n.args) > 2:
                    walk(n.args[2], "int")
            elif op == "zext":
                walk(n.args[1], "unsigned char" if n.args[2] == 56 else "unsigned short")
            else:
                for a in n.args[1:]:
                    if isinstance(a, Node):
                        walk(a, "float" if op.startswith("f") else "int")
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
                else:
                    walk(n, COMPARE_TYPES[kind])
    for c in calls:
        for j in range(c["n"]):
            walk(c["snap"][j], "int")
        if c.get("fnptr") is not None:
            walk(c["fnptr"], "ptr")
    for r in (ret,) + tuple(more_rets):
        if r is not None:
            walk(r, "unsigned long long" if r.kind == "C" else "unsigned int")
    for n, want in extra:
        walk(n, want)
    for i in range(len(calls)):
        ctype.setdefault(i, "void")
    return roles, ptrloads, ctype


def arg_type(n, roles, ptrloads, ctype):
    k = n.kind
    if k == "P":
        return roles.get(n.args[0], "int")
    if k == "V":
        t = roles.get(("v", n.args[0]), "int")
        return "char *" if t in ("ptr", "load") else t
    if k == "K" or k == "OP":
        return "int"
    if k == "L":
        return "char *" if n in ptrloads else n.args[0]
    if k == "C":
        return ctype[n.args[0]]
    if k in ("A", "Z", "G", "X"):
        return "char *"
    if k == "KF":
        return "float"
    if k in ("SA", "AP"):
        return roles[(k.lower(), n.args[0])]
    raise Unknown("arg " + k)


# ---------------------------------------------------------------- C text
class Ctx:
    def __init__(self, ptrloads, ctype):
        self.local = {}
        self.ptrloads = ptrloads
        self.ctype = ctype
        # base -> the struct it points to, when the code names the fields
        # (ppu_branch.py); None: every access is a cast of the base plus
        # an offset
        self.structs = None
        # the locals on the stack: offset -> the C of what is there, and
        # ("sa", offset) -> the C of its address (StackLayout)
        self.stack = {}


def struct_of(b, ctx):
    """The struct a base points to when the code names its fields, or None."""
    if ctx.structs is None:
        return None
    while b.kind == "Z":
        b = b.args[0]
    return ctx.structs.get(b)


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
    if k == "P":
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
    if k == "L":
        return load_expr(n, ctx)
    if k == "A":
        return "(%s + %#x)" % (as_bytes(n.args[0], ctx), n.args[1])
    if k == "Z":
        return c_expr(n.args[0], ctx)
    if k == "C":
        return "r%d" % n.args[0]
    if k == "X":
        return "(%s + %s)" % (as_bytes(n.args[0], ctx), c_expr(n.args[1], ctx))
    if k == "SA":
        return ctx.stack[("sa", n.args[0])]
    if k == "AP":
        return "&p%d" % n.args[0]
    op = n.args[0]
    if op in ("~", "neg"):
        return "(%s%s)" % ("~" if op == "~" else "-", c_expr(n.args[1], ctx))
    if op == "zext":
        return "(%s)%s" % ("unsigned char" if n.args[2] == 56 else "unsigned short",
                           c_expr(n.args[1], ctx))
    if op in ("extsw", "extsh", "extsb"):
        return "(%s)%s" % ({"extsw": "int", "extsh": "short", "extsb": "signed char"}[op],
                           c_expr(n.args[1], ctx))
    if op in ("fneg", "fabs", "frsp"):
        return {"fneg": "-%s", "fabs": "__builtin_fabsf(%s)", "frsp": "(float)%s"}[op] % \
            c_expr(n.args[1], ctx)
    if op == ">>s":
        return "((int)%s >> %s)" % (c_expr(n.args[1], ctx), c_expr(n.args[2], ctx))
    if op == "hi32":
        return "(unsigned int)(%s >> 32)" % c_expr(n.args[1], ctx)
    if op in ("<<64", ">>64", ">>s64"):
        return "(%s %s %s)" % (c_expr(n.args[1], ctx), op[:2], c_expr(n.args[2], ctx))
    sym = op[1:] if op.startswith("f") and len(op) == 2 else op
    if sym in ("+", "-"):
        return "(%s %s %s)" % (as_bytes(n.args[1], ctx), sym, as_bytes(n.args[2], ctx))
    return "(%s %s %s)" % (c_expr(n.args[1], ctx), sym, c_expr(n.args[2], ctx))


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
        return "(%s)" % load_expr(b, ctx, as_ptr=True)
    return c_expr(b, ctx)


def load_expr(n, ctx, as_ptr=False, ptype=None):
    """A load as C; `ptype` is the pointer type a loaded pointer is read
    as, `char *` when none is given."""
    t, b, d = n.args
    if b.kind == "SB":
        return ctx.stack[d]
    if struct_of(b, ctx):
        return "%s->f_%x" % (base_expr(b, ctx), d)
    if as_ptr or n in ctx.ptrloads:
        t = ptype or "char *"
    return "*(%sconst *)%s" % (ptr_name(t), address_text(b, d, ctx))


def call_text(c, rt, roles, ptrloads, ctype, ctx) -> str:
    """A call as a C expression: to a callee's placeholder, or through a
    pointer, cast to the type of the function the code calls."""
    args = ", ".join(c_expr(c["snap"][j], ctx) for j in range(c["n"]))
    if c.get("fnptr") is None:
        return "{callee:%X}(%s)" % (c["target"], args)
    types = [arg_type(c["snap"][j], roles, ptrloads, ctype) for j in range(c["n"])]
    return "((%s(*)(%s))%s)(%s)" % (ptr_name(rt), ", ".join(types) or "void",
                                    c_expr(c["fnptr"], ctx), args)


def store_text(t, b, d, val, ctx) -> str:
    """A store as a C statement."""
    if b.kind == "SB":
        return "%s = %s;" % (ctx.stack[d], c_expr(val, ctx))
    if struct_of(b, ctx):
        return "%s->f_%x = %s;" % (base_expr(b, ctx), d, c_expr(val, ctx))
    return "*(%s*)%s = %s;" % (ptr_name(t), address_text(b, d, ctx), c_expr(val, ctx))


def address_text(b, d, ctx) -> str:
    """A base and an offset as an address; an indexed address (`X`) at
    offset 0 is the sum of its two registers."""
    if b.kind == "X" and not d:
        return base_expr(b, ctx)
    return "(%s + %#x)" % (base_expr(b, ctx), d)


def globals_of(events, calls, ret) -> set[int]:
    """The addresses of the globals the code names."""
    found = set()

    def walk(n):
        if not isinstance(n, Node):
            return
        if n.kind == "G":
            found.add(n.args[0])
        for a in n.args:
            walk(a)
    for e in events:
        for a in e[1:]:
            walk(a)
    for c in calls:
        for j in range(c.get("n", 0)):
            walk(c["snap"][j])
        walk(c.get("fnptr"))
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
    elif r.kind == "OP" and r.args[0] == "zext":
        rtype = "unsigned char" if r.args[2] == 56 else "unsigned short"
        expr = c_expr_c(r.args[1], ctx)
    elif r.kind == "Z":
        inner = r.args[0]
        pointer = inner.kind in ("A", "C") or (
            inner.kind == "V" and roles.get(("v", inner.args[0])) in ("char *", "ptr", "load")) \
            or (inner.kind == "P" and roles.get(inner.args[0]) in ("char *", "ptr"))
        rtype = "char *" if pointer else "unsigned int"
        expr = c_expr_c(inner, ctx)
    elif r.kind == "L":
        rtype = "char *" if r in ptrloads else r.args[0]
        if rtype in ("float", "double"):
            return None
        expr = c_expr(r, ctx)
    elif r.kind == "K":
        rtype, expr = "int", c_expr(r, ctx)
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
    slots = {i: ("p", i, t) for i, t in ints.items()}
    nxt = 0 if layout == "pack" else max(ints, default=-1) + 1
    for i in range(max(flts, default=-1) + 1):
        while nxt in slots:
            nxt += 1
        t = flts.get(i, "float")
        slots[nxt] = ("f", i, t if t in ("float", "double") else "float")
        nxt += 1
    params = []
    for k in range(max(slots, default=-1) + 1):
        kind, i, t = slots.get(k, ("p", k, "int"))
        params.append("%s%s%d" % (ptr_name(t), kind, i))
    return params


def head_of(events, calls, rets, roles, ptrloads, ctype) -> str | None:
    """The declarations of the globals and the callees; None when one
    callee would need two prototypes."""
    protos, local = {}, set()
    for i, c in enumerate(calls):
        if c.get("fnptr") is not None:
            continue                    # its type is written at the call
        types = tuple(arg_type(c["snap"][j], roles, ptrloads, ctype) for j in range(c["n"]))
        p = (ctype[i], types)
        if protos.setdefault(c["target"], p) != p:
            return None
        if c["local"]:
            local.add(c["target"])
    head = ""
    found = set()
    for r in rets:
        found |= globals_of(events, calls, r)
    for g in sorted(found):
        head += "extern char g_%08X[];\n" % g
    for t, (rt, types) in sorted(protos.items()):
        head += "extern %s{callee:%X}(%s);\n" % (ptr_name(rt), t,
                                                 ", ".join(types) if types else "void")
        if t in local:
            head = head[:-2] + HIDDEN + ";\n"
    if head:
        head += "\n"
    return head


# the size of each type a load or a store gives; a pointer is 32 bits
SIZES = {"unsigned char": 1, "unsigned short": 2, "short": 2, "unsigned int": 4, "int": 4,
         "char *": 4, "float": 4, "unsigned long long": 8, "double": 8}


def nodes_in(n):
    if isinstance(n, Node):
        yield n
        for a in n.args:
            yield from nodes_in(a)


class StackLayout(NamedTuple):
    """The locals of a frame as C: the struct definitions, the declarations,
    and what Ctx.stack maps."""
    structs: str
    decls: list
    stack: dict


def stack_layout(events, calls, rets, homes, area_end, roles, ptrloads,
                 choice) -> StackLayout | None:
    """The locals on the stack, from what the code does there: each address
    it takes starts a local, and the loads and stores from there up to the
    next one are its fields - one at the start, a scalar; more, a struct.
    `choice` = (order, padded): the order of the declarations, and whether
    each local fills the room up to the next one (the callee may use what
    the code does not show); None when the code makes no sense as locals.
    The roles get the type of each address the code hands over; an
    argument whose address is taken becomes a parameter, read and written
    as itself."""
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
    for c in calls:
        for j in range(c.get("n", 0)):
            starts |= {n.args[0] for n in nodes_in(c["snap"][j]) if n.kind == "SA"}
    for r in rets:
        starts |= {n.args[0] for n in nodes_in(r) if n.kind == "SA"}
    starts = sorted(starts)
    stack = {}
    for i, t in (homes or {}).items():
        roles.setdefault(i, t)
        param = roles[i] if roles[i] not in ("ptr", "load") else "char *"
        roles[("ap", i)] = ptr_name(param) + "*"
        stack[HOME + 8 * i] = "p%d" % i
    fields = {s: {} for s in starts}
    for e, t in accesses:
        if e in stack:
            continue
        owner = max((s for s in starts if s <= e), default=None)
        if owner is None:
            return None                     # a local whose address is not taken
        known = fields[owner].setdefault(e - owner, t)
        if SIZES[known] != SIZES[t]:
            return None
        if t == "char *":
            fields[owner][e - owner] = t
    bounds = starts[1:] + [area_end]
    structs, decls = [], []
    names = {s: "l%d" % k for k, s in enumerate(starts)}
    for s, end in zip(starts, bounds):
        f = fields[s]
        span = end - s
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
    return StackLayout("".join(structs) + ("\n" if structs else ""), decls, stack)


def stack_choices(lifted: Lifted) -> list:
    """The choices `stack_layout` is given: every order of up to three
    locals, each with and without the room up to the next; [None] when the
    function keeps nothing on the stack."""
    values = [v for c in lifted.calls for v in c["snap"].values()] + list(lifted.regs.values())
    return choices_of(lifted.frame, lifted.homes, lifted.events, values)


def choices_of(frame, homes, events, values) -> list:
    if frame is None:
        return [None]
    starts = {n.args[0] for e in events for a in e[1:] for n in nodes_in(a) if n.kind == "SA"}
    for v in values:
        starts |= {n.args[0] for n in nodes_in(v) if n.kind == "SA"}
    if not starts and not homes and not any(e[0] == "store" and e[2].kind == "SB"
                                            for e in events):
        return [None]
    k = len(starts)
    orders = list(itertools.permutations(range(k))) if k <= 3 else [tuple(range(k))]
    return [(o, p) for p in (False, True) for o in orders]


def render(lifted: Lifted, plan) -> str | None:
    """One C variant for plan = (order per segment, arities, ret_kind,
    local_mode, layout, the stack's choice); None when the plan does not
    make sense."""
    events, regs, written, calls = lifted.events, lifted.regs, lifted.written, lifted.calls
    orders, arities, ret_kind, local_mode, layout, choice = plan
    for c, n in zip(calls, arities):
        c["n"] = n
    ret = regs.get(("r", 3)) if ret_kind == "r3" else regs.get(("f", 1)) if ret_kind == "f1" \
        else None
    if ret_kind and ret is None:
        return None
    roles, ptrloads, ctype = analyse(events, calls, ret)
    ctx = Ctx(ptrloads, ctype)
    on_stack = None
    if choice is not None:
        on_stack = stack_layout(events, calls, [ret], lifted.homes, lifted.area_end, roles,
                                ptrloads, choice)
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
    for s, seg in enumerate(segs):
        for load in seg["loads"]:
            if local_mode == "all" or (local_mode == "ptr" and load in ptrloads):
                t = "char *" if load in ptrloads else load.args[0]
                body.append("%sv%d = %s;" % (ptr_name(t), nv, load_expr(load, ctx)))
                ctx.local[load] = "v%d" % nv
                nv += 1
        for a in seg["mats"]:
            if a not in ctx.local:
                body.append("char *q%d = %s + %#x;" % (nq, base_expr(a.args[0], ctx), a.args[1]))
                ctx.local[a] = "q%d" % nq
                nq += 1
        for i in orders[s]:
            _, t, b, d, val = seg["stores"][i]
            body.append(store_text(t, b, d, val, ctx))
        if seg["call"] is not None:
            i = seg["call"]
            c = calls[i]
            text = call_text(c, ctype[i], roles, ptrloads, ctype, ctx)
            if ctype[i] != "void":
                body.append("%sr%d = %s;" % (ptr_name(ctype[i]), i, text))
            else:
                body.append(text + ";")
    rtype = "void"
    if ret is not None:
        got = return_text(ret, ret_kind, ctx, roles, ptrloads, ctype, written)
        if got is None:
            return None
        rtype, expr = got
        body.append("return %s;" % expr)
    params = params_of(roles, layout)
    head = head_of(events, calls, [ret], roles, ptrloads, ctype)
    if head is None:
        return None
    if on_stack is not None:
        head = on_stack.structs + head
        body = on_stack.decls + body
    sig = "%s{fn}(%s)" % (ptr_name(rtype), ", ".join(params) or "void")
    return head + sig + "\n{\n" + "".join("    %s\n" % s for s in body) + "}\n"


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


def variants(lifted: Lifted) -> list[tuple[str, str, str]]:
    """(key, flags, code) for each variant, every source with each set of
    flags, the plain flags first; at most MAX_VARIANTS."""
    events, written, calls = lifted.events, lifted.written, lifted.calls
    counts, cur = [], 0
    for e in events:
        if e[0] == "store":
            cur += 1
        elif e[0] == "call":
            counts.append(cur)
            cur = 0
    counts.append(cur)
    order_sets = list(itertools.islice(itertools.product(*[seg_orders(n) for n in counts]), 60))
    arity_sets = list(itertools.islice(itertools.product(
        *[range(c["arity"][0], c["arity"][1] + 1) for c in calls]), 8))
    # then the combinations with fewer arguments, after all the others
    more = [a for a in itertools.islice(itertools.product(
        *[list(range(c["arity"][0], c["arity"][1] + 1)) + c["fewer"] for c in calls]), 64)
        if a not in arity_sets]
    arity_groups = (arity_sets, more[:8])
    rets = [None]
    if ("r", 3) in written:
        rets = [None, "r3"]
    if ("f", 1) in written:
        rets = [None, "f1"]
    has_float = any(r[0] == "f" for r in written) or any(
        e[0] == "store" and e[1] in ("float", "double") for e in events)
    layouts = ("pack", "after") if has_float else ("pack",)
    choices = stack_choices(lifted)
    out, seen = [], set()
    for group in arity_groups:
        for ret, arity in itertools.product(rets, group):
            for local_mode in ("ptr", "none", "all"):
                for orders, layout, choice in itertools.product(order_sets, layouts, choices):
                    plan = (orders, arity, ret, local_mode, layout, choice)
                    try:
                        code = render(lifted, plan)
                    except (Unknown, KeyError, AttributeError):
                        code = None
                    if not code:
                        continue
                    for flags in FLAG_SETS:
                        if (flags, code) in seen:
                            continue
                        seen.add((flags, code))
                        key = "%s|%s|%s|%s|%s" % (
                            ret, ",".join(map(str, arity)), local_mode,
                            ";".join(",".join(map(str, o)) for o in orders), layout)
                        if choice is not None:
                            key += "|%s%s" % ("".join(map(str, choice[0])),
                                              "+" if choice[1] else "")
                        out.append((key, flags, code))
                        if len(out) >= MAX_VARIANTS:
                            return out
    return out


def lift_variants(rows: list, address: int,
                  target: Target) -> tuple[Lifted | None, list[tuple[str, str, str]]]:
    """The lifted function and its variants; (None, []) when the lifter
    gives up."""
    try:
        lifted = lift(rows, address, target)
    except (Unknown, KeyError, ValueError, IndexError):
        return None, []
    return lifted, variants(lifted)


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
