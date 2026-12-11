#!/usr/bin/env python3
"""A routine's arity, read from its own code.

The PPU passes the first eight integer arguments in r3 to r10 (docs/ABI.md).
A routine's arity is measured from the registers of that range its code
reads before writing them, on some path from its entry, and from those it
hands unchanged to a routine it calls that reads them: the highest of
them, counted from r3, is the number of its arguments.  A call through a
pointer hands nothing measured on; a routine that saves all eight
registers (a variadic one) has eight.

The lifter reads a caller's registers r3 to r10 at a call: those the
caller wrote are its candidates for the arguments, and a temporary the
caller left in one of them is not one.  The callee's arity, measured
here, tells them apart (`ppu_lift.Target.arity`).

    python tools/ppu_arity.py <listing.json> [--disc <elf>] [<address hex>...]
"""
from __future__ import annotations

import argparse
import collections
import json
import re
import sys

ARGS = tuple(range(3, 11))
VOLATILE = frozenset(range(0, 13))
REG = re.compile(r"(?<![\w.])r(\d+)\b")
# the mnemonics that write no register of their first operand
READ_ONLY = ("st", "cmp", "tw", "td", "mtctr", "mtlr", "mtcrf", "mtocrf", "mtspr",
             "dcb", "icbi", "sync", "lwsync", "isync", "eieio", "mtxer")
# the mnemonics that also read the register they write
READ_WRITE = ("rlwimi", "rldimi", "insrwi", "insrdi", "inslwi")


def registers(text: str) -> list[int]:
    return [int(x) for x in REG.findall(text)]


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


def flow(rows: list, address: int):
    """For each instruction, (its successors in the routine, the routine it
    calls or jumps to outside, whether the volatile registers are the
    callee's after it); None when a branch goes through the count register
    to an address the code does not give (a jump table)."""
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
                return None
        else:
            out.append((nxt, None, False))
    return out


def local_reads(rows: list, address: int):
    """(the argument registers the routine reads before writing them, and
    for each call, (its target, the argument registers not yet written))."""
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
        r, w = access(rows[i][1])
        reads |= {x for x in r if x in ARGS and x not in have}
        if callee is not None:
            calls[i] = (callee, frozenset(a for a in ARGS if a not in have))
        after = have | (VOLATILE if clobbers else w)
        for j in succ:
            new = after if written[j] is None else written[j] & after
            if new != written[j]:
                written[j] = new
                work.append(j)
    return reads, list(calls.values())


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


def arities(listing: dict, elf=None) -> dict[int, int]:
    """Each routine's arity, by its address: the registers it reads, and
    those it hands unchanged to a routine that reads them, to a fixed point."""
    local = {}
    for k, rows in listing.items():
        a = int(k, 16)
        got = local_reads(rows, a)
        if got is not None:
            local[a] = got
    count = {a: max((x - 2 for x in r), default=0) for a, (r, _c) in local.items()}
    # A stub has one destination in this ELF, however many routines call it.
    resolved = {}
    if elf is not None:
        dests = {t for _, calls in local.values() for t, _ in calls if t >= 0}
        resolved = {t: resolve(elf, t) for t in dests}
    targets = {a: [(resolved.get(t, t), free) for t, free in calls]
               for a, (_, calls) in local.items()}
    changed = True
    while changed:
        changed = False
        for a, calls in targets.items():
            n = count[a]
            for t, free in calls:
                for i in range(count.get(t, 0)):
                    if 3 + i in free:
                        n = max(n, i + 1)
            if n != count[a]:
                count[a], changed = n, True
    return count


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
