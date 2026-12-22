#!/usr/bin/env python3
"""A routine's arity, read from its own code.

The PPU passes the first eight integer arguments in r3 to r10 (docs/ABI.md).
A routine's arity is measured from the registers of that range its code
reads before writing them, on some path from its entry, and from those it
hands unchanged to a routine it calls that reads them: the highest of
them, counted from r3, is the number of its arguments.  A call through a
pointer hands nothing measured on; a routine that saves all eight
registers (a variadic one) has eight.  The floating point arguments are
passed in f1 to f13, and counted the same way (`float_arities`).

The lifter reads a caller's registers r3 to r10 at a call: those the
caller wrote are its candidates for the arguments, and a temporary the
caller left in one of them is not one.  The callee's arity, measured
here, tells them apart (`ppu_lift.Target.arity`, `float_arity`).

    python tools/ppu_arity.py <listing.json> [--disc <elf>] [<address hex>...]
"""
from __future__ import annotations

import argparse
import collections
import json
import re
import sys

ARGS = tuple(range(3, 11))
FLOAT_ARGS = tuple(range(1, 14))
VOLATILE = frozenset(range(0, 13))
FLOAT_VOLATILE = frozenset(range(0, 14))
REG = re.compile(r"(?<![\w.])r(\d+)\b")
FLOAT_REG = re.compile(r"(?<![\w.])f(\d+)\b")
SAVE = re.compile(r"(stdu?) r(\d+),(-?\d+)\(r1\)")
HOME = 48                       # the first argument's place in the parameter area
# the mnemonics that write no register of their first operand
READ_ONLY = ("st", "cmp", "tw", "td", "mtctr", "mtlr", "mtcrf", "mtocrf", "mtspr",
             "dcb", "icbi", "sync", "lwsync", "isync", "eieio", "mtxer")
# the mnemonics that also read the register they write
READ_WRITE = ("rlwimi", "rldimi", "insrwi", "insrdi", "inslwi")


def registers(text: str) -> list[int]:
    return [int(x) for x in REG.findall(text)]


def float_access(text: str) -> tuple[set[int], set[int]]:
    """(the floating point registers an instruction reads, those it
    writes): a store and an instruction whose first operand is no such
    register, as a comparison, write none."""
    body = (text or "").split("#")[0].strip()
    mn, _, rest = body.partition(" ")
    if not rest or mn.startswith("b"):
        return set(), set()
    first, _, others = rest.partition(",")
    found = [int(x) for x in FLOAT_REG.findall(first)]
    reads = {int(x) for x in FLOAT_REG.findall(others)}
    return (reads | set(found), set()) if mn.startswith("st") else (reads, set(found))


def access(text: str) -> tuple[set[int], set[int]]:
    """(the registers an instruction reads, those it writes), from the
    listing's text; the branches and calls are read by `flow`."""
    body = (text or "").split("#")[0].strip()
    mn, _, rest = body.partition(" ")
    ops = [o.strip() for o in rest.split(",")] if rest.strip() else []
    if mn == "sc":                                      # the system reads them
        return set(ARGS), {3}
    if not ops or mn.startswith("b"):
        return set(), set()
    if mn.startswith(READ_ONLY):
        reads = set(registers(rest))
        writes = set()
        if mn.startswith("st") and (mn.endswith("u") or mn.endswith("ux")):
            writes = set(registers(ops[-1])[-1:])        # the update of the base
        return reads, writes
    writes = set(registers(ops[0])[:1])
    reads = set()
    for o in ops[1:]:
        reads |= set(registers(o))
    if mn.startswith(READ_WRITE):
        reads |= writes
    if mn.startswith("l") and (mn.endswith("u") or mn.endswith("ux")):
        writes |= set(registers(ops[-1])[-1:])
    return reads, writes


def branch_target(word: int, at: int) -> int:
    if word >> 26 == 18:
        d = word & 0x03FFFFFC
        return at + (d - 0x04000000 if d & 0x02000000 else d)
    d = word & 0xFFFC
    return at + (d - 0x10000 if d & 0x8000 else d)


def jump_table(rows: list, at: int) -> list[int]:
    """The rows a `switch` jumps to from its `bctr` at row `at`: the
    compiler puts the table after it, the offset of each case from the
    table's start, up to the first case; [] when no table is there."""
    first = at + 1
    out: list[int] = []
    j = first
    while j < len(rows) and j < min(out, default=len(rows)):
        word = rows[j][0]
        offset = word - (1 << 32) if word >= 0xFFFF0000 else word
        row = first + offset // 4
        if offset & 3 or abs(offset) >> 26 or not 0 <= row < len(rows) or first <= row <= j:
            break
        out.append(row)
        j += 1
    return sorted(set(out))


