#!/usr/bin/env python3
"""Which routines return a value, read from the whole program.

A caller that ignores a call's result shows nothing of the routine's type,
but the compiler does not schedule the two alike: a call that sets r3 and
one that sets nothing give the same instructions in another order.  The
type is the routine's, so the rest of the program tells it:

* a caller reads r3 (f1 for a floating point value) after the call, before
  it writes it, or hands it on unwritten to a routine that reads it;
* the routine writes r3 (f1) and no instruction reads it before the return,
  on any path: the compiler removes a write nobody reads, so this one is
  the value it returns;
* the routine calls nothing, copies its first argument out of r3 to work
  on the copy, and never writes r3: it keeps the argument there to return
  it, as `memset` does.

A routine that only leaves in r3 what a routine it calls returned is not
decided here, nor one whose last write another instruction reads too.
`with_returns` writes the lifter's variants with these types; the ones
that say `void` stay, for a caller may not see the routine's type.

    python tools/ppu_returns.py <listing.json> [--disc <elf>] [<address hex>...]
"""
from __future__ import annotations

import argparse
import collections
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import ppu_arity  # noqa: E402

INTEGER, FLOAT = "r3", "f1"
# a copy of the first argument, whole or as the address it is
COPY = re.compile(r"(?:mr r\d+,r3|clrldi r\d+,r3,32|rldicl r\d+,r3,0,32)(?!\S)")
IGNORED = re.compile(r"^extern void (\{callee:([0-9A-F]+)\})\(", re.M)


def states(rows: list, address: int):
    """For each instruction, (its successors, the routine it calls or jumps
    to outside, whether it returns, what it reads and writes of r3 and f1);
    None when the code's flow is not read."""
    edges = ppu_arity.flow(rows, address)
    if edges is None:
        return None
    out = []
    for (word, text), (succ, callee, _clobbers) in zip(rows, edges):
        returns = word >> 26 == 19 and (word >> 1) & 0x3FF == 16
        r, w = ppu_arity.access(text)
        fr, fw = ppu_arity.float_access(text)
        reads = ({INTEGER} if 3 in r else set()) | ({FLOAT} if 1 in fr else set())
        writes = ({INTEGER} if 3 in w else set()) | ({FLOAT} if 1 in fw else set())
        out.append((succ, callee, returns, reads, writes))
    return out


def fate(table: list, start: list, register: str, taken) -> set[str]:
    """What becomes of the value `register` holds at the rows `start`: read,
    returned, lost, over all the paths; `taken(callee, register)` says
    whether a routine reads it."""
    found, seen, work = set(), set(start), list(start)
    if not start:
        found.add("lost")
    while work:
        succ, callee, returns, reads, writes = table[work.pop()]
        if register in reads or callee is not None and taken(callee, register):
            found.add("read")
            continue
        if returns:
            found.add("returned")
        if callee is not None or register in writes:
            found.add("lost")
            continue
        for j in succ:
            if j not in seen:
                seen.add(j)
                work.append(j)
    return found


def kept(rows: list, table: list) -> bool:
    """Whether the routine keeps its first argument in r3 to its return."""
    return not any(callee is not None or INTEGER in writes
                   for _succ, callee, _returns, _reads, writes in table) \
        and any(COPY.match(text or "") for _word, text in rows)


def measure(listing: dict, elf=None, positions: dict | None = None,
            floats: dict | None = None) -> dict[int, tuple[str, str]]:
    """{routine: (the register it returns its value in, how it is known:
    "caller", "code" or "kept")}; `positions` and `floats` are the
    arguments each routine reads (`ppu_arity.measure`)."""
    if positions is None:
        positions = ppu_arity.measure(listing, elf)[1]
    if floats is None:
        floats = ppu_arity.measure(listing, elf, True)[1]
    resolved: dict[int, int] = {}

    def routine(target: int) -> int:
        if elf is None:
            return target
        if target not in resolved:
            resolved[target] = ppu_arity.resolve(elf, target)
        return resolved[target]

    def taken(callee: int, register: str) -> bool:
        reads = (positions if register == INTEGER else floats).get(routine(callee), ())
        return 0 in reads

    def any_call(_callee: int, _register: str) -> bool:
        """For the routine's own write: a call may read it."""
        return True

    callers, code = collections.defaultdict(set), collections.defaultdict(set)
    out = {}
    for k, rows in listing.items():
        address = int(k, 16)
        table = states(rows, address)
        if table is None:
            continue
        if kept(rows, table):
            out[address] = (INTEGER, "kept")
        for i, (succ, callee, _returns, _reads, writes) in enumerate(table):
            if callee is not None:
                if callee >= 0 and succ:
                    for register in (INTEGER, FLOAT):
                        if "read" in fate(table, succ, register, taken):
                            callers[routine(callee)].add(register)
                continue
            for register in writes:
                if fate(table, succ, register, any_call) == {"returned"}:
                    code[address].add(register)
    for how, found in (("code", code), ("caller", callers)):
        for a, registers in found.items():
            out[a] = (INTEGER if INTEGER in registers else FLOAT, how)
    return out


def type_of(register: str, how: str) -> str:
    """The C type an ignored result is given: any integer gives the same
    code, and the routine that keeps its first argument has its address."""
    return "char *" if how == "kept" else "float " if register == FLOAT else "int "


def with_returns(found: list, returns=None) -> list:
    """The variants `(name, flags, code)`, then those that ignore the result
    of a routine that returns one, with the type of its value;
    `returns(address)` gives what `measure` found of the routine, or None;
    without it, the variants as they are."""
    if returns is None:
        return found
    out, seen = list(found), {(flags, code) for _name, flags, code in found}

    def typed(m) -> str:
        known = returns(int(m.group(2), 16))
        return "extern %s%s(" % (type_of(*known), m.group(1)) if known else m.group(0)

    for name, flags, code in found:
        new = IGNORED.sub(typed, code)
        if (flags, new) not in seen:
            seen.add((flags, new))
            out.append((name + "|returns", flags, new))
    return out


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
    found = measure(listing, elf)
    if not args.addresses:
        print("%d routines, %d return a value" % (len(listing), len(found)))
        for (register, how), n in sorted(collections.Counter(found.values()).items()):
            print("  %s, from %s: %d" % (register, how, n))
    for x in args.addresses:
        print("0x%X: %s" % (int(x, 16), found.get(int(x, 16), "not known to return a value")))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