def flow(rows: list, address: int):
    """For each instruction, (its successors in the routine, the routine it
    calls or jumps to outside, whether the volatile registers are the
    callee's after it); None when a branch goes through the count register
    to an address the code does not give."""
    end = address + 4 * len(rows)
    out = []
    for i, (word, _text) in enumerate(rows):
        at = address + 4 * i
        op = word >> 26
        nxt = [i + 1] if i + 1 < len(rows) else []
        if op == 18:                                    # b, bl
            t = branch_target(word, at)
            if word & 1:
                out.append((nxt, t, True))
            elif address <= t < end:
                out.append(([(t - address) // 4], None, False))
            else:
                out.append(([], t, True))               # a tail call
        elif op == 16:                                  # bc
            t = branch_target(word, at)
            if word & 1:
                out.append((nxt, t, True))
            elif address <= t < end:
                out.append((nxt + [(t - address) // 4], None, False))
            else:
                out.append((nxt, t, False))             # a tail call on one path
        elif op == 19 and (word >> 1) & 0x3FF == 16:    # bclr
            always = (word >> 21) & 0x14 == 0x14
            out.append(([] if always else nxt, None, False))
        elif op == 19 and (word >> 1) & 0x3FF == 528:   # bcctr
            if word & 1:
                out.append((nxt, -1, True))             # a call through a pointer
            else:
                cases = jump_table(rows, i)
                if not cases:
                    return None
                out.append((cases, None, False))
        else:
            out.append((nxt, None, False))
    return out


def local_reads(rows: list, address: int, floats: bool = False):
    """(the argument registers the routine reads before writing them, and
    for each call, (its target, the argument registers not yet written));
    with `floats`, of the floating point ones."""
    args, volatile, reader = (FLOAT_ARGS, FLOAT_VOLATILE, float_access) if floats \
        else (ARGS, VOLATILE, access)
    edges = flow(rows, address)
    if edges is None:
        return None
    n = len(rows)
    written: list[frozenset | None] = [None] * n
    written[0] = frozenset()
    work = [0]
    reads, calls = set(), {}
    while work:
        i = work.pop()
        have = written[i]
        succ, callee, clobbers = edges[i]
        r, w = reader(rows[i][1])
        reads |= {x for x in r if x in args and x not in have}
        if callee is not None:
            calls[i] = (callee, frozenset(a for a in args if a not in have))
        after = have | (volatile if clobbers else w)
        for j in succ:
            new = after if written[j] is None else written[j] & after
            if new != written[j]:
                written[j] = new
                work.append(j)
    return reads, list(calls.values())


def named(rows: list) -> int:
    """How many arguments a variadic routine names: it saves the others,
    up to r10, in their places in its caller's parameter area, past its
    own frame; 8 for a routine that saves none."""
    frame, saved = 0, set()
    for _word, text in rows:
        found = SAVE.match(text or "")
        if found and found.group(1) == "stdu":
            frame = -int(found.group(3))
        elif found and int(found.group(3)) == frame + HOME + 8 * (int(found.group(2)) - 3):
            saved.add(int(found.group(2)))
        elif (text or "").startswith("b"):
            break
    first = min((r for r in ARGS if all(x in saved for x in range(r, 11))), default=11)
    return first - 3


WORD_COPY = re.compile(r"(?:mr (r\d+),(r\d+)|(?:rldicl|rotldi|clrldi) (r\d+),(r\d+),32(?:,32)?)$")
WORD_STORE = re.compile(r"(stw|std) (r\d+),(-?\d+)\(r1\)$")
FLOAT_LOAD = re.compile(r"lfs f\d+,(-?\d+)\(r1\)$")


def struct_words(rows: list) -> set[int]:
    """The positions, from 0, of the structures of four floats the routine
    takes by value, of those whose floats it reads before its first call:
    the caller hands such a structure over in two registers, the first at
    an even position (16 bytes aligned on 16), and the code moves its
    words to the float registers through a slot of the stack below its
    frame's saves, never the registers' places in its caller's frame."""
    held = {"r%d" % (r): r - 3 for r in ARGS}
    slots: dict[int, int | None] = {}
    frame, found = 0, set()
    for _word, text in rows:
        text = (text or "").split("#")[0].strip()
        if text.startswith(("bl ", "bctrl", "b ", "blr")):
            break
        if text.startswith("stdu r1,"):
            frame = -int(text[8:text.index("(")])
        store, load, copy = (x.match(text) for x in (WORD_STORE, FLOAT_LOAD, WORD_COPY))
        if store:
            kind, r, at = store.group(1), store.group(2), int(store.group(3))
            if kind == "stw":
                slots[at] = held.get(r) if at < frame + HOME else None
            else:
                slots[at] = slots[at + 4] = None
        elif load:
            i = slots.get(int(load.group(1)))
            if i is not None:
                found.add(i - i % 2)
        elif copy:
            to, source = copy.group(1) or copy.group(3), copy.group(2) or copy.group(4)
            i = held.get(source)
            held.pop(to, None)
            if i is not None:
                held[to] = i
        else:
            for r in access(text)[1]:
                held.pop("r%d" % r, None)
    return found


def resolve(elf, target: int) -> int:
    """Through a TOC-adjusting stub - `std r2,40(r1)`, the new base, a
    branch - to the routine it reaches."""
    try:
        b = elf.read_vaddr(target, 16)
    except Exception:
        return target
    if b[:4] == b"\xf8\x41\x00\x28" and b[12] >> 2 == 18:
        return branch_target(int.from_bytes(b[12:16], "big"), target + 12)
    return target


def measure(listing: dict, elf=None, floats: bool = False) -> tuple[dict, dict]:
    """(each routine's arity, the positions of the arguments its code
    reads), by its address: the registers it reads, and those it hands
    unchanged to a routine that reads them, to a fixed point; with
    `floats`, of the floating point ones."""
    first = FLOAT_ARGS[0] if floats else ARGS[0]
    local = {}
    for k, rows in listing.items():
        a = int(k, 16)
        got = local_reads(rows, a, floats)
        if got is not None:
            local[a] = got
    reads = {a: {x - first for x in r} for a, (r, _c) in local.items()}
    count = {a: max(r, default=-1) + 1 for a, r in reads.items()}
    # a caller of a variadic routine hands it its named arguments; past
    # them, a register the caller did not write is no argument of its own
    most = {} if floats else {int(k, 16): named(rows) for k, rows in listing.items() if rows}
    # A stub has one destination in this ELF, however many routines call it.
    resolved = {}
    if elf is not None:
        dests = {t for _, calls in local.values() for t, _ in calls if t >= 0}
        resolved = {t: resolve(elf, t) for t in dests}
    targets = {a: [(resolved.get(t, t), {x - first for x in free}) for t, free in calls]
               for a, (_, calls) in local.items()}
    changed = True
    while changed:
        changed = False
        for a, calls in targets.items():
            n, mine = count[a], len(reads[a])
            for t, free in calls:
                limit = most.get(t, len(FLOAT_ARGS))
                n = max([n] + [i + 1 for i in free if i < min(count.get(t, 0), limit)])
                reads[a] |= {i for i in free & reads.get(t, set()) if i < limit}
            if n != count[a] or len(reads[a]) != mine:
                count[a], changed = n, True
    return count, reads


def arities(listing: dict, elf=None) -> dict[int, int]:
    """Each routine's number of integer arguments, by its address."""
    return measure(listing, elf)[0]


def float_arities(listing: dict, elf=None) -> dict[int, int]:
    """Each routine's number of floating point arguments, by its address."""
    return measure(listing, elf, True)[0]


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("listing", help="the listing: {address: [(word, text), ...]}")
    parser.add_argument("addresses", nargs="*", help="routines to print (default: the counts)")
    parser.add_argument("--disc", help="the executable, to follow the TOC-adjusting stubs")
    args = parser.parse_args(argv)
    with open(args.listing, encoding="utf-8") as handle:
        listing = json.load(handle)
    elf = None
    if args.disc:
        from ppu_elf import PpuElf
        with open(args.disc, "rb") as handle:
            elf = PpuElf(handle.read(), "disc")
    found = arities(listing, elf)
    if not args.addresses:
        counts = collections.Counter(found.values())
        print("%d routines measured, %d not" % (len(found), len(listing) - len(found)))
        for n in sorted(counts):
            print("  %s: %d" % ("all eight" if n == 8 else n, counts[n]))
    for x in args.addresses:
        print("0x%X: %s" % (int(x, 16), found.get(int(x, 16), "not measured")))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
