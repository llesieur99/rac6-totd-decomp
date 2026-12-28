"""The lifter for functions with branches: if, if-else, early returns and
loops.

A function this module takes has no indirect call and a few conditional
branches.  It is cut into basic blocks; each path from the entry to a
return is a straight line, which `ppu_lift.lift` follows like any other,
with a row that says which way each branch goes on that path (`?br`).
The blocks are then put back together as structured C: a conditional
branch becomes an `if`, its two sides run to the block both reach - the
immediate post-dominator - or to a return, and the code after the join
follows the `if`.

A branch back is a loop only when it closes a cycle: the compiler puts
a rare side after the return and jumps back from it to the join, and
that is still an `if`.  A loop (`Loop`) is lifted apart.  The rest of
the function sees it as one block, a row `?loop`, after which the
registers the loop writes hold its variables; the paths of its body
start from the registers as they reach it, with a variable in each
register the loop writes (`V`).  The registers a round reads from the
round before, or the code after the loop reads, are the loop's
variables: each starts from one value and a round leaves one value in
it.  The loop's test is read on the variables as a round leaves them,
or as they are at the top of the round; a branch on the count register
(`bdnz`) is a count, whose bound the code before the loop computes.
The body is put together like a function, its ends being the next
round (LATCH) and the way out (BREAK, a `break`).  Nested loops, a loop
entered in the middle and a way out of a loop that meets the code after
it elsewhere than at a return make the module give up.

A block is written once, so it must say the same thing on every path
that reaches it.  Where the paths that meet at a block disagree on a
value it reads (a phi), the block reads a variable instead, which each
path sets in the last block before where no other path would keep its
own value - the variable a source sets on each side of an `if` and
reads after it (`Function.merge`).  A path
that comes from a loop sets it after the loop; the loop's own
variables must still start from one value on every path that reaches
the loop.  Anything else the lifter does not know makes the module give
up.

The variants are those of the straight-line lifter - the return, the
arities of the calls, which loads get a local - and those of the
branches: which side of each `if` comes first, and whether a side that
returns is written as an early return.  Where both sides of an `if` end
with the same statements, the compiler may have copied one block to
the end of each (a small block before a return is copied rather than
jumped to): a variant writes those statements once, after the `if`
(`hoisted`), and comes before the one that writes them twice.  Where
one side of an `if` holds when a parameter equals a constant and the
other holds only a test that the parameter equals another constant, the
two tests are written one after the other (`sequential`): the compiler
jumps past the second when the first held, and lays the blocks out as
the source's order says.  They
are screened against the retail bytes like the straight-line ones
(`ppu_screen.py`).

    python ppu_branch.py <eboot.elf> <disassembly.json> <address> [...]

prints the first variants of each function.
"""
from __future__ import annotations

import argparse
import collections
import functools
import copy
import itertools
import json
import math
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import ppu_arity  # noqa: E402
import ppu_blocks  # noqa: E402
import ppu_inline  # noqa: E402
import ppu_handles  # noqa: E402
import ppu_lift  # noqa: E402
import ppu_records  # noqa: E402
import ppu_copies  # noqa: E402
import ppu_cxx  # noqa: E402
import ppu_entries  # noqa: E402
import ppu_returns  # noqa: E402
import ppu_second  # noqa: E402
import ppu_signed  # noqa: E402
import ppu_signs  # noqa: E402
import ppu_switch  # noqa: E402
import ppu_tables  # noqa: E402
import ppu_zeros  # noqa: E402
from ppu_lift import Node, Unknown  # noqa: E402
from ppu_elf import PpuElf  # noqa: E402

BLR_WORD = 0x4E800020
# the paths followed through a function, or through a loop's body: a
# function of 32 is lifted in a few milliseconds, its variants written in
# seconds to a minute
MAX_PATHS = 128
MAX_TABLE_PATHS = 200   # of a function with a jump table: one path a case at least
MAX_VARIANTS = 400
MAX_BLOCKS = 200
# the plans a function renders before it gives up when none gives a
# source: over 216 functions of the disc that give one, the first came
# by the 137th plan, while the 24 that give none took 88% of the time,
# up to 663,552 plans each
MAX_BARREN = 2000
# a form is made of the text alone, and the readings of one function write
# many texts again: each is made once
TEXTS = functools.lru_cache(maxsize=1 << 14)
BITS = ("lt", "gt", "eq", "so")
# the relation a path's condition gives, by bit and value, and its negation
RELATIONS = {("lt", True): "<", ("lt", False): ">=", ("gt", True): ">", ("gt", False): "<=",
             ("eq", True): "==", ("eq", False): "!=",
             # a float compare whose equal bit a `cror` widened (ppu_lift.lift)
             ("le", True): "<=", ("ge", True): ">="}


# ---------------------------------------------------------------- the blocks
def has_branch(rows: list) -> bool:
    """Whether the code has a conditional branch or a conditional return,
    other than those of a conversion (ppu_lift.long_conversions)."""
    for w, _t in ppu_lift.long_conversions(rows):
        op = w >> 26
        if op == 16:
            return True
        if op == 19 and (w >> 1) & 0x3FF in (16, 528) and (w >> 21) & 0x14 != 0x14:
            return True
    return False


def section_padding(rows: list, address: int, flags: str) -> int:
    """The bytes of padding the assembler adds after the function, alone in
    its section.  At -O2 the compiler aligns on eight bytes a label only a
    branch reaches - one after a return or a jump, alignment `nop`s aside -
    and a label a branch goes back to, the head of a loop (`.p2align 3`);
    the section's alignment is then eight, and its size is rounded to it
    with a `nop`."""
    if "-O2" not in flags.split():
        return 0
    targets = set()
    for i, (w, _t) in enumerate(rows):
        try:
            info = branch_info(w, address + 4 * i)
        except Unknown:
            continue
        if info and info[0] in ("cond", "goto", "ctr"):
            if info[1] <= address + 4 * i and info[1] >= address:
                return -4 * len(rows) % 8    # a branch back
            targets.add(info[1])
    targets |= {address + 4 * k for k in ppu_tables.reached(rows)}
    for i in range(1, len(rows)):
        if address + 4 * i not in targets:
            continue
        j = i - 1
        while j > 0 and rows[j][0] == ppu_lift.NOP_WORD:
            j -= 1
        w = rows[j][0]
        if w == BLR_WORD or (w & 0xFC000003) == 0x48000000:
            return -4 * len(rows) % 8
    return 0


def branch_info(word: int, at: int):
    """What a branch word does: ("cond", target, cr, bit, value) for a
    conditional branch taken when the bit has that value, ("ctr", target)
    for a `bdnz`, ("condret", cr, bit, value) for a conditional return,
    ("goto", target), ("tail", target), ("ret",), or None for an
    instruction that does not branch.  Raises Unknown for another branch on
    the count register, and for a branch through it."""
    op = word >> 26
    if op == 16:
        bo, bi = (word >> 21) & 31, (word >> 16) & 31
        if word & 3:
            raise Unknown("absolute or linking conditional branch")
        target = at + ((word & 0xFFFC) ^ 0x8000) - 0x8000
        if bo & 0x14 == 0x10:
            # The CR is ignored. The prediction hint does not affect the
            # result; BO[3] selects zero or nonzero after the decrement.
            return ("ctrz" if bo & 2 else "ctr", target)
        return ("cond", target) + condition(bo, bi)
    if op == 18:
        if word & 2:
            raise Unknown("absolute branch")
        if word & 1:
            return None                       # a call
        return ("goto", ppu_lift.branch_target(word, at))
    if op == 19:
        xo = (word >> 1) & 0x3FF
        if xo == 528:
            if word == 0x4E800421:
                return None                   # bctrl: a call through a pointer
            raise Unknown("indirect branch")
        if xo == 16:
            bo, bi = (word >> 21) & 31, (word >> 16) & 31
            if word & 1:
                raise Unknown("linking return")
            if bo & 0x14 == 0x14:
                return ("ret",)
            return ("condret",) + condition(bo, bi)
    return None


def condition(bo: int, bi: int) -> tuple[str, str, bool]:
    """(cr field, bit, value) of a conditional branch's test."""
    if not bo & 0x04:
        raise Unknown("branch on the count register")
    if bo & 0x10:
        raise Unknown("branch that ignores the condition")
    return "cr%d" % (bi // 4), BITS[bi % 4], bool(bo & 0x08)


class Block:
    __slots__ = ("start", "end", "rows", "term", "succ")

    def __init__(self, start, end, rows, term, succ):
        self.start, self.end, self.rows, self.term, self.succ = start, end, rows, term, succ


EXIT = -1
ANY = ("any",)          # a way: one of the terms (block, sense) holds
# the ends of a loop's body: the next round (LATCH) and the way out of the
# loop (BREAK); ROOT is where every end meets
LATCH, BREAK, ROOT = -2, -3, -4
# the way every path of a function with loops takes, out of its loops:
# a return block a loop shares with the code after it tells its paths apart
OUTER = -5


def blocks(rows: list, address: int, loops: bool = False) -> dict[int, Block]:
    """The basic blocks of the function, by their start; `succ` is the
    list of successors (EXIT for a return), the fall-through first.
    Raises Unknown for a loop, unless `loops`."""
    end = address + 4 * len(rows)
    info = [branch_info(w, address + 4 * k) for k, (w, _t) in enumerate(rows)]
    leaders = {address}
    for k, b in enumerate(info):
        at = address + 4 * k
        if b is None:
            continue
        if b[0] in ("cond", "goto", "ctr", "ctrz"):
            target = b[1]
            if not address <= target < end:
                if b[0] != "goto":
                    raise Unknown("branch out of the function")
                info[k] = ("tail", target)      # a jump to another function
            else:
                leaders.add(target)
        leaders.add(at + 4)
    out = {}
    starts = sorted(a for a in leaders if a < end)
    for i, s in enumerate(starts):
        e = starts[i + 1] if i + 1 < len(starts) else end
        k0, k1 = (s - address) // 4, (e - address) // 4
        last = info[k1 - 1]
        if last is None:
            term, succ = ("fall",), [e if e < end else EXIT]
        elif last[0] in ("cond", "ctr"):
            term, succ = last, [e, last[1]]
        elif last[0] == "ctrz":
            # The loop analysis uses successor one for a nonzero count.
            term, succ = ("ctr", e), [last[1], e]
        elif last[0] == "condret":
            term, succ = last, [e, EXIT]
        elif last[0] == "goto":
            term, succ = last, [last[1]]
        else:                                  # ret, tail
            term, succ = last, [EXIT]
        for k in range(k0, k1 - 1):
            if info[k] is not None:
                raise Unknown("branch inside a block")
        if last is None and e < end and k1 - k0 == 1 and rows[k0][1].strip() == "nop":
            term = ("goto", e)          # a place kept for the alignment of what follows
        out[s] = Block(s, e, list(range(k0, k1)), term, succ)
    if not loops:
        acyclic(out, address)
    return out


def shared_tails(bl: dict[int, Block], rows: list, address: int) -> bool:
    """The return blocks that end with the same rows - the epilogue, a
    conversion of the returned value, then `blr` -, made one: the
    compiler copies the return the paths would meet at to the end of
    each.  The first copy stays, cut where its rows start to be the same
    as the others'; the other blocks run on into it.  Whether there was
    a copy."""
    def text(k):
        return rows[k][1].split("#")[0].strip()

    groups: dict = {}
    for b in sorted(bl):
        rs = bl[b].rows
        if bl[b].term[0] == "ret" and len(rs) >= 2:
            groups.setdefault((text(rs[-2]), text(rs[-1])), []).append(b)
    changed = False
    for g in groups.values():
        if len(g) < 2:
            continue
        n = 2
        while all(len(bl[b].rows) > n for b in g) \
                and len({text(bl[b].rows[-1 - n]) for b in g}) == 1:
            n += 1
        first = bl[g[0]]
        at = address + 4 * first.rows[-n]
        if len(first.rows) > n:
            bl[g[0]] = Block(first.start, at, first.rows[:-n], ("fall",), [at])
            bl[at] = Block(at, first.end, first.rows[-n:], first.term, [EXIT])
        for b in g[1:]:
            blk = bl[b]
            if len(blk.rows) > n:
                bl[b] = Block(blk.start, address + 4 * blk.rows[-n], blk.rows[:-n], ("fall",),
                              [at])
                continue
            del bl[b]
            for p, pb in list(bl.items()):
                if b in pb.succ:
                    term = pb.term
                    if term[0] in ("cond", "goto", "ctr") and term[1] == b:
                        term = (term[0], at) + term[2:]
                    bl[p] = Block(pb.start, pb.end, pb.rows, term,
                                  [at if x == b else x for x in pb.succ])
        changed = True
    return changed


def acyclic(bl: dict[int, Block], start: int) -> None:
    """Raises Unknown when a path from `start` comes back to a block it has
    been through: a loop.  A branch backwards is not one by itself: the
    compiler puts a block that ends with a return or a jump out of the
    way, after the code that falls through."""
    state = {}

    def visit(b):
        state[b] = "open"
        for s in bl[b].succ:
            if s == EXIT:
                continue
            if state.get(s) == "open":
                raise Unknown("loop")
            if s not in state:
                visit(s)
        state[b] = "done"
    visit(start)


def reachable(bl: dict[int, Block], start: int) -> list[int]:
    seen, todo = [], [start]
    while todo:
        b = todo.pop()
        if b == EXIT or b in seen:
            continue
        seen.append(b)
        todo += bl[b].succ
    return sorted(seen)


def postdominators(bl: dict[int, Block], live: list[int],
                   sinks: tuple = (EXIT,)) -> dict[int, int]:
    """The immediate post-dominator of each block (EXIT when the paths
    only meet at the end); `sinks` are the ends of the code, which meet
    nowhere when there are more than one."""
    tops = set(sinks) | ({ROOT} if len(sinks) > 1 else set())
    every = set(live) | tops
    pdom = {b: set(every) for b in live}
    for t in tops:
        pdom[t] = {t} | ({ROOT} if len(sinks) > 1 else set())
    pdom[ROOT] = {ROOT}
    changed = True
    while changed:                      # a block may branch backwards
        changed = False
        for b in live:
            new = {b} | set.intersection(*[pdom[s] for s in bl[b].succ])
            if new != pdom[b]:
                pdom[b], changed = new, True
    ipdom = {}
    for b in live:
        others = pdom[b] - {b}
        # the closest: the one every other post-dominator post-dominates
        ipdom[b] = max(others, key=lambda x: len(pdom[x]))
        if ipdom[b] == ROOT:
            ipdom[b] = EXIT
    return ipdom


def preds_of(bl: dict[int, Block], live) -> dict[int, list[int]]:
    preds = {b: [] for b in live}
    for b in live:
        for s in bl[b].succ:
            if s in preds:
                preds[s].append(b)
    return preds


# ---------------------------------------------------------------- the loops
class Loop:
    """A loop: the block a round starts with (`header`), the blocks that
    go back to it (`latches`, {block: the side of its branch that goes
    back, or None when it always does}), the blocks of its body, the block
    after it (`exit`), and the blocks out of it that only lead to a return
    (`region`).  Its test is at the end of the round, in each latch
    ("cond", or a count: "ctr"), or at the top, in the header ("top",
    `top` being the side of the header's branch that runs a round); a loop
    with none of these is `free`: `for (;;)`, left where the code does.  The
    lifting adds the variables it carries from one round to the next
    (register -> variable), the value each starts from and the value a
    round leaves in it, and its test: a condition under which another
    round runs, on the variables as a round leaves them (as they are at
    the top for "top"), or a count."""

    def __init__(self, n, header, latches, body, exit_, region, top=None):
        self.n, self.header, self.latches, self.body = n, header, latches, body
        self.exit, self.region, self.top = exit_, region, top
        self.free = False           # no test of its own: `for (;;)`
        self.broken = False         # a way out runs into the code after the loop
        self.kind = None
        self.vids: dict = {}          # every register the loop writes -> a variable
        self.written: set = set()
        self.carried: dict = {}       # the registers it carries -> their variable
        self.init: dict = {}          # variable -> the value it starts from
        self.update: dict = {}        # variable -> the value a round leaves in it
        self.cond = None              # ("cond", CMP, bit, value): another round
        self.test_before_update = False
        self.test_calls: list = []    # the calls a test at the top makes, by number
        self.count = None             # (bound, unsigned) of a counted loop
        self.counter = None           # the variable that counts its rounds (`by_index`)
        self.parent = None            # the loop around it
        self.apart = self.reckon = False    # (`guards`)
        self.early: set = set()       # the reads a round makes before one of its stores
        self.blocks = self.ipdom = self.preds = None


def past(bl: dict[int, Block], b: int) -> int:
    """The block b goes to through blocks that only jump."""
    seen = set()
    while b != EXIT and b not in seen and bl[b].term[0] == "goto" and len(bl[b].rows) == 1:
        seen.add(b)
        b = bl[b].succ[0]
    return b


def onward(bl: dict[int, Block], start: int, around: set) -> set:
    """The blocks the code reaches from `start`, up to the headers of the
    loops `around` it."""
    seen, todo = set(), [start]
    while todo:
        b = todo.pop()
        if b == EXIT or b in seen:
            continue
        seen.add(b)
        if b not in around:
            todo += bl[b].succ
    return seen


def after_all(bl: dict[int, Block], outs: list[int], around: set) -> int:
    """The block after a loop the code leaves to each of `outs`: where they
    all come first, the last of them when they come nowhere together.  In
    a loop around it, those that go round again say it: the others leave
    both."""
    reached = [onward(bl, x, around) for x in outs]
    again = [x for x in reached if x & around]
    common = set.intersection(*(again or reached))
    firsts = [c for c in sorted(common)
              if not any(c != d and c in onward(bl, d, around) for d in common)]
    return firsts[0] if firsts else outs[-1]


def back_edges(bl: dict[int, Block], start: int) -> list[tuple[int, int]]:
    """The branches back, (from, to), of the code that starts at `start`."""
    back, state = [], {}

    def visit(b):
        state[b] = "open"
        for s in bl[b].succ:
            if s == EXIT:
                continue
            if state.get(s) == "open":
                back.append((b, s))
            elif s not in state:
                visit(s)
        state[b] = "done"
    visit(start)
    return back


def find_loops(bl: dict[int, Block], start: int, unguarded=()) -> tuple[list[Loop], dict, int]:
    """(the loops of the function, by their header, {the block of the way
    around a loop: (the loop, the block that tests, the side of its branch
    that runs the loop, the blocks from there to the loop)}, the block the
    code starts with).

    Each loop is one block of the code around it, two bytes after its
    header - no block of the code starts there -, which goes to the block
    after the loop: the innermost loops are found first, and `bl` changes
    so.  The way around a loop, a byte after its header, is the side of a
    test before the loop that leaves the variables where they start
    (`Function.build`), but for the headers `unguarded`.  Raises Unknown
    for a loop entered in the middle, or left for the middle of one around
    it."""
    loops, skips, entry = [], {}, start
    while True:
        back = back_edges(bl, entry)
        if not back:
            break
        live = reachable(bl, entry)
        preds = preds_of(bl, live)
        heads: dict[int, list] = {}
        for latch, header in back:
            heads.setdefault(header, []).append(latch)
        bodies = {}
        for header, latches in heads.items():
            body, todo = {header}, list(latches)
            while todo:
                b = todo.pop()
                if b not in body:
                    body.add(b)
                    todo += preds[b]
            bodies[header] = body
        inner = [h for h in heads if not any(x != h and x in bodies[h] for x in heads)]
        if not inner:
            raise Unknown("nested loops")
        header = inner[0]
        around = {h for h in heads if h != header and header in bodies[h]}
        loop = one_loop(bl, header, sorted(heads[header]), bodies[header], preds, around,
                        header == entry)
        within = set(loop.body)         # with the blocks of the loops in it
        for x in reversed(loops):
            if x.header + 2 in within:
                within |= x.body | x.region
        loops.append(loop)
        here = header + 2
        bl[here] = Block(here, here, [], ("fall",), [loop.exit])
        for b, blk in list(bl.items()):
            if b not in within and header in blk.succ:
                term = ("goto", here) if blk.term[0] == "goto" else blk.term
                bl[b] = Block(blk.start, blk.end, blk.rows, term,
                              [here if x == header else x for x in blk.succ])
        if entry == header:
            entry = here
        if loop.top is not None or loop.free or header in unguarded:
            continue
        chain, b, live = [], here, reachable(bl, entry)
        while True:
            into = [p for p in live if b in bl[p].succ]
            if len(into) != 1:
                break
            p, blk = into[0], bl[into[0]]
            if blk.term[0] in ("fall", "goto") and p not in loop.body:
                chain.append(p)
                b = p
                if len(chain) > len(live):
                    break
                continue
            if blk.term[0] == "cond" and loop.exit in blk.succ and b in blk.succ:
                skip = header + 1
                bl[skip] = Block(skip, skip, [], ("fall",), [loop.exit])
                bl[p] = Block(blk.start, blk.end, blk.rows, blk.term,
                              [skip if x == loop.exit else x for x in blk.succ])
                skips[skip] = (loop, p, blk.succ.index(b), chain)
            break
    loops.sort(key=lambda loop: loop.header)
    live = set(reachable(bl, entry))
    for n, loop in enumerate(loops):
        loop.n = n
        here = loop.header + 2
        holders = [x for x in loops if x is not loop and here in x.body | x.region]
        if holders:
            loop.parent = min(holders, key=lambda x: len(x.body))
            if here in live or any(x is not loop.parent and here in x.region
                                   for x in holders):
                raise Unknown("nested loops")
    return loops, skips, entry


def left_aside(bl: dict[int, Block], outs: list[int], exit_: int, body: set,
               around: set) -> tuple[set, bool]:
    """(the blocks a loop with the block `exit_` after it leaves for, that
    lead to a return or there, whether one of them leads there)."""
    region, todo, broken = set(), [x for x in outs if x != exit_], False
    while todo:
        b = todo.pop()
        if b in region or b == EXIT:
            continue
        if b == exit_:
            broken = True       # `break`, after statements or not
            continue
        if b in body:
            raise Unknown("a way out of a loop that comes back to it")
        if b in around:
            raise Unknown("a way out of a loop into the one around it")
        region.add(b)
        todo += bl[b].succ
    return region, broken


def one_loop(bl: dict[int, Block], header: int, back: list[int], body: set, preds: dict,
             around: set, first: bool) -> Loop:
    """The loop of `header`, which the blocks `back` branch back to."""
    latches, exits, free = {}, set(), False
    for b in body if around else ():
        # out through blocks that only jump, to the loop around it
        blk = bl[b]
        succ = [y if x not in body and (y := past(bl, x)) in around else x for x in blk.succ]
        if succ != blk.succ:
            term = ("goto", succ[0]) if blk.term[0] == "goto" else blk.term
            bl[b] = Block(blk.start, blk.end, blk.rows, term, succ)
    for latch in back:
        term, succ = bl[latch].term, bl[latch].succ
        if term[0] in ("fall", "goto") and latch != header:
            latches[latch] = None
            continue
        if term[0] == "condret" or term[0] == "ctr" and succ[1] != header:
            free = True
            latches[latch] = None
            continue
        if len(succ) < 2:
            raise Unknown("a loop nothing leaves")
        side = succ.index(header)
        exits.add(succ[1 - side])
        latches[latch] = side
    kinds = {bl[latch].term[0] for latch, side in latches.items() if side is not None}
    top = None
    if not kinds and not free:
        # the test at the top: the header goes into the round or out
        h = bl[header]
        inside = [x in body for x in h.succ]
        if h.term[0] != "cond" or inside.count(True) != 1:
            free = True
        else:
            top = inside.index(True)
            exits.add(h.succ[1 - top])
    elif None in latches.values() or len(kinds) > 1 or len({past(bl, x) for x in exits}) > 1:
        free = True
    exits = {past(bl, x) for x in exits} if len(exits) > 1 else exits
    if not free and (exits & body or EXIT in exits):
        free, top = True, None
    outs = sorted({x for b in body for x in bl[b].succ if x not in body and x != EXIT})
    if free:
        top = None
    if any(p not in body for b in body - {header} for p in preds[b]):
        raise Unknown("a loop entered in the middle")
    if not first and all(p in body for p in preds[header]):
        raise Unknown("a loop with no way in")
    counted = [b for b in body if bl[b].term[0] == "ctr"]
    if any(free or b not in latches for b in counted):
        raise Unknown("a count test that does not end the loop")
    exit_ = None if free else exits.pop()
    if not free:
        try:
            region, broken = left_aside(bl, outs, exit_, body, around)
        except Unknown:
            if not around or counted:
                raise
            # a way out goes on with the loop around it, the test's elsewhere
            free, top = True, None
    if free:
        # no test of its own: `for (;;)`, its ways out where they are
        if not outs:
            raise Unknown("a loop only returns leave")
        exit_ = after_all(bl, outs, around)
        region, broken = left_aside(bl, outs, exit_, body, around)
    # a block of the region the code out of the loop reaches too only
    # leads to a return: each of the two copies of it returns
    loop = Loop(0, header, latches, body, exit_, region, top)
    loop.free, loop.broken = free, broken
    loop.kind = "free" if free else "top" if top is not None else bl[min(latches)].term[0]
    return loop


def one_round(every: dict[int, Block], rows: list, address: int, unguarded=()) -> tuple:
    """(the blocks, the rows) with the copies of a loop's code before it in
    the loop: those that are its rows (ppu_copies), then the tests that
    compute the same (ppu_entries), or these alone when the rows found
    first are not a whole test and leave a loop nothing reads."""
    found = None
    for steps in ((ppu_copies.fold, ppu_entries.enter), (ppu_entries.enter, ppu_copies.fold),
                  (ppu_entries.enter,)):
        bl, mine = dict(every), list(rows)
        if not sum([step(bl, mine, address, address, Block) for step in steps]):
            continue
        found = found or (bl, mine)
        try:
            find_loops(dict(bl), address, unguarded)
        except Unknown:
            continue
        return bl, mine
    if found is None:
        raise Unknown("no copy of a loop's code")
    return found


def dests(word: int, text: str) -> set:
    """The registers an instruction writes."""
    op = word >> 26
    mn, ops = ppu_lift.parse(text)
    if op == 18 and word & 1:
        return set(ppu_lift.VOLATILE) | {("r", 3)}
    if op in (16, 18, 19) or mn in ppu_lift.STORES or mn in ppu_lift.COMPARES:
        return set()
    if mn == "mtctr":
        return {("ctr", 0)}
    try:
        return {ppu_lift.reg(ops[0])} if ops else set()
    except Unknown:
        return set()


def most_paths(rows: list) -> int:
    """The paths followed through a function."""
    return MAX_TABLE_PATHS if any(t == ppu_tables.CASE_BRANCH for _w, t in rows) else MAX_PATHS


def loop_paths(loop: Loop, bl: dict[int, Block], rows: list, address: int,
               row_addr: dict, marks=()) -> list[dict]:
    """Every path through the loop's body, from its header: to the branch
    back ("back",), out of the loop ("exit", the block it leaves from), or
    to a return ("ret"/"condret", the block)."""
    out, limit = [], most_paths(rows)
    inside = loop.body | loop.region

    def walk(b, acc_rows, acc_addrs, acc_blocks, ways=()):
        if len(out) >= limit:
            raise Unknown("too many paths")
        block = bl[b]
        r, a = list(acc_rows), list(acc_addrs)
        if b in marks:
            r.append((0, "?join %d" % b))
            a.append(b)
        term = block.term
        for k in (block.rows if term[0] == "fall" else block.rows[:-1]):
            r.append(rows[k])
            a.append(row_addr.get(k, address + 4 * k))
        here = a[-1] if term[0] == "fall" else address + 4 * block.rows[-1]
        visited = acc_blocks + [b]

        def go(t, r2, a2, w2):
            if t == loop.header:
                end = ("back",)
            elif t == loop.exit:
                end = ("exit", b)
            elif t in inside:
                walk(t, r2, a2, visited, w2)
                return
            else:
                raise Unknown("a way out of a loop")
            out.append({"rows": r2, "addrs": a2, "blocks": visited, "end": end,
                        "ways": dict(w2)})
        if term[0] == "fall":
            go(block.succ[0], r, a, ways)
        elif term[0] == "goto":
            go(term[1], r, a, ways)
        elif term[0] in ("ret", "tail"):
            r.append(rows[block.rows[-1]])
            a.append(here)
            out.append({"rows": r, "addrs": a, "blocks": visited, "end": ("ret", b),
                        "ways": dict(ways)})
        elif term[0] == "ctr":
            for taken in (False, True):
                go(block.succ[1] if taken else block.succ[0], r + [(0, "?ctr")], a + [here],
                   ways + ((b, taken),))
        else:
            cr, bit, value = term[-3:]
            for taken in (False, True):
                mark = (0, "?br %s,%s,%d" % (cr, bit, int(value if taken else not value)))
                w2 = ways + ((b, taken),)
                if term[0] == "condret" and taken:
                    out.append({"rows": r + [mark, (BLR_WORD, "blr")], "addrs": a + [here, here],
                                "blocks": visited, "end": ("condret", b), "ways": dict(w2)})
                else:
                    go(block.succ[1] if taken else block.succ[0], r + [mark], a + [here], w2)

    walk(loop.header, [], [], [])
    return out


# the rows of a return, and those that only prepare its value
RETURNING = re.compile(r"(?:nop|blr|mtlr|extsw|extsb|extsh|clrl[wd]i|li|mr|fmr|b)\b"
                       r"|(?:ld|lwz|lfd|lvx|addi) .*\br1\b")


def vids_in(n, acc: set) -> set:
    """The variables a value (or a list, tuple or dict of them) reads."""
    if isinstance(n, Node):
        if n.kind == "V":
            acc.add(n.args[0])
        for a in n.args:
            vids_in(a, acc)
    elif isinstance(n, (list, tuple)):
        for a in n:
            vids_in(a, acc)
    elif isinstance(n, dict):
        for a in n.values():
            vids_in(a, acc)
    return acc


def unzext(n):
    """A value without the zero extension of its low 32 bits."""
    while n.kind == "Z":
        n = n.args[0]
    return n


def substitute(n, table: dict, refuse: set):
    """The value with each part whose key `table` holds replaced by its
    entry; Unknown when it reads a variable of `refuse`."""
    if not isinstance(n, Node) or n.kind in ("K", "KF", "KD"):
        return n                        # a constant is no variable's
    k = key(n)
    if k in table:
        return table[k]
    if k != key(unzext(n)) and key(unzext(n)) in table:
        return table[key(unzext(n))]
    if n.kind == "V" and n.args[0] in refuse:
        raise Unknown("a test on a value the round replaced")
    parts = [substitute(a, table, refuse) for a in n.args]
    if all(a is b for a, b in zip(n.args, parts)):
        return n
    result = Node(n.kind, *parts)
    if hasattr(n, "at"):
        result.at = n.at
    return result


def replaced(x, table: dict):
    """A value, or a list, tuple or dict of them, with each part whose key
    `table` holds replaced by its entry."""
    if isinstance(x, Node):
        if x.kind in ("K", "KF", "KD"):
            return x
        if key(x) in table:
            return table[key(x)]
        parts = [replaced(a, table) for a in x.args]
        if all(a is b for a, b in zip(x.args, parts)):
            return x
        out = Node(x.kind, *parts)
        if hasattr(x, "at"):
            out.at = x.at
        return out
    if isinstance(x, (list, tuple)):
        return type(x)(replaced(a, table) for a in x)
    if isinstance(x, dict):
        return {k: replaced(a, table) for k, a in x.items()}
    return x


def bare_word(n):
    """A value without the extensions of its low 32 bits."""
    while n.kind == "Z" or n.kind == "OP" and n.args[0] == "extsw":
        n = n.args[-1]
    return n


def with_constant(n) -> tuple:
    """(the value without the constant added to it - None for a constant -,
    that constant), its low 32 bits."""
    n, total = bare_word(n), 0
    while True:
        if n.kind == "K":
            return None, total + n.args[0]
        if n.kind == "A":
            n, total = bare_word(n.args[0]), total + n.args[1]
        elif n.kind == "OP" and n.args[0] == "+" and n.args[2].kind == "K":
            n, total = bare_word(n.args[1]), total + n.args[2].args[0]
        else:
            return n, total


def reckoned(n):
    """The value with the operations on constants done, in 32 bits."""
    if not isinstance(n, Node) or n.kind not in ("OP", "Z"):
        return n
    parts = [reckoned(a) for a in n.args]
    ks = [a.args[0] for a in parts if isinstance(a, Node) and a.kind == "K"]
    if n.kind == "Z" and ks:
        return parts[0]
    if n.kind == "OP" and len(ks) == len(parts) - 1:
        op = parts[0]
        if op in ("extsw", "~", "neg") and len(ks) == 1:
            x = {"extsw": ks[0], "~": ~ks[0], "neg": -ks[0]}[op]
        elif len(ks) == 2 and op in ("&", "|", "^", "+", "-", "*") \
                or len(ks) == 2 and op in ("<<", ">>") and 0 <= ks[1] < 32:
            a, b = ks
            x = {"&": a & b, "|": a | b, "^": a ^ b, "+": a + b, "-": a - b, "*": a * b,
                 "<<": a << (b & 31), ">>": (a & 0xFFFFFFFF) >> (b & 31)}[op]
        else:
            return Node(n.kind, *parts)
        return Node("K", ((x & 0xFFFFFFFF) ^ 0x80000000) - 0x80000000)
    return Node(n.kind, *parts)


def count_bound(n, positive=False) -> tuple:
    """(the bound, whether it counts as unsigned) of a counted loop that
    the count register `n` starts: a constant, a value, or a value less
    one plus one - what an unsigned bound gives."""
    if n.kind == "K":
        if n.args[0] <= 0:
            raise Unknown("a count the lifter does not read")
        return n, False
    if n.kind == "OP" and n.args[0] == "+" and n.args[2].kind == "K" and n.args[2].args[0] == 1:
        inner = unzext(n.args[1])
        if inner.kind == "A" and inner.args[1] == -1:
            return inner.args[0], True
        if inner.kind == "OP" and inner.args[0] == "+" and inner.args[2].kind == "K" \
                and inner.args[2].args[0] == -1:
            return inner.args[1], True
    if (positive and n.kind == "OP" and n.args[0] == ">>s" and n.args[1].kind == "P"
            and n.args[2].kind == "K" and 0 <= n.args[2].args[0] < 32):
        return n, False
    if n.kind in ("P", "L", "C"):
        return n, False
    raise Unknown("a count the lifter does not read")


# ---------------------------------------------------------------- the paths
def paths(bl: dict[int, Block], rows: list, address: int,
          row_addr: dict | None = None, start: int | None = None, marks=()) -> list[dict]:
    """Every path from the entry to a return: its rows (with a `?br` row
    at each conditional branch), their addresses, its blocks, its end
    and the way it goes at each branch ({block: taken}).  `row_addr`
    gives the address of the rows added after the function's own (the
    `?loop` rows).  Each block of `marks` starts with a row `?join`."""
    out, limit = [], most_paths(rows)
    row_addr = row_addr or {}

    def walk(b, acc_rows, acc_addrs, acc_blocks, ways=()):
        if len(out) >= limit:
            raise Unknown("too many paths")
        block = bl[b]
        r, a = list(acc_rows), list(acc_addrs)
        if b in marks:
            r.append((0, "?join %d" % b))
            a.append(b)
        term = block.term
        body = block.rows if term[0] == "fall" else block.rows[:-1]
        for k in body:
            r.append(rows[k])
            a.append(row_addr.get(k, address + 4 * k))
        here = address + 4 * block.rows[-1]
        visited = acc_blocks + [b]
        if term[0] == "fall":
            if block.succ[0] == EXIT:
                raise Unknown("no return at the end")
            walk(block.succ[0], r, a, visited, ways)
        elif term[0] == "goto":
            walk(term[1], r, a, visited, ways)
        elif term[0] in ("ret", "tail"):
            k = block.rows[-1]
            r.append(rows[k])
            a.append(here)
            out.append({"rows": r, "addrs": a, "blocks": visited, "end": ("ret", b),
                        "ways": dict(ways)})
        elif term[0] == "ctr":
            raise Unknown("a count test outside a recovered loop")
        else:
            cr, bit, value = term[-3:]
            for taken in (False, True):
                mark = (0, "?br %s,%s,%d" % (cr, bit, int(value if taken else not value)))
                r2, a2 = r + [mark], a + [here]
                w2 = ways + ((b, taken),)
                if term[0] == "condret" and taken:
                    out.append({"rows": r2 + [(BLR_WORD, "blr")], "addrs": a2 + [here],
                                "blocks": visited, "end": ("condret", b), "ways": dict(w2)})
                else:
                    walk(block.succ[1] if taken else block.succ[0], r2, a2, visited, w2)

    walk(address if start is None else start, [], [], [])
    return out


# ---------------------------------------------------------------- keys
# the number of each structure a key was given, and the key of each value
# already keyed, with the value: a value many others share is keyed once,
# where keys made of keys would be built and hashed again at each use
INTERNED: dict = {}
STRUCTURES: list = []
KEYED: dict = {}


class Key:
    """The one key of a structure (`interned`): two keys are equal when
    they are the same, and never equal a value of the code."""
    __slots__ = ("number",)

    def __init__(self, number: int):
        self.number = number

    def __repr__(self):
        return "Key(%d)" % self.number


def key(n):
    """A value's identity across the paths: a load by its instruction, a
    call by its id, the rest by what it is made of - one number for one
    structure."""
    if not isinstance(n, Node):
        return interned(("v", n))
    hit = KEYED.get(id(n))
    if hit is not None and hit[0] is n:
        return hit[1]
    if n.kind == "L":
        k = interned(("L", n.args[0], key(n.args[1]), n.args[2], getattr(n, "at", None)))
    else:
        k = interned((n.kind,) + tuple(key(a) for a in n.args))
    KEYED[id(n)] = (n, k)
    return k


def interned(parts: tuple):
    """The number of a structure; the structure itself when it cannot be
    hashed."""
    try:
        k = INTERNED.get(parts)
    except TypeError:
        return parts
    if k is None:
        k = INTERNED[parts] = Key(len(STRUCTURES))
        STRUCTURES.append(parts)
    return k


def expand(k) -> tuple:
    """The structure a key stands for, the keys in it expanded too."""
    parts = STRUCTURES[k.number] if type(k) is Key else k
    return tuple(expand(x) if type(x) is Key else x for x in parts)


class Keyed(dict):
    """A dict of values by their key across the paths."""

    def __contains__(self, n):
        return dict.__contains__(self, key(n))

    def __getitem__(self, n):
        return dict.__getitem__(self, key(n))

    def __setitem__(self, n, v):
        dict.__setitem__(self, key(n), v)

    def get(self, n, default=None):
        return dict.get(self, key(n), default)

    def copy(self) -> "Keyed":
        out = Keyed()
        dict.update(out, self)
        return out


class KeyedSet(set):
    def __contains__(self, n):
        return set.__contains__(self, key(n))

    def add(self, n):
        set.add(self, key(n))


def event_key(e) -> tuple:
    """An event's identity across the paths; a condition without the way
    the path goes."""
    if e[0] == "cond":
        e = e[:3]
    if e[0] == "loop":
        return ("loop", e[1])
    return tuple(key(a) if isinstance(a, Node) else a for a in e)


def narrow(n, any_value: bool = False):
    """A call's result masked to its low byte or half-word, as a test
    reads it: the call returns `unsigned char` or `unsigned short`; with
    `any_value`, any value so masked, under a sign extension or not, as a
    return reads it."""
    if n.kind == "OP" and n.args[0] == "extsw" and any_value:
        return Node("OP", "extsw", narrow(n.args[1], True))
    if n.kind == "OP" and n.args[0] == "&" and (any_value or n.args[1].kind == "C") \
            and n.args[2].kind == "K" and n.args[2].args[0] in (0xFF, 0xFFFF):
        return Node("OP", "zext", n.args[1], 56 if n.args[2].args[0] == 0xFF else 48)
    return n


# ---------------------------------------------------------------- lifting
class Function:
    """A function with branches, lifted: its blocks, the structure of its
    code, the events of each block and the value of each return.

    A loop is lifted apart.  The rest of the function sees it as one block
    (a row `?loop`), which leaves its variables in the registers that
    carry them; the paths around the loop start from the registers as
    they reach it, with a variable in each register the loop writes, and
    show which variables a round reads and what it leaves in them."""

    def __init__(self, rows: list, address: int, target: ppu_lift.Target,
                 shared: bool = False, met: bool = False, folded: bool = False,
                 indexed: bool = False, joining: bool = False):
        rows = ppu_inline.lookups(ppu_lift.long_conversions(rows))
        unguarded: set[int] = set()     # the loops the test before is not the loop's
        while True:
            self.__dict__.clear()
            self.indexed, self.joining = indexed, joining
            try:
                self.met_values = False     # whether paths meet with different values
                self.build(rows, address, target, unguarded, shared, met, folded)
                if joining and not self.met_values:
                    self.skips = {}
                    raise Unknown("no place where paths meet")
                break
            except Unknown:
                if not getattr(self, "skips", None):
                    raise
                unguarded |= {self.foreign} if self.foreign is not None \
                    else {loop.header for loop, *_rest in self.skips.values()}
        # an instruction only -ffast-math writes (ppu_lift.FAST_ONLY)
        self.fast = ppu_lift.fast_of([t for _w, t in rows])
        # the room -mminimal-toc keeps in the frame (ppu_lift.toc_room)
        self.room = ppu_lift.toc_room([t for _w, t in rows])

    def build(self, rows: list, address: int, target: ppu_lift.Target, unguarded: set,
              shared: bool = False, met: bool = False, folded: bool = False) -> None:
        """Lift the function.  The test that only lets the code into a loop
        when the loop's own test holds is the loop's, but for the headers
        `unguarded`: the way around the loop (a block of its own, a byte
        after the header, a row `?loop <n>,skip`) leaves the variables
        where they start, as a loop that runs no round would.  With
        `shared`, the
        copies of one return are one block (`shared_tails`).  With `met`,
        the code after an `if` one side of which returns is where the paths
        that do not return meet (`meet`), not written on each side.  With
        `folded`, the copies of a loop's code before it are the loop's
        (ppu_copies)."""
        self.address = address
        self.met = met
        self.meets = False              # in a loop's body, as `met` out of loops
        self.indexes: set[int] = set()  # the variables `by_index` counts with
        self.skips: dict[int, tuple] = {}
        self.foreign = None             # the header of a loop whose guard is not its own
        rows = list(rows)
        every = blocks(rows, address, loops=True)
        self.case_tests = {b for b, block in every.items()
                           if rows[block.rows[-1]][1] == ppu_tables.CASE_BRANCH}
        if folded:
            if len(every) > MAX_BLOCKS:
                raise Unknown("no copy of a loop's code")
            every, rows = one_round(every, rows, address, unguarded)
        if shared and not shared_tails(every, rows, address):
            raise Unknown("no copy of a return")
        self.every = every
        self.loops, self.skips, self.entry = find_loops(every, address, unguarded)
        rows = list(rows)
        end = address + 4 * len(rows)
        self.loop_at: dict[int, Loop] = {}
        number = itertools.count()
        # each loop, and each way around one, is a row of its own
        self.row_addr = row_addr = {}
        for loop in self.loops:
            here = loop.header + 2
            self.loop_at[here] = loop
            row_addr[len(rows)] = here
            every[here].rows = [len(rows)]
            rows.append((0, "?loop %d" % loop.n))
            back = {b for b in loop.region if loop.exit in reachable(every, b)}
            for b in self.within(loop, back if loop.broken else set()):
                for k in every[b].rows:
                    if not rows[k][1].startswith("?"):
                        loop.written |= dests(*rows[k])
            if loop.kind == "ctr":
                loop.written.add(("ctr", 0))
            loop.vids = {r: next(number) for r in sorted(loop.written)}
        for skip, (loop, *_rest) in sorted(self.skips.items(), key=lambda x: x[1][0].n):
            row_addr[len(rows)] = skip
            every[skip].rows = [len(rows)]
            rows.append((0, "?loop %d,skip" % loop.n))
        outer = {b: every[b] for b in reachable(every, self.entry)}
        self.blocks = outer
        self.row_text = [t for _w, t in rows]
        live = reachable(outer, self.entry)
        self.ipdom = postdominators(outer, live)
        self.preds = preds_of(outer, live)
        marks = self.meeting_places(outer, rows, self.entry) if self.joining else ()
        ps = paths(outer, rows, address, row_addr, self.entry, marks)
        # code with one path: lifted here for the fields it names
        # (lift_bodies.py lift --fields)
        self.one_path = len(ps) < 2 and not self.loops
        self.bitfields = self.one_path and any(t.startswith("rldimi ") for _, t in rows)
        self.large_fields = any(t.startswith("addis ") for _, t in rows)
        ids: dict[int, int] = {}
        self.calls: dict[int, dict] = {}
        self.events: dict[int, list] = {}     # block -> events
        # per path: (the way it goes at each branch, its end, the return
        # registers, the registers written)
        self.ends: list[tuple] = []
        self.slots: list[int] = []
        self.base = None
        # the file's own TOC and the entries of it the paths read
        self.file_toc, self.file_slots = None, []
        # the frame, the arguments whose address is taken, where the
        # locals end (ppu_lift.Lifted)
        self.frame, self.homes, self.area_end, self.temps = None, {}, 0, frozenset()
        info = {loop.n: {"carried": loop.vids, "written": loop.written} for loop in self.loops}
        # {loop: [(the loop event, the path's rest, the registers at its
        # end, that end, the loop the path goes round)]}
        self.reached = reach = {loop.n: [] for loop in self.loops}
        # the variables where paths meet: (the value on each path, "r" or "f")
        self.phis: dict[int, tuple[dict, str]] = {}
        self.unset: set[int] = set()    # those no path can set (`merge`)
        self.placed: dict = {}          # loop -> the variables its paths set (`merge`)
        self.joined_in: set[int] = set()    # loops' variables a round sets on its paths
        self.in_rounds: set[int] = set()    # every variable a round sets on its paths
        self.bare: set[int] = set()     # loops' variables a round sets first
        self.collect = []
        # each path, by the id of its end, and what lifts its rows again
        # (`meeting`); the loads `merge` replaces in what the paths return
        self.path_of: dict[int, dict] = {}
        self.relift = (address, target, end, ids)
        self.again = None
        self.meetings: dict[int, dict] = {}
        self.join_states: dict[int, list] = {}  # a place paths meet -> what they reach it with
        self.reread: set = set()        # the loads a place paths meet reads again
        self.joins = joins = self.meet_at(
            ps, marks, ids, lambda p, rows, names, joins: ppu_lift.lift(
                rows, address, target, p["addrs"][:len(rows)], end, names, loops=info,
                open_end=True, joins=joins))
        for p in ps:
            lifted = ppu_lift.lift(p["rows"], address, target, p["addrs"], end, ids, loops=info,
                                   joins=joins)
            self.take(lifted, p)
            regs = {r: lifted.regs.get(r) for r in (("r", 3), ("f", 1))}
            ways = dict(p["ways"])
            if self.loops:
                ways[OUTER] = True
            self.ends.append((ways, p["end"], regs, lifted.written))
            self.path_of[id(self.ends[-1])] = p
            for i, e in enumerate(lifted.events):
                if e[0] == "loop":
                    reach[e[1]].append((e, lifted.events[i + 1:], regs, ("ret",), None))
        if self.collect is not None:
            collect, self.collect = self.collect, None
            self.merge(collect, self.ends)
        self.rounds_of: dict[int, list] = {}    # loop -> the ends of its paths
        self.paths_of: dict[int, dict] = {}     # and the blocks of each
        nested = sorted(self.loops, key=lambda loop: (self.depth(loop), loop.n))
        for loop in nested:
            self.round(loop, rows, target, ids, end, info)
        found = self.carried_by() if self.loops else {}
        for loop in nested:
            self.lift_loop(loop, found)
        for loop in self.loops:
            # a variable of the loop the paths would set, which it does not keep
            for v in set(loop.vids.values()) - set(loop.carried.values()):
                if self.phis.pop(v, None) is not None:
                    self.unset.discard(v)
                    for b, evs in self.events.items():
                        self.events[b] = [e for e in evs
                                          if e[0] != "set" or e[1].args[0] != v]
        if sorted(self.calls) != list(range(len(self.calls))):
            raise Unknown("call ids")
        self.drop_tests()
        # each condition, as the one under which the branch is taken
        for b, evs in self.events.items():
            term = every[b].term if b in every else None
            for i, e in enumerate(evs):
                if e[0] == "cond":
                    kind, a, c = e[1].args
                    evs[i] = ("cond", Node("CMP", kind, narrow(a), c), e[2], term[-1])
        ppu_lift.stack_records(
            list(self.events.values()), self.calls.values(),
            [v for _w, _e, regs, _r in self.ends for v in regs.values()])
        for loop in self.loops:
            self.finish_loop(loop)
        for loop, g, side, chain in self.skips.values():
            cond = next(e for e in self.events[g] if e[0] == "cond")
            if not guards(loop, cond[1], cond[2], cond[3] if side == 1 else not cond[3], True) \
                    or any(e[0] not in ("cond", "load", "mat")
                           for c in chain for e in self.events.get(c, [])):
                self.foreign = loop.header
                raise Unknown("a test before a loop that is not the loop's")
        self.written = set()
        for _w, _e, _r, w in self.ends:
            self.written |= w
        self.items, self.joined = self.structures(False)
        # the same code with no test that writes a return register joined
        # to the test before it (sets_return), or None when it is the same
        self.unjoined = self.structures(True)
        if self.unjoined == (self.items, self.joined):
            self.unjoined = None

    def structures(self, apart: bool) -> tuple:
        """(the items, the items with a variable for a value the paths that
        meet before a return disagree on, or None when they never do);
        with `apart`, a test that writes a return register is not joined
        to the test before it."""
        self.apart = apart
        self.phi_tails: set[int] = set()
        top = {OUTER: True} if self.loops else {}
        items = self.structure(self.entry, EXIT, dict(top), True)
        joined = self.structure(self.entry, EXIT, dict(top), False) if self.phi_tails \
            else None
        return items, joined

    def meeting_places(self, bl: dict[int, Block], rows: list, start: int) -> list[int]:
        """The blocks of `bl` where paths meet and the code goes on with
        more than a return."""
        preds = preds_of(bl, reachable(bl, start))
        out = []
        for b in sorted(preds):
            if len(set(preds[b])) < 2 or b == start or b in self.loop_at or b in self.skips:
                continue
            after = [rows[k][1] for x in reachable(bl, b) for k in bl[x].rows]
            if any(not RETURNING.match(t) for t in after):
                out.append(b)
        return out

    def meet_at(self, ps: list[dict], marks: list[int], ids: dict, lift) -> dict:
        """{a place paths meet: what the code after it reads in the
        registers the paths reach it with different values: a variable
        each path sets (`merge`), or what they all read, read again}."""
        joins: dict[int, dict] = {}
        at = {b: [(i, p["blocks"].index(b)) for i, p in enumerate(ps) if b in p["blocks"]]
              for b in marks}
        for b in sorted(marks, key=lambda b: (max((k for _i, k in at[b]), default=0), b)):
            if not at[b]:
                continue
            states, name = [], "?join %d" % b
            for i, _k in at[b]:
                rows = ps[i]["rows"]
                cut = next(n for n, (_w, t) in enumerate(rows) if t == name)
                states.append((i, lift(ps[i], rows[:cut], ids, joins)))
            joins[b] = self.meets_with(b, states)
        if any(x["loads"] or any(n is not None for n in x["regs"].values())
               for x in joins.values()):
            self.met_values = True
        return joins

    def meets_with(self, b: int, states: list) -> dict:
        """What `meet_at` says of the place b, which each path reaches as
        `states` says: (the path, what lifting it up to there found)."""
        loads: dict = {}
        fresh = {}
        for i, lifted in states:
            last = max((n for n, e in enumerate(lifted.events)
                        if e[0] in ("store", "call", "loop")), default=-1)
            fresh[i] = {key(e[1]) for e in lifted.events[last + 1:] if e[0] == "load"}

        def same(nodes: list):
            """One value for the value of each path: what they read alike
            just before is read again; None when they are not alike."""
            if len({key(n) for n in nodes}) == 1:
                return nodes[0]
            if not all(isinstance(n, Node) for n in nodes) \
                    or len({(n.kind, len(n.args)) for n in nodes}) != 1:
                return None
            first = nodes[0]
            if first.kind == "L":
                if len({(n.args[0], n.args[2:]) for n in nodes}) != 1 or \
                        any(key(n) not in fresh[i] for (i, _l), n in zip(states, nodes)):
                    return None
                base = same([n.args[1] for n in nodes])
                if base is None:
                    return None
                k = (first.args[0], key(base), first.args[2:])
                if k not in loads:
                    loads[k] = Node("L", first.args[0], base, *first.args[2:])
                    loads[k].at = b
                    self.reread.update(key(n) for n in nodes)
                    self.reread.add(key(loads[k]))
                return loads[k]
            if first.kind in ("C", "V", "P", "K", "KF", "G", "F", "SA", "AP", "SB"):
                return None
            parts = []
            for args in zip(*(n.args for n in nodes)):
                if isinstance(args[0], Node):
                    part = same(list(args))
                    if part is None:
                        return None
                elif len(set(map(repr, args))) != 1:
                    return None
                else:
                    part = args[0]
                parts.append(part)
            return Node(first.kind, *parts)

        regs = {}
        number = 1 + max(itertools.chain(
            (v for x in self.loops for v in x.vids.values()), self.phis,
            (v for rows in self.join_states.values() for v, *_rest in rows)), default=-1)
        rows = self.join_states[b] = []
        for r in sorted({r for _i, lifted in states for r in lifted.regs}, key=str):
            values = [lifted.regs.get(r) for _i, lifted in states]
            if r in (("r", 1), ("r", 2)) or None not in values \
                    and len({key(n) for n in values}) == 1:
                continue
            if None in values or r[0] not in ("r", "f"):
                regs[r] = None
                continue
            one = same(values)
            if one is None:
                one = Node("V", number)
                rows.append((number, r[0], {i: n for (i, _l), n in zip(states, values)}))
                number += 1
            regs[r] = one
        return {"regs": regs, "loads": list(loads.values())}

    def take(self, lifted: ppu_lift.Lifted, p: dict) -> None:
        """Keep what a path's lifting finds: the TOC slots, the calls, the
        events of each of its blocks - the same on every path."""
        self.base = lifted.base
        if lifted.file_toc is not None:
            if self.file_toc not in (None, lifted.file_toc):
                raise Unknown("two file TOCs")
            self.file_toc = lifted.file_toc
        for s in lifted.file_slots or []:
            if all(s[0] != x for x, _k in self.file_slots):
                self.file_slots.append(s)
        if lifted.frame is not None:
            if self.frame not in (None, lifted.frame):
                raise Unknown("two frames")
            self.frame = lifted.frame
            self.homes.update(lifted.homes or {})
            self.area_end = min(self.area_end, lifted.area_end)
            self.temps |= lifted.temps
        for s in lifted.slots:
            if s not in self.slots:
                self.slots.append(s)
        for c in lifted.calls:
            self.calls.setdefault(c["id"], c)
        per_block = {}
        for e, at in zip(lifted.events, lifted.event_at):
            b = max(s for s in p["blocks"] if s <= at)
            per_block.setdefault(b, []).append(e)
        if self.collect is not None:
            self.collect.append((p, per_block, {c["id"]: c for c in lifted.calls}))
            return
        for b in p["blocks"]:
            evs = per_block.get(b, [])
            if b in self.events:
                if [event_key(e) for e in self.events[b]] != [event_key(e) for e in evs]:
                    raise Unknown("a value that depends on the path")
            else:
                self.events[b] = evs

    def merge(self, collect: list, ends: list, loop: Loop | None = None) -> None:
        """The events of each block, from every path through it (`take`).
        Where the paths that meet at a block disagree on a value an event
        of it reads - a stored value, its address, a side of a test, an
        argument of a call -, the event reads a variable (`V`) instead,
        and each path sets the variable (a "set" event) at the end of the
        last block before that it can: one no path with another value
        goes through without setting it again after, and after what the
        value reads.  A load of the block whose address the
        paths disagree on loads through a variable; what the code makes
        of the loaded value afterwards reads that one load.  The paths
        must agree on everything else.  `collect` holds the paths, `ends`
        how each ends, and `loop` the loop they go round."""
        order, by_block, call_at = {}, {}, {}
        for i, (p, per, _calls) in enumerate(collect):
            for n, b in enumerate(p["blocks"]):
                order[b] = min(order.get(b, n), n)
                by_block.setdefault(b, []).append((i, per.get(b, [])))
                for e in per.get(b, []):
                    if e[0] == "call":
                        call_at[e[1]] = b
        table: dict = {}
        regs_of_loops = {v for x in self.loops for v in x.vids.values()}
        # numbered after the loops' variables, which share the names
        first = 1 + max(itertools.chain(
            (v for x in self.loops for v in x.vids.values()), self.phis,
            (v for met in self.join_states.values() for v, *_rest in met)), default=-1)
        own: list[int] = []             # the variables of these paths
        first_use: dict[int, int] = {}
        needed: set[int] = set()        # the variables an event reads
        met_in = {v for met in self.join_states.values() for v, *_rest in met}
        if met_in:
            needed |= met_in & vids_in([list(e[1:]) for _p, per, _c in collect
                                        for evs in per.values() for e in evs
                                        if e[0] != "loop"], set())

        def unify(b, values, reg, need=True):
            """One node for the values each path has, (path, node)."""
            if len({key(n) for _i, n in values}) == 1:
                return values[0][1]
            if all(isinstance(n, Node) and n.kind == "Z" for _i, n in values):
                # the low 32 bits of a pointer are taken where it is used
                return Node("Z", unify(b, [(i, n.args[0]) for i, n in values], reg, need))
            k = tuple((i, key(n)) for i, n in values)
            if k not in table:
                table[k] = first + len(table)
                self.phis[table[k]] = (dict(values), reg)
                own.append(table[k])
                first_use[table[k]] = b
            if need:
                needed.add(table[k])
            return Node("V", table[k])

        # path -> a load of a path, by its key -> the load the paths share
        subst: list[dict] = [{} for _c in collect]

        def again(n, m):
            """n with the loads `m` maps replaced."""
            if not isinstance(n, Node) or not m:
                return n
            got = m.get(key(n))
            if got is not None:
                return got
            args = tuple(again(a, m) for a in n.args)
            return n if all(a is b for a, b in zip(args, n.args)) else Node(n.kind, *args)

        for b in sorted(by_block, key=lambda b: (order[b], b)):
            lst = [(i, [tuple(again(a, subst[i]) for a in e) for e in evs])
                   for i, evs in by_block[b]]
            if len({tuple(event_key(e) for e in evs) for _i, evs in lst}) == 1:
                self.keep(b, lst[0][1])
                continue
            # an address one path keeps in a register and another does not
            common = set.intersection(*[{key(e[1]) for e in evs if e[0] == "mat"}
                                        for _i, evs in lst])
            lst = [(i, [e for e in evs if e[0] != "mat" or key(e[1]) in common])
                   for i, evs in lst]
            if len({len(evs) for _i, evs in lst}) != 1:
                raise Unknown("a value that depends on the path")
            out = []
            for j in range(len(lst[0][1])):
                col = [(i, tuple(again(a, subst[i]) for a in evs[j])) for i, evs in lst]
                e0 = col[0][1]
                if len({event_key(e) for _i, e in col}) == 1:
                    out.append(e0)
                    continue
                if any(e[0] != e0[0] or len(e) != len(e0) for _i, e in col):
                    raise Unknown("a value that depends on the path")
                if e0[0] == "cond":
                    if len({(e[1].args[0], e[2]) for _i, e in col}) != 1:
                        raise Unknown("a value that depends on the path")
                    sides = [unify(b, [(i, e[1].args[k]) for i, e in col], "r") for k in (1, 2)]
                    out.append(("cond", Node("CMP", e0[1].args[0], *sides)) + tuple(e0[2:]))
                elif e0[0] == "load":
                    loads = [(i, e[1]) for i, e in col]
                    if any(n.kind != "L" for _i, n in loads) \
                            or len({(n.args[0], n.args[2]) for _i, n in loads}) != 1:
                        raise Unknown("a value that depends on the path")
                    one = Node("L", e0[1].args[0], unify(b, [(i, n.args[1]) for i, n in loads], "r"),
                               e0[1].args[2], *e0[1].args[3:])
                    for i, n in loads:
                        subst[i][key(n)] = one
                    out.append(("load", one) + tuple(e0[2:]))
                elif e0[0] == "store":
                    if len({(e[1], e[3]) for _i, e in col}) != 1:
                        raise Unknown("a value that depends on the path")
                    base = unify(b, [(i, e[2]) for i, e in col], "r")
                    value = unify(b, [(i, e[4]) for i, e in col],
                                  "f" if e0[1] in ("float", "double") else "r")
                    out.append(("store", e0[1], base, e0[3], value) + tuple(e0[5:]))
                else:
                    raise Unknown("a value that depends on the path")
            self.keep(b, out)
        # the variables of the places where paths meet
        for b, met in self.join_states.items():
            for v, reg, values in met:
                self.phis[v] = ({i: again(n, subst[i]) for i, n in values.items()}, reg)
                own.append(v)
                first_use[v] = b
                if loop is None:
                    self.in_rounds.add(v)
        # the values the paths start a loop's variables from: the variable
        # itself, set on each path, when they disagree (`lift_loop`)
        for b, inner in self.loop_at.items():
            starts = [(i, e[2]) for i, (p, per, _calls) in enumerate(collect)
                      for e in per.get(b, []) if e[0] == "loop"]
            for r, v in sorted(inner.vids.items()):
                values = [(i, again(regs.get(r), subst[i])) for i, regs in starts]
                if any(n is None for _i, n in values) or len({key(n) for _i, n in values}) < 2:
                    continue
                self.phis[v] = (dict(values), r[0])
                own.append(v)
                first_use[v] = b
        # the registers a call may take as arguments, which the paths reach
        # it with different values: a variable only a variant that passes
        # it needs
        for cid, b in call_at.items():
            mine = [(i, calls[cid]) for i, (_p, _per, calls) in enumerate(collect)
                    if cid in calls]
            for i, cc in mine:
                for field in ("snap", "fsnap"):
                    if subst[i] and cc.get(field):
                        cc[field] = {j: again(v, subst[i]) for j, v in cc[field].items()}
            c = self.calls[cid]
            for field, reg, count in (("snap", "r", min(c["arity"][1], 8)), ("fsnap", "f", c["nf"])):
                for j in sorted(c.get(field, {}))[:count]:
                    values = [(i, cc[field].get(j)) for i, cc in mine]
                    if any(v is None for _i, v in values) \
                            or len({key(v) for _i, v in values}) == 1:
                        continue
                    c[field] = dict(c[field])
                    c[field][j] = unify(b, values, reg, False)
        self.place(own, {i: p["blocks"] for i, (p, _per, _calls) in enumerate(collect)},
                   first_use, needed)
        # what the paths return reads the loads they share
        for i, m in enumerate(subst):
            if m:
                w, e, regs, wr = ends[i]
                p = self.path_of.pop(id(ends[i]), None)
                ends[i] = (w, e, {r: again(v, m) for r, v in regs.items()}, wr)
                if p is not None:
                    self.path_of[id(ends[i])] = p
        if loop is not None:
            self.placed[loop.n] = [v for v in own if v not in self.unset]
            self.in_rounds.update(v for v in own if v not in regs_of_loops)
        else:
            self.again = (again, {id(ends[i]): m for i, m in enumerate(subst) if m})

    def keep(self, b: int, evs: list) -> None:
        """The events of a block, which a loop may share with the code out
        of it."""
        if b in self.events and [event_key(e) for e in self.events[b] if e[0] != "set"] != \
                [event_key(e) for e in evs]:
            raise Unknown("a value that depends on the path")
        self.events.setdefault(b, evs)

    def place(self, variables: list[int], blocks_of: dict, first_use: dict, needed: set) -> None:
        """Set each variable of `variables` on each path that gives it a
        value (`self.phis`), at the end of the last block before the one
        that first reads it (None: after the path) that every path through
        it agrees on, and after what the value reads.  `blocks_of` gives
        the blocks of each path."""
        def late(n, between) -> bool:
            """Whether n reads a load, a call or a loop of the blocks
            `between`."""
            loads, calls, loop = set(), set(), False
            for b in between:
                loop = loop or b in self.loop_at
                for e in self.events.get(b, []):
                    if e[0] == "load":
                        loads.add(key(e[1]))
                    elif e[0] == "call":
                        calls.add(e[1])
            return any(m.kind == "C" and m.args[0] in calls or m.kind == "L" and key(m) in loads
                       or m.kind == "V" and loop for m in ppu_lift.nodes_in(n))

        sets: dict[int, dict] = {}
        for v in variables:
            values, _reg = self.phis[v]
            through = {i: blocks_of[i] for i in values}
            value = {i: key(n) for i, n in values.items()}
            # where each path may set it, the latest first: not in the way
            # around a loop, which says nothing
            where = {}
            for i, n in values.items():
                blocks = through[i]
                k = len(blocks) if first_use[v] is None else blocks.index(first_use[v])
                where[i] = [j for j in range(k - 1, -1, -1)
                            if blocks[j] not in self.skips and not late(n, blocks[j + 1:k])]
            at = {i: 0 for i in values}     # the place each path takes, in where[i]

            def wrong(i) -> bool:
                """Whether a path with another value goes through the block
                path i sets it in and does not set it again after."""
                b = through[i][where[i][at[i]]]
                return any(value[o] != value[i] and b in through[o]
                           and through[o].index(b) >= where[o][at[o]] for o in values)

            ok = all(where.values())
            while ok:
                moved = [i for i in values if wrong(i)]
                for i in moved:
                    at[i] += 1
                    ok = ok and at[i] < len(where[i])
                if not moved:
                    break
            if not ok:
                if v in needed:
                    raise Unknown("a variable that depends on the path")
                self.unset.add(v)   # a variant that reads it is refused
                continue
            for i, n in values.items():
                b = through[i][where[i][at[i]]]
                if b in self.loop_at:
                    b += 1          # after the loop: a block of its own (`structure`)
                sets.setdefault(b, {})[v] = n
        for b, vs in sets.items():
            self.events[b] = self.events.get(b, []) + [("set", Node("V", v), n)
                                                       for v, n in sorted(vs.items())]

    def depth(self, loop: Loop) -> int:
        """The loops around a loop."""
        n = 0
        while loop.parent is not None:
            loop, n = loop.parent, n + 1
        return n

    def within(self, loop: Loop, more: set = frozenset()) -> set:
        """The blocks of a loop's body and `more`, and those of the loops
        there."""
        out = set(loop.body) | more
        for b in sorted(out):
            if b in self.loop_at:
                inner = self.loop_at[b]
                out |= self.within(inner, inner.region)
            elif any(x.header + 2 == b for x in self.loops):
                inner = next(x for x in self.loops if x.header + 2 == b)
                out |= self.within(inner, inner.region)
        return out

    def round(self, loop: Loop, rows: list, target: ppu_lift.Target, ids: dict, end: int,
              info: dict) -> None:
        """Follow the paths around the loop, from the registers as the
        paths that reach it leave them."""
        reach = self.reached[loop.n]
        snaps = [e[3] for e, *_rest in reach if not e[3].get("skip")]
        if not snaps:
            raise Unknown("a loop no path reaches")
        first = snaps[0]
        start = {"regs": {}, "crs": {}, "cr_bits": {}, "written": set()}
        if first.get("frame") is not None:
            start.update(frame=first["frame"], sp=first["sp"], homes=first["homes"],
                         saved_at=set.intersection(*(sn["saved_at"] for sn in snaps)))
        for r, v in first["regs"].items():
            if all(r in sn["regs"] and key(sn["regs"][r]) == key(v) for sn in snaps):
                start["regs"][r] = v
        for cr, v in first["crs"].items():
            bits = first.get("cr_bits", {}).get(cr, {})
            if all(sn.get("cr_bits", {}).get(cr, {}) == bits and cr in sn["crs"]
                   and tuple(map(key, sn["crs"][cr][1:])) == tuple(map(key, v[1:]))
                   and sn["crs"][cr][0] == v[0] for sn in snaps):
                start["crs"][cr] = v
                start["cr_bits"][cr] = bits.copy()
        for sn in snaps:
            start["written"] |= sn["written"]
        if loop.kind == "ctr":
            if ("ctr", 0) not in start["regs"]:
                raise Unknown("a count the lifter does not read")
            loop.count = count_bound(start["regs"][("ctr", 0)],
                                     all(sn.get("ctr_positive", False) for sn in snaps))
        for r, v in loop.vids.items():
            start["regs"][r] = Node("V", v)
        ends = self.rounds_of[loop.n] = []
        self.collect = []
        self.paths_of[loop.n] = {}
        inside = {b: self.every[b] for b in loop.body | loop.region}
        marks = self.meeting_places(inside, rows, loop.header) if self.joining else ()
        ps = loop_paths(loop, self.every, rows, self.address, self.row_addr, marks)
        self.join_states = {}
        joins = self.meet_at(ps, marks, ids, lambda p, rows, names, joins: ppu_lift.lift(
            rows, self.address, target, p["addrs"][:len(rows)], end, names, start=start,
            loops=info, open_end=True, joins=joins))
        for p in ps:
            lifted = ppu_lift.lift(p["rows"], self.address, target, p["addrs"], end, ids,
                                   start=start, open_end=p["end"][0] in ("back", "exit"),
                                   loops=info, joins=joins)
            self.take(lifted, p)
            ways = dict(p["ways"])
            ways[loop.header + 2] = True
            self.paths_of[loop.n][len(ends)] = p["blocks"]
            ends.append((ways, p["end"], dict(lifted.regs), lifted.written))
            for i, e in enumerate(lifted.events):
                if e[0] == "loop":
                    self.reached[e[1]].append((e, lifted.events[i + 1:], ends[-1][2],
                                               p["end"], loop))
        collect, self.collect = self.collect, None
        self.merge(collect, ends, loop)

    def carried_by(self) -> dict[int, tuple]:
        """{variable: (the value it starts from, the value a round leaves
        in it)}, for the variables of the loops that carry one from a round
        to the next or to the code after the loop: each must start from
        one value, and a round must leave one value in it."""
        owner = {v: (loop, r) for loop in self.loops for r, v in loop.vids.items()}
        self.read: dict[int, set] = {}      # block -> the variables its events read
        need, maybe = set(), set()
        for b, evs in self.events.items():
            self.read[b] = vids_in([list(e[2 if e[0] == "set" else 1:]) for e in evs
                                    if e[0] != "loop"], set())
            need |= self.read[b]
        for loop in self.loops:
            if loop.count is not None:
                vids_in(loop.count[0], need)
        for _w, _e, regs, _wr in self.ends:
            vids_in(list(regs.values()), maybe)
        for ends in self.rounds_of.values():
            for _w, e, regs, _wr in ends:
                if e[0] in ("ret", "condret"):
                    vids_in([regs.get(("r", 3)), regs.get(("f", 1))], maybe)
        need &= set(owner)
        maybe = (maybe & set(owner)) - need
        joins: dict[int, dict] = {}         # variable -> what each path leaves in it

        def carry(v, into):
            todo = [v]
            while todo:
                v = todo.pop()
                if v in into:
                    continue
                loop, r = owner[v]
                values = {key(regs.get(r)): regs.get(r)
                          for _w, e, regs, _wr in self.rounds_of[loop.n] if e[0] == "back"}
                inits = {key(e[2].get(r)): e[2].get(r) for e, *_rest in self.reached[loop.n]}
                if len(inits) > 1 and v in self.phis and v not in self.unset:
                    inits = {key(Node("V", v)): Node("V", v)}     # set on each path
                elif None in inits.values() and v not in self.first_reads(loop):
                    # no value to start from: a round sets it before it reads it
                    inits = {key(Node("V", v)): Node("V", v)}
                if len(inits) != 1 or not values or None in values.values() \
                        or None in inits.values():
                    raise Unknown("a variable that depends on the path")
                if key(Node("V", v)) in inits and v not in self.phis \
                        and v in vids_in(list(values.values()), set()):
                    raise Unknown("a variable that depends on the path")
                if len(values) > 1:
                    joins[v] = {i: regs[r] for i, (_w, e, regs, _wr)
                                in enumerate(self.rounds_of[loop.n]) if e[0] == "back"}
                    into[v] = (inits.popitem()[1], Node("V", v))
                    todo += sorted(vids_in(list(values.values()), set()) & set(owner))
                    continue
                into[v] = (inits.popitem()[1], values.popitem()[1])
                todo += sorted(vids_in(into[v], set()) & set(owner))
        found: dict[int, tuple] = {}
        for v in sorted(need):
            carry(v, found)
        for v in sorted(maybe):
            trial = dict(found)
            try:
                carry(v, trial)
            except Unknown:
                continue
            found = trial
        for loop in self.loops:
            self.one_of_two(loop, joins, found)
            mine = {v: joins[v] for v in loop.vids.values() if v in joins and v in found}
            if mine:
                self.join(loop, mine, found)
        return found

    def one_of_two(self, loop: Loop, joins: dict, found: dict) -> None:
        """A variable no round reads, that a round leaves what it leaves in
        another one, is the other one: the code after a loop whose test is
        at its end, which has run a round, reads either."""
        if loop.free or loop.top is not None or any(x is loop for x, *_rest in self.skips.values()):
            return
        read = self.first_reads(loop)
        left = {}
        for v in sorted(loop.vids.values()):
            if v in found:
                values = joins.get(v)
                left[v] = key(found[v][1]) if values is None else \
                    tuple((i, key(n)) for i, n in sorted(values.items()))
                read |= vids_in(found[v][1] if values is None else list(values.values()), set())
        for v in [v for v in left if v not in read]:
            w = next((w for w in left if w != v and w in read and left[w] == left[v]), None)
            if w is None:
                continue
            table = {key(Node("V", v)): Node("V", w)}
            for b, evs in self.events.items():
                self.events[b] = [e if e[0] == "loop" else replaced(e, table) for e in evs]
            for i, c in self.calls.items():
                self.calls[i] = replaced(c, table)
            for rows in [self.ends] + list(self.rounds_of.values()):
                rows[:] = [(ways, e, replaced(regs, table), wr) for ways, e, regs, wr in rows]
            for x in found:
                found[x] = replaced(found[x], table)
            for x, (values, reg) in self.phis.items():
                self.phis[x] = (replaced(values, table), reg)
            del found[v]
            joins.pop(v, None)

    def join(self, loop: Loop, joins: dict, found: dict) -> None:
        """The variables a round leaves another value in on another path
        ({variable: {path: value}}): each path sets a variable at its end,
        and the round leaves that one - the loop's own, where no code reads
        what it held after the path sets it, else one of its own."""
        ends, blocks = self.rounds_of[loop.n], self.paths_of[loop.n]
        regs_of = {v: r for r, v in loop.vids.items()}
        number = 1 + max(itertools.chain(
            (v for x in self.loops for v in x.vids.values()), self.phis), default=-1)
        meets = {}                      # the variable set on the paths -> the loop's
        for v, values in sorted(joins.items()):
            same = {i: key(n) for i, n in values.items()}
            q = next((q for q, (known, _reg) in sorted(self.phis.items())
                      if q not in meets and q not in regs_of and same.items() <=
                      {i: key(n) for i, n in known.items()}.items()
                      and all(blocks[i][-1] == blocks[min(same)][-1] for i in known)
                      and q in self.placed.get(loop.n, ())), None)
            if q is None:
                # the paths out of the loop from where a round ends, too
                last = {blocks[i][-1] for i in values}
                r = regs_of[v]
                every = dict(values)
                for i, (_w, e, regs, _wr) in enumerate(ends):
                    if e[0] == "exit" and blocks[i][-1] in last and not loop.free:
                        if regs.get(r) is None:
                            raise Unknown("a variable that depends on the path")
                        every[i] = regs[r]
                q, number = number, number + 1
                self.phis[q] = (every, r[0])
                self.place([q], blocks, {q: None}, {q})
                self.in_rounds.add(q)
            meets[q] = v
        for q, v in meets.items():
            r, values = regs_of[v], dict(self.phis[q][0])
            one = Node("V", q)
            if self.settles(loop, q, v, meets, found):
                one = Node("V", v)
                table = {key(Node("V", q)): one}
                for b in loop.body | loop.region | {x + 1 for x in loop.body}:
                    if b in self.events:
                        self.events[b] = [
                            e if e[0] == "loop" else replaced(e, table) for e in self.events[b]
                            if not (e[0] == "set" and e[1].args[0] == q
                                    and key(bare_word(e[2])) == key(one))]
                for c in self.calls.values():
                    for field in ("snap", "fsnap", "args"):
                        if c.get(field):
                            c[field] = replaced(c[field], table)
                for i, (w, e, regs, wr) in enumerate(ends):
                    ends[i] = (w, e, replaced(regs, table), wr)
                for x in found:
                    found[x] = replaced(found[x], table)
                known, reg = self.phis.pop(q)
                old = self.phis.get(v, ({}, reg))[0]
                self.phis[v] = ({**old, **{("round", i): n for i, n in known.items()}}, reg)
                self.joined_in.add(v)
                self.in_rounds.discard(q)
                self.in_rounds.add(v)
            for i in values:
                w, e, regs, wr = ends[i]
                ends[i] = (w, e, {**regs, r: one}, wr)
            found[v] = (found[v][0], one)
        for b in loop.body:
            self.read[b] = vids_in([list(e[2 if e[0] == "set" else 1:])
                                    for e in self.events.get(b, []) if e[0] != "loop"], set())

    def settles(self, loop: Loop, q: int, v: int, meets: dict, found: dict) -> bool:
        """Whether the variable q the paths set may be the loop's own, v:
        no code of a round reads what v held once a path has set q to
        another value."""
        mine = key(Node("V", v))
        ends = self.rounds_of[loop.n]
        for i, blocks in self.paths_of[loop.n].items():
            changed = False
            for b in blocks:
                for x in (b, b + 1) if b in self.loop_at else (b,):
                    evs = self.events.get(x, [])
                    if changed and any(v in vids_in(list(e[2 if e[0] == "set" else 1:]), set())
                                       for e in evs if e[0] != "loop"):
                        return False
                    if changed and x in self.loop_at and \
                            v in self.first_reads(self.loop_at[x]) | vids_in(
                                [found[u][0] for u in self.loop_at[x].vids.values()
                                 if u in found], set()):
                        return False
                    here = [e for e in evs if e[0] == "set" and e[1].args[0] == q]
                    if here and key(bare_word(here[-1][2])) != mine:
                        at = max(n for n, e in enumerate(evs) if e is here[-1])
                        if any(v in vids_in(list(e[2 if e[0] == "set" else 1:]), set())
                               for n, e in enumerate(evs) if n != at and
                               (n > at or e[0] in ("cond", "set"))):
                            return False
                        changed = True
                    elif here:
                        changed = False
            if changed and i < len(ends) and ends[i][1][0] == "back":
                for r, u in loop.vids.items():
                    if u != v and u in found and u not in meets.values() \
                            and v in vids_in(ends[i][2].get(r), set()):
                        return False
        return True

    def first_reads(self, loop: Loop) -> set:
        """The variables the events of a loop read, the loops in it too."""
        return set().union(*(self.read.get(b, ()) for b in self.within(loop, loop.region)),
                           *(vids_in(x.count[0], set()) for x in self.loops
                             if x.count is not None and x.header + 2 in loop.body))

    def read_after(self, loop: Loop, found: dict) -> tuple[set, set]:
        """(the variables the code after a loop reads, those it may return)."""
        after, outer = set(), set()
        for _e, rest, regs, end, around in self.reached[loop.n]:
            for e in rest:
                if e[0] != "loop":
                    vids_in(list(e[1:]), after)
                    continue
                inner = self.loops[e[1]]
                after |= self.first_reads(inner)
                vids_in([found[v][0] for v in inner.vids.values() if v in found], after)
                if inner.count is not None:
                    vids_in(inner.count[0], after)
            if around is None or end[0] in ("ret", "condret"):
                vids_in([regs.get(("r", 3)), regs.get(("f", 1))], outer)
            else:
                vids_in([regs.get(r) for r, v in around.vids.items() if v in found], after)
        return after, outer

    def lift_loop(self, loop: Loop, carried: dict) -> None:
        """The loop's variables: the registers whose value from the round
        before a round reads, or the code after the loop reads (`carried`,
        those of every loop)."""
        self.found = carried
        ends = self.rounds_of[loop.n]
        by_vid = {v: r for r, v in loop.vids.items()}
        found = {v: carried[v] for v in carried if v in by_vid}
        after, outer = self.read_after(loop, carried)
        loop.first = self.first_reads(loop)     # what the first round reads of the start
        for inner in self.loops:
            if inner.parent is loop:
                vids_in([carried[v][0] for v in inner.vids.values() if v in carried], loop.first)
        loop.outer = outer | after      # what the code after the loop may read
        self.one_behind(loop, found, ends, after | outer)
        if self.indexed:
            self.by_index(loop, found, ends, after | outer)
            by_vid = {v: r for r, v in loop.vids.items()}
        for v in [v for v in carried if v in by_vid and v not in found]:
            del carried[v]
        carried.update(found)
        loop.carried = {by_vid[v]: v for v in found}
        loop.init = {v: found[v][0] for v in found}
        loop.update = {v: found[v][1] for v in found}
        for v in found:
            if v in self.joined_in:
                vids_in([n for i, n in self.phis[v][0].items() if type(i) is tuple], loop.first)
            else:
                vids_in(loop.update[v], loop.first)
        for _w, e, regs, _wr in ends:
            if e[0] in ("ret", "condret"):
                vids_in([regs.get(("r", 3)), regs.get(("f", 1))], loop.first)
        bare = {v for v in found if key(found[v][0]) == key(Node("V", v))
                and (v not in self.phis or v in self.joined_in)}
        if bare & loop.first:
            raise Unknown("a variable that depends on the path")
        self.bare |= bare
        loop.middle = any(e[0] == "exit" and loop.latches.get(e[1]) is None
                          for _w, e, _r, _wr in ends)
        # the way out of the loop: the variables the code after it reads
        # hold what the round left in them, or, out of the middle of a
        # round, what it found
        leaves: dict[int, dict] = {}    # the block it leaves from -> what it sets
        for _w, e, regs, _wr in ends:
            if e[0] != "exit":
                continue
            for v in sorted((after | outer) & set(found)):
                own = not loop.free and loop.latches.get(e[1]) is not None
                got = regs.get(by_vid[v])
                sets = leaves.setdefault(e[1], {})
                if key(got) == key(loop.update[v] if own else Node("V", v)):
                    if sets.setdefault(v, None) is None:
                        continue
                elif not own and got is not None and (loop.free or loop.broken) \
                        and sets.setdefault(v, got) is not None and key(sets[v]) == key(got):
                    continue
                if v in after:
                    raise Unknown("a variable the way out of the loop changes")
                sets[v] = None          # only what a caller may read, or not
        self.ends += ends
        # the body as code of its own: the test goes to LATCH, the way out
        # of the loop to BREAK
        bl = {}
        for b in loop.body | loop.region:
            blk = self.every[b]
            if b in loop.latches and not loop.free:
                bl[b] = Block(blk.start, blk.end, blk.rows, ("fall",), [LATCH])
                continue
            term, to = blk.term, {loop.exit: BREAK}
            if loop.free:
                to[loop.header] = LATCH
            sets = {v: n for v, n in leaves.get(b, {}).items() if n is not None}
            if sets:
                # the way out sets variables: a block of its own on it
                if b == loop.header or b in self.loop_at:
                    raise Unknown("a variable the way out of the loop changes")
                to[loop.exit] = b + 1
                bl[b + 1] = Block(b + 1, b + 1, [], ("fall",), [BREAK])
                self.events[b + 1] = in_order(sets)
            if term[0] == "goto":
                term = ("goto", to.get(term[1], term[1]))
            bl[b] = Block(blk.start, blk.end, blk.rows, term, [to.get(x, x) for x in blk.succ])
        loop.blocks = bl
        loop.ipdom = postdominators(bl, sorted(bl), (EXIT, LATCH, BREAK))
        loop.preds = preds_of(bl, sorted(bl))

    def rewrite(self, loop: Loop, found: dict, ends: list, table: dict) -> None:
        """What a round does, in the loops in it too, with each value
        `table` holds, by its key, replaced by its entry."""
        blocks = self.within(loop, loop.region)
        for blk in blocks:
            evs = self.events.get(blk, [])
            for e in evs:
                if e[0] == "call":
                    self.calls[e[1]] = replaced(self.calls[e[1]], table)
            self.events[blk] = [e if e[0] == "loop" else replaced(e, table) for e in evs]
        for x in self.loops:
            if x is not loop and x.header + 2 in blocks:
                rows = self.rounds_of[x.n]
                rows[:] = [(ways, e, replaced(regs, table), wr) for ways, e, regs, wr in rows]
                if x.count is not None:
                    x.count = (replaced(x.count[0], table),) + tuple(x.count[1:])
                for v in x.vids.values():
                    if v in self.found:
                        self.found[v] = replaced(self.found[v], table)
        for i, (ways, e, regs, written) in enumerate(ends):
            ends[i] = (ways, e, replaced(regs, table), written)
        for x, (start, left) in found.items():
            found[x] = (start, replaced(left, table))

    def rounds(self, loop: Loop, found: dict) -> int | None:
        """The rounds of a loop that ends when a variable that goes up by a
        constant is another constant from where it started: the compiler
        writes `i < 8` so when it keeps no `i`."""
        if loop.kind != "cond" or len(loop.latches) != 1:
            return None
        (latch, side), = loop.latches.items()
        e = [e for e in self.events[latch] if e[0] == "cond"][-1]
        value = self.every[latch].term[-1]
        if e[2] != "eq" or (value if side == 1 else not value):
            return None
        for one, other in (e[1].args[1:], e[1].args[1:][::-1]):
            for v, (start, left) in found.items():
                base, step = with_constant(left)
                if base is None or key(base) != key(Node("V", v)) or not step:
                    continue
                (a, m), (b, n), (c, last) = map(with_constant, (start, other, one))
                if c is None or key(c) != key(Node("V", v)) or (a is None) != (b is None) \
                        or a is not None and key(a) != key(b):
                    continue
                n -= last - step        # what the variable is as the round starts
                if (n - m) % step == 0 and (n - m) // step > 0:
                    return (n - m) // step
        return None

    def by_index(self, loop: Loop, found: dict, ends: list, kept: set) -> None:
        """The loop written with an index: each variable that goes up by a
        constant every round is where it starts and so many times the
        index.  The compiler keeps a pointer for each array the source
        goes through by an index, and may leave no index."""
        count = self.rounds(loop, found)
        plain = {}
        for v, (start, left) in sorted(found.items()):
            (a, m), (b, step) = with_constant(start), with_constant(left)
            if b is not None and key(b) == key(Node("V", v)) and step:
                plain[v] = (a, m, step)
        numbers = [v for v, (a, m, step) in plain.items() if a is None and abs(step) == 1]
        moving = [v for v in plain if v not in kept and v not in numbers]
        counted = loop.kind == "ctr" or count is not None
        index = next((v for v in numbers if plain[v][1:] == (0, 1)), None)
        if index is None and not counted:
            index = next(iter(numbers), None)
        if index is None and not counted or not moving and index is None:
            return
        if index is None:
            index = 1 + max([v for other in self.loops for v in other.vids.values()]
                            + list(self.phis) + list(self.indexes))
            one = Node("V", index)
            found[index] = (Node("K", 0), Node("OP", "+", one, Node("K", 1)))
            plain[index] = (None, 0, 1)
            loop.vids[("i", index)] = index
        if counted:
            if count is not None:
                latch = min(loop.latches)
                self.events[latch] = [e for e in self.events[latch] if e[0] != "cond"]
                loop.kind, loop.count = "ctr", (Node("K", count), False)
            loop.counter = index
        self.indexes.add(index)
        _none, first, up = plain[index]
        table = {}
        for v in moving:
            a, m, step = plain[v]
            step *= up
            m -= first * step
            size, times = abs(step), Node("V", index)
            if size & (size - 1) == 0:
                times = Node("OP", "<<", times, Node("K", size.bit_length() - 1)) if size > 1 else times
            else:
                times = Node("OP", "*", times, Node("K", size))
            if step < 0:
                if a is not None:
                    continue
                times = Node("OP", "neg", times)
            if a is None:
                table[key(Node("V", v))] = Node("OP", "+", times, Node("K", m)) if m else times
            else:
                table[key(Node("V", v))] = Node("OP", "+", a, Node(
                    "OP", "extsw", Node("OP", "+", times, Node("K", m)) if m else times))
            del found[v]
        if table:
            self.rewrite(loop, found, ends, table)
        for v in moving:
            if v not in found:
                loop.first.discard(v)

    def one_behind(self, loop: Loop, found: dict, ends: list, kept: set) -> None:
        """A variable that holds what another one had a round before, where
        the other goes up by a constant, says the same as the other: the
        round reads the first only.  `found` is {variable: (its start, what
        a round leaves in it)}, `kept` the variables the code after the
        loop reads."""
        for v in sorted(found):
            if v not in found:
                continue
            last = unzext(found[v][1])
            w = last.args[0] if last.kind == "V" else None
            if w is None or w == v or w not in found or w in kept:
                continue
            base, step = with_constant(found[w][1])
            (a, m), (b, n) = with_constant(found[v][0]), with_constant(found[w][0])
            if base is None or key(base) != key(Node("V", w)) or not step or n - m != step \
                    or (a is None) != (b is None) or a is not None and key(a) != key(b):
                continue
            table = {key(Node("V", w)): replaced(unzext(found[w][1]),
                                                 {key(Node("V", w)): Node("V", v)})}
            self.rewrite(loop, found, ends, table)
            del found[w]
            if a is not None:
                found[v] = (Node("A", a, m) if m else a, found[v][1])
            loop.first.discard(w)

    def finish_loop(self, loop: Loop) -> None:
        """The loop's test, on the variables as a round leaves them; and
        the materialized pointers that only start a variable or a count,
        which the variable's start writes."""
        changed = {v for v, u in loop.update.items() if key(u) != key(Node("V", v))}
        if loop.kind == "top":
            cond = [e for e in self.events[loop.header] if e[0] == "cond"][-1]
            # the test may be a call's result, `while (f(p) != 0)`: the
            # call is made again before each round
            calls = [e[1] for e in self.events[loop.header] if e[0] == "call"]
            if any(e[0] not in ("cond", "load", "mat", "call") for e in self.events[loop.header]) \
                    or len(calls) > 1 or calls and not refers(cond[1], Node("C", calls[0])):
                raise Unknown("a loop whose test does more than test")
            loop.test_calls = calls
            loop.cond = ("cond", cond[1], cond[2], cond[3] if loop.top == 1 else not cond[3])
        if loop.kind == "cond":
            table = {}
            for v, u in loop.update.items():
                table.setdefault(key(u), Node("V", v))
                table.setdefault(key(unzext(u)), Node("V", v))
            found = set()
            for latch, side in loop.latches.items():
                cond = [e for e in self.events[latch] if e[0] == "cond"][-1]
                kind, a, b = cond[1].args
                try:
                    test = Node("CMP", kind, substitute(a, table, changed),
                                substitute(b, table, changed))
                except Unknown:
                    # Keep the test in the body when it needs an old value,
                    # such as a flag in the record before a cursor advances.
                    # A single latch provides one point to evaluate it.
                    if len(loop.latches) != 1 or side not in (0, 1):
                        raise
                    loop.test_before_update = True
                    test = cond[1]
                    vids_in(test, loop.first)
                loop.cond = ("cond", test, cond[2], cond[3] if side == 1 else not cond[3])
                found.add(event_key(loop.cond) + (loop.cond[3],))
            if len(found) > 1:
                raise Unknown("a loop with two tests")
        # a value a round reads before it stores or calls: the statements
        # after the round, and the test of a `do`, must not read it again
        writes = ("store", "call", "loop")
        if any(e[0] in writes for b in loop.body for e in self.events.get(b, [])):
            for b in loop.body:
                evs = self.events.get(b, [])
                last = max((i for i, e in enumerate(evs) if e[0] in writes), default=-1)
                for i, e in enumerate(evs):
                    if e[0] == "load" and (b not in loop.latches or i < last):
                        loop.early.add(key(e[1]))
        drop = {key(unzext(i)) for i in loop.init.values() if i.kind == "Z"}
        if loop.count is not None:
            drop.add(key(loop.count[0]))
            bound = loop.count[0]
            drop.add(key(Node("A", bound, -1)))
        for b, evs in self.events.items():
            if b in loop.body:
                continue
            self.events[b] = [e for e in evs if not (e[0] == "mat" and key(e[1]) in drop)]

    def loop_items(self, loop: Loop, split: bool) -> list:
        """The structure of the loop's body, from its header to its test."""
        view = copy.copy(self)
        view.blocks, view.ipdom, view.preds = loop.blocks, loop.ipdom, loop.preds
        view.meets = loop.free or loop.broken
        start = loop.header if loop.top is None else self.every[loop.header].succ[loop.top]
        return Function.structure(view, start, LATCH, {loop.header + 2: True}, split)

    def drop_tests(self) -> None:
        """A register written before a call only for a test is not one of
        the call's arguments: the arities start below it.  A register that
        no instruction read before the call is not written for a test,
        which reads it."""
        tested = set()

        def walk(n):
            if isinstance(n, Node):
                tested.add(key(n))
                if n.kind in ("A", "OP", "Z"):
                    for a in n.args:
                        walk(a)
        for evs in self.events.values():
            for e in evs:
                if e[0] == "cond":
                    walk(e[1].args[1])
                    walk(e[1].args[2])
        for c in self.calls.values():
            if c.get("stacked") or c.get("measured"):
                continue            # the stack or the callee's own code fixes the count
            kept = [j for j in c["since"]
                    if key(c["snap"][j]) not in tested or j in c.get("unread", ())]
            lo = max(kept, default=-1) + 1
            old_lo, old_hi = c["arity"]
            if lo >= old_lo:
                continue
            hi = lo
            while hi < 8 and hi < lo + 2 and c["snap"].get(hi) is not None \
                    and c["snap"][hi].kind in ("P", "C"):
                hi += 1
            more = list(range(old_lo, old_hi + 1)) + c["fewer"]
            c["arity"] = (lo, hi)
            c["fewer"] = [n for n in dict.fromkeys(more) if not lo <= n <= hi]

    def meeting(self, tail: int) -> dict:
        """For each path that ends at the return of block `tail` (by the
        id of its end), the registers where these paths meet: after the
        rows they differ in, before the rows they all run to the return.
        Empty for a function with loops."""
        if tail in self.meetings:
            return self.meetings[tail]
        out: dict[int, dict] = {}
        self.meetings[tail] = out
        ends = [e for e in self.ends if e[1] == ("ret", tail) and id(e) in self.path_of]
        if self.loops or len(ends) < 2:
            return out
        rows = [list(zip(self.path_of[id(e)]["addrs"], self.path_of[id(e)]["rows"]))
                for e in ends]
        common = 0
        while all(len(r) > common for r in rows) \
                and len({repr(r[-1 - common]) for r in rows}) == 1:
            common += 1
        address, target, end, ids = self.relift
        again, subst = self.again or (None, {})
        try:
            for e, r in zip(ends, rows):
                cut = r[:len(r) - common]
                lifted = ppu_lift.lift([x[1] for x in cut], address, target, [x[0] for x in cut],
                                       end, dict(ids), open_end=True, joins=self.joins)
                m = subst.get(id(e))
                out[id(e)] = {k: again(v, m) if m else v for k, v in lifted.regs.items()}
        except (Unknown, KeyError, ValueError, IndexError):
            out.clear()
        return out

    def returns(self, ends, ways) -> list[tuple]:
        """The paths that end at one of `ends` and go the `ways` given: a
        block's branch taken or not, or, for the side where one of the
        terms of a compound condition holds (`a || b`), one of them."""
        return [p for p in self.ends
                if p[1] in ends and all(went(p[0], b, v) for b, v in ways)]

    def tests(self, b: int) -> bool:
        """Whether the block only tests: a condition and the loads it
        reads, nothing else."""
        if b < 0 or b in self.loop_at or self.blocks[b].term[0] not in ("cond", "condret"):
            return False
        return all(e[0] in ("load", "cond") for e in self.events.get(b, []))

    def sets_return(self, b: int) -> bool:
        """Whether the block writes a register a value is returned in,
        `r3` or `f1`: `li r3,-1` before a test that branches to the
        return.  Joined to the test before it, the paths of one side of
        the condition may return two values; a test of its own keeps
        each value on its side."""
        for i in self.blocks[b].rows:
            mn, _, ops = self.row_text[i].split("#")[0].strip().partition(" ")
            if mn.startswith(("cmp", "fcmp", "b", "st", "mt", "dc", "?")):
                continue
            if ops.split(",")[0].strip() in ("r3", "f1"):
                return True
        return False

    def compound(self, b: int) -> tuple[list, int, int]:
        """The condition that starts at block b: ([(block, sense)], the
        block it goes to when one of the terms holds, the block it goes
        to otherwise).  A term is the block's condition when sense is
        True, its negation otherwise; the terms chain blocks that only
        test, as `a || b` (or its negation, `!a && !b`) does."""
        no, yes = self.blocks[b].succ
        best = ([(b, True)], yes, no)
        for terms, yes, no in (([(b, True)], yes, no), ([(b, False)], no, yes)):
            while self.tests(no) and self.preds[no] == [terms[-1][0]] \
                    and not (self.apart and self.sets_return(no)):
                c = no
                fall, taken = self.blocks[c].succ
                if taken == yes:
                    terms, no = terms + [(c, True)], fall
                elif fall == yes:
                    terms, no = terms + [(c, False)], taken
                else:
                    break
            if len(terms) > len(best[0]):
                best = (terms, yes, no)
        return best

    def plain_tail(self, b: int, statements: bool = False) -> int | None:
        """The return block that b runs to with no statement and no
        branch on the way, or None; with `statements`, the statements
        on the way allowed."""
        while b >= 0:
            block = self.blocks[b]
            if (self.events.get(b) and not statements) or block.term[0] in ("cond", "condret") \
                    or b in self.loop_at:
                return None
            if block.term[0] in ("ret", "tail"):
                return b if block.term[0] == "ret" else None
            b = block.term[1] if block.term[0] == "goto" else block.succ[0]
        return None

    def reach(self, s: int) -> set:
        """The blocks a path from block s can go through, s included."""
        seen, todo = set(), [s]
        while todo:
            x = todo.pop()
            if x < 0 or x in seen:
                continue
            seen.add(x)
            block = self.blocks[x]
            t = block.term[0]
            if t in ("ret", "tail"):
                continue
            if t == "goto":
                todo.append(block.term[1])
            else:
                todo.extend(block.succ)
        return seen

    def meet(self, yes: int, no: int, stop: int) -> int:
        """Where the paths of the two sides of an `if` that do not return
        meet, when one side may return early through a copy of the
        epilogue of its own - the immediate postdominator is then the
        exit; EXIT when they never meet, or meet at more than one place
        first."""
        ry, rn = self.reach(yes), self.reach(no)
        if stop >= 0 and (stop in ry or stop in rn):
            return stop
        common = ry & rn
        firsts = [c for c in common if not any(c != d and c in self.reach(d) for d in common)]
        return firsts[0] if len(firsts) == 1 else EXIT

    def structure(self, b: int, stop: int, ways: dict, split: bool) -> list:
        """[("block", b) | ("if", terms, the side when none holds, the
        side when one holds, the ways of each side, phi) | ("return", ends,
        ways) | ("phi", ends, ways)], from block b to `stop`; `ways` are the
        branches the code has taken to get there.

        Where the paths that meet before a return disagree on the value it
        returns, each side of the `if` returns its own value (`split`), or
        the sides set a variable the return gives (the if's `phi` is then
        the return block, and the return there is a "phi" item)."""
        out = []
        while b != EXIT and b != stop:
            if b == BREAK:
                out.append(("break",))
                return out
            if b == LATCH:
                return out
            if b in self.loop_at:
                loop = self.loop_at[b]
                out.append(("loop", loop.n, self.loop_items(loop, split)))
                if b + 1 in self.events:
                    out.append(("block", b + 1))      # what the paths set after it
                b = self.blocks[b].succ[0]
                continue
            block = self.blocks[b]
            out.append(("block", b))
            t = block.term[0]
            if t in ("ret", "tail"):
                kind = "phi" if not split and b in self.phi_tails else "return"
                out.append((kind, (("ret", b),), tuple(sorted(ways.items()))))
                return out
            if t in ("cond", "condret"):
                terms, yes, no = self.compound(b)
                j = self.ipdom[b]
                if j == EXIT and (self.met and not self.loops or self.meets):
                    j = self.meet(yes, no, stop)
                phi = None
                tail = self.plain_tail(j) if j != EXIT else None
                # or the return the paths meet at after statements they all
                # run: only a variable set before them keeps each value
                busy = tail is None and j != EXIT
                if busy:
                    tail = self.plain_tail(j, True)
                if tail is not None:
                    values = {tuple(key(v) if v is not None else None for v in p[2].values())
                              for p in self.returns((("ret", tail),), ways.items())}
                    if len(values) > 1:
                        self.phi_tails.add(tail)
                        if split and not busy:
                            j = EXIT        # each side returns its own value
                        elif not split:
                            phi = tail
                w_no, w_yes = dict(ways), dict(ways)
                if len(terms) == 1:
                    w_no[b], w_yes[b] = not terms[0][1], terms[0][1]
                else:
                    # none of the terms holds, or one does
                    for c, sense in terms:
                        w_no[c] = not sense
                    w_yes[b] = ANY + tuple(terms)

                def side(target, w):
                    if target == EXIT:
                        ends = tuple(("condret", c) for c, _s in terms
                                     if self.blocks[c].term[0] == "condret")
                        return [("return", ends, tuple(sorted(w.items())))]
                    return self.structure(target, j, w, split)
                out.append(("if", terms, side(no, w_no), side(yes, w_yes),
                            (tuple(sorted(w_no.items())), tuple(sorted(w_yes.items()))), phi))
                b = j
                continue
            b = block.term[1] if t == "goto" else block.succ[0]
        return out


def in_order(sets: dict) -> list[tuple]:
    """The events that give the variables their values, each before the
    ones that change what its value reads."""
    left, out = dict(sets), []
    while left:
        ready = next((v for v in sorted(left)
                      if not any(w != v and v in vids_in(left[w], set()) for w in left)), None)
        if ready is None:
            raise Unknown("variables a way out swaps")
        out.append(("set", Node("V", ready), left.pop(ready)))
    return out


def went(taken: dict, b, v) -> bool:
    """Whether a path that took the branches `taken` went the way `v` at
    block b: its branch (True when taken), or, with `ANY` and the terms
    of a compound condition, one of the terms held."""
    if isinstance(v, tuple):
        return any(taken.get(c) == sense for c, sense in v[len(ANY):])
    return taken.get(b) == v


# ---------------------------------------------------------------- C text
def refers(n, target) -> bool:
    """Whether the value `n` reads the value `target`."""
    if not isinstance(n, Node):
        return False
    return key(n) == key(target) or any(refers(a, target) for a in n.args)


def promoted(n) -> bool:
    """Whether a value is an operation on bytes and halfwords only, which C
    computes as a signed `int`."""
    def small(n) -> bool:
        if n.kind in ("Z", "A"):
            return small(n.args[0])
        if n.kind == "L":
            return n.args[0] in ("unsigned char", "signed char", "unsigned short", "short")
        return n.kind == "K" or n.kind == "OP" and n.args[0] in ("+", "-", "*") \
            and all(small(a) for a in n.args[1:])
    n = unzext(n)
    return n.kind not in ("L", "K") and small(n)


def cond_text(e, ctx, negate: bool, cast: bool) -> str:
    """The C condition of a `cond` event, or its negation."""
    _, cmp, bit, value = e
    kind, a, b = cmp.args
    if bit == "so":
        raise Unknown("unordered test")
    if negate:
        value = not value
    if (a.kind == "OP" and a.args[0] == "vector-test" and bit == "eq"
            and b.kind == "K" and b.args == (1,)):
        return ppu_lift.c_expr(a, ctx) + (" != 0" if value else " == 0")
    if kind == "f":
        rel = RELATIONS[(bit, True)]
        text = "%s %s %s" % (ppu_lift.c_expr(a, ctx), rel, ppu_lift.c_expr(b, ctx))
        return text if value else "!(%s)" % text
    rel = RELATIONS[(bit, value)]
    left, right = ppu_lift.c_expr(a, ctx), ppu_lift.c_expr(b, ctx)
    if a.kind == "OP" and a.args[0] == "zext" and a.args[1].kind == "C":
        left = ppu_lift.c_expr(a.args[1], ctx)
    ctx.used.add("cast")
    if cast:
        if kind not in ("w", "lw"):
            raise Unknown("a cast on a doubleword compare")
        t = {"w": "int", "lw": "unsigned int"}[kind]
        left = "(%s)%s" % (t, left)
        if b.kind != "K":
            right = "(%s)%s" % (t, right)
    elif kind == "lw" and bit != "eq" and promoted(a) and a not in ctx.local:
        # a sum of bytes is an `int` in C
        left = "(unsigned int)" + left
    elif ctx.vtypes is not None and kind in ("w", "lw") and bit != "eq":
        # the sides as the comparison takes them, where their types differ
        signs = [sign_of(n, ctx) for n in (a, b)]
        if kind == "w":
            left, right = ("(int)" + x if sign == "unsigned" else x
                           for x, sign in zip((left, right), signs))
        elif "unsigned" not in signs:
            left = "(unsigned int)" + left
    return "%s %s %s" % (left, rel, right)


def sign_of(n, ctx) -> str | None:
    """Whether the C of a value is an `unsigned` 32-bit number - a pointer
    compares as one - or a signed one; None for a constant."""
    n = unzext(n)
    if n.kind in ("K", "KF"):
        return None
    if n.kind == "L":
        t = "unsigned int" if n in ctx.ptrloads else n.args[0]
    elif n.kind == "V":
        t = ctx.vtypes.get(n.args[0], "int")
    elif n.kind == "P":
        t = ctx.roles.get(n.args[0], "int")
    elif n.kind == "C":
        t = ctx.ctype.get(n.args[0], "int")
    elif n.kind == "OP" and n.args[0] in ("+", "-", "*", "&", "|", "^", "<<", ">>", "/", "~"):
        signs = [sign_of(x, ctx) for x in n.args[1:] if isinstance(x, Node)]
        return "unsigned" if "unsigned" in signs[:1 if n.args[0] in ("<<", ">>") else None] \
            else "signed"
    else:
        return "unsigned"               # an address, or what a cast gives
    return "unsigned" if t.startswith("unsigned int") or "*" in t or t == "ptr" else "signed"


# the bytes of a field, by its type
SIZES = {"unsigned char": 1, "signed char": 1, "unsigned short": 2, "short": 2,
         "unsigned int": 4, "int": 4, "float": 4, "ptr": 4,
         "unsigned long long": 8, "double": 8}


def struct_fields(events, calls, rets, ptrloads, large=False) -> tuple[dict, dict]:
    """The fields the code reads and writes through each base pointer -
    a parameter, a loaded pointer, a call's result or a global: ({base key: (base,
    {offset: type})}, {(base key, offset): the key of the pointer loaded
    there}).  A base whose fields overlap, or sit off their alignment,
    keeps the casts.  A pointer the code computes as a base plus an offset
    and extends (`addi`, `clrldi`) is a base too: the fields read through
    it are at displacements from it, which a cast of `char *` arithmetic
    does not give - the compiler would compute each address apart."""
    seen, bad, loaded = {}, set(), {}
    made = {key(e[1]) for e in events if e[0] == "mat"}

    def note(b, d, t):
        while b.kind == "Z":
            b = b.args[0]
        if b.kind not in ("P", "L", "C", "G") and not (b.kind == "A" and key(b) in made):
            return None
        k = key(b)
        if k in bad:
            return None
        fields = seen.setdefault(k, (b, {}))[1]
        old = fields.get(d)
        if old is not None and old != t:
            if {old, t} != {"ptr", "unsigned int"}:
                bad.add(k)
                return None
            t = "ptr"
        fields[d] = t
        return k

    def walk(n):
        if not isinstance(n, Node):
            return
        if n.kind == "L":
            t, b, d = n.args
            if large:
                b, d = ppu_lift.field_location(b, d)
            k = note(b, d, "ptr" if n in ptrloads else t)
            if k is not None and n in ptrloads:
                loaded[(k, d)] = key(n)
        for a in n.args:
            walk(a)
    for e in events:
        if e[0] == "store":
            b, d = ppu_lift.field_location(e[2], e[3]) if large else (e[2], e[3])
            note(b, d, e[1])
        for a in e[1:]:
            walk(a)
    for c in calls:
        for a, _f in c["args"]:
            walk(a)
        walk(c.get("fnptr"))
    for r in rets:
        walk(r)
    out = {}
    for k, (node, fields) in seen.items():
        end, ok = 0, k not in bad
        for d in sorted(fields):
            size = SIZES.get(fields[d], ppu_lift.SIZES.get(fields[d]))
            if size is None or d < end or d % size:
                ok = False
                break
            end = d + size
        if ok:
            out[k] = (node, fields)
    return out, loaded


# the name of a union's member of each type
MEMBERS = {"float": "f", "unsigned int": "u", "int": "i", "ptr": "p", "unsigned short": "h",
           "short": "s", "unsigned char": "b", "signed char": "c", "unsigned long long": "d",
           "double": "g", "vector unsigned int": "q"}
ZERO = "zero"                   # the type of a store of 0, which any word can hold


def type_size(t: str) -> int | None:
    if t in (ppu_lift.SHORTS, ppu_lift.SHORTS_ALIGNED, ZERO):
        return 4
    return 16 if t.startswith(("struct ", "vector ")) else SIZES.get(t)


def field_uses(events, calls, rets, ptrloads, copies, every=None) -> tuple[dict, dict]:
    """({base key: (base, {offset: types})}, {(base key, offset): the key of
    the pointer loaded there}) of the fields the code reads and writes,
    whatever their types: a record it copies whole and reads the floats
    of is one field, and a store of 0 says nothing of its field's type.
    With `every`, a variable is a base too, and the list takes each
    ((base key, offset), pointer loaded there)."""
    seen, loaded = {}, {}
    kinds = ("P", "L", "C", "G") if every is None else ("P", "L", "C", "G", "V")
    made = {key(e[1]) for e in events if e[0] == "mat"}

    def note(b, d, t):
        while b.kind == "Z":
            b = b.args[0]
        if b.kind not in kinds and not (b.kind == "A" and key(b) in made):
            return None
        k = key(b)
        seen.setdefault(k, (b, {}))[1].setdefault(d, set()).add(t)
        return k

    def walk(n):
        if not isinstance(n, Node):
            return
        if n.kind == "L":
            t, b, d = n.args
            if ppu_lift.copy_of(copies, n) is not None:
                t, d = ppu_lift.VEC4, d - d % 16
            k = note(b, d, "ptr" if n in ptrloads else t)
            if k is not None and n in ptrloads:
                loaded[(k, d)] = key(n)
                if every is not None:
                    every.append(((k, d), n))
        for a in n.args:
            walk(a)
    for e in events:
        if e[0] == "store":
            zero = e[1] == "unsigned int" and e[4].kind == "K" and e[4].args[0] == 0
            note(e[2], e[3], ZERO if zero else e[1])
        for a in e[1:]:
            walk(a)
    for c in calls:
        for a, _f in c["args"]:
            walk(a)
        walk(c.get("fnptr"))
    for r in rets:
        walk(r)
    return seen, loaded


def clusters(uses: dict) -> list[tuple[int, list]] | None:
    """The groups of fields that share bytes, in their order: [(start,
    [(offset, type)])]; None when a type's size is not known or a field
    sits off its alignment."""
    out, end = [], 0
    for d in sorted(uses):
        for t in sorted(uses[d], key=lambda t: (-(type_size(t) or 0), t)):
            size = type_size(t)
            if size is None or d % (2 if t == ppu_lift.SHORTS else size) or d < 0:
                return None
            if not out or d >= end:
                out.append((d, []))
                end = d
            out[-1][1].append((d, t))
            end = max(end, d + size)
    return out


def shared_field(start: int, uses: list) -> tuple | None:
    """(the field's type, {(offset, type): how the code names it}) of a
    group of fields that share bytes: one type when the uses agree on it,
    a record whose words the others are, or a union, ("union", [(member,
    type, count)]); None when none of them fits."""
    types = {t for _d, t in uses}
    zeros = {d for d, t in uses if t == ZERO}
    uses = [(d, t) for d, t in uses if t != ZERO]
    if not uses:
        return "unsigned int", {}
    if types - {ZERO} == {"ptr", "unsigned int"} and len({d for d, _t in uses}) == 1:
        return "ptr", {}
    name = "f_%x" % start
    record = {t for _d, t in uses if t.startswith("struct ")}
    if record and record <= {ppu_lift.VEC4, ppu_lift.RECORD} and \
            all(t in record or t == "float" for _d, t in uses) and \
            all(d == start for d, t in uses if t in record) and \
            (ppu_lift.VEC4 in record or len(uses) > 1 or zeros - {start}):
        said = {(d, t): "%s.%s" % (name, "xyzw"[(d - start) // 4]) for d, t in uses if t == "float"}
        said.update(((d, ZERO), "%s.%s" % (name, "xyzw"[(d - start) // 4])) for d in zeros)
        return ppu_lift.VEC4, said
    if len(uses) == 1:
        (d, t), = uses
        return (t, {}) if not zeros or zeros == {d} and type_size(t) == 4 else None
    members, said = {}, {}
    for d, t in uses:
        size, at = type_size(t), d - start
        if start % size or at % size or t not in MEMBERS and not t.startswith("struct "):
            return None
        letter = MEMBERS.get(t) or "r%d" % sorted(record).index(t)
        members[t] = (letter, max(members.get(t, ("", 0))[1], at // size + 1))
        said[(d, t)] = (letter, at // size)
    for d in zeros:
        t = next((t for x, t in uses if x == d and type_size(t) == 4), None)
        if t is None:
            t = next((t for t in ("float", "unsigned int") if t in members), "unsigned int")
            letter = MEMBERS[t]
            members[t] = (letter, max(members.get(t, ("", 0))[1], (d - start) // 4 + 1))
            said[(d, ZERO)] = (letter, (d - start) // 4)
        else:
            said[(d, ZERO)] = said[(d, t)]
    return ("union", [(letter, t, n) for t, (letter, n) in sorted(members.items())]), {
        u: "%s.%s%s" % (name, letter, "[%d]" % i if members[
            next(t for t, (x, _n) in members.items() if x == letter)][1] > 1 else "")
        for u, (letter, i) in said.items()}


def united_fields(events, calls, rets, ptrloads, copies) -> tuple[dict, dict, dict]:
    """`struct_fields` for the code that reaches the same bytes as more
    than one type, and the names of the fields it does not call after their
    offset alone: {(base key, offset, type): name}.  `struct_fields` leaves
    such a base out, and the code then adds the offset to a pointer, which
    the compiler computes apart."""
    seen, loaded = field_uses(events, calls, rets, ptrloads, copies)
    out, names, shared = {}, {}, False
    for k, (node, uses) in seen.items():
        groups = clusters(uses)
        fields = {}
        for start, group in groups or ():
            got = shared_field(start, group)
            if got is None:
                break
            fields[start], said = got
            names.update(((k, d, t), text) for (d, t), text in said.items())
            shared |= len(group) > 1 and {t for _d, t in group} != {"ptr", "unsigned int"} \
                or group[0][1] == ppu_lift.VEC4
        else:
            if groups:
                out[k] = (node, fields)
    return (out, loaded, names) if shared else ({}, {}, {})


def moved(n) -> tuple:
    """A pointer as (the one it is made from, the bytes added to it)."""
    n, by = unzext(n), 0
    while True:
        if n.kind == "A":
            n, by = unzext(n.args[0]), by + n.args[1]
        elif n.kind == "OP" and n.args[0] == "+" and n.args[2].kind == "K":
            n, by = unzext(n.args[1]), by + n.args[2].args[0]
        else:
            return n, by


def linked_fields(fn: Function, events, calls, rets, ptrloads, copies, vtypes) -> tuple:
    """`united_fields` for the code that follows pointers: a variable of a
    loop, or one the paths set, points to the structure its values do -
    `for (x = p->first; x; x = x->next)` -, and so do the pointers loaded
    from one field.  Returns (the structures, the pointers loaded from
    them, the names of the fields that share bytes, {base key: the key its
    structure goes by}, {that key: the bytes a round moves a pointer to it
    by}); no structure where no variable points to one."""
    every: list = []
    seen, _loaded = field_uses(events, calls, rets, ptrloads, copies, every)
    owner: dict = {}

    def find(k):
        while owner.get(k, k) != k:
            k = owner[k]
        return k

    def join(a, b) -> bool:
        a, b = find(a), find(b)
        if a != b:
            owner[b] = a
        return a != b

    steps, pointers = [], set()
    values = {v: list(vs.values()) for v, (vs, _reg) in fn.phis.items()}
    for loop in fn.loops:
        for v in loop.init:
            values.setdefault(v, [])
            values[v] += [loop.init[v], loop.update[v]]
    for v, given in sorted(values.items()):
        if vtypes.get(v) != "char *":
            continue
        mine = key(Node("V", v))
        pointers.add(mine)
        for n in given:
            base, by = moved(n)
            if base.kind == "V" and vtypes.get(base.args[0]) != "char *":
                continue
            if not by and (base.kind in ("P", "C", "G", "V") or base in ptrloads):
                join(mine, key(base))
            elif not by and key(unzext(n)) in seen:
                join(mine, key(unzext(n)))
            elif by and base.kind == "V":
                steps.append((mine, key(base), abs(by)))
    again = True
    while again:
        again, first = False, {}
        for (k, d), n in every:
            at = (find(k), d)
            if at in first:
                again = join(first[at], key(n)) or again
            first.setdefault(at, key(n))
    uses: dict = {}
    for k, (node, fields) in seen.items():
        mine = uses.setdefault(find(k), (node, {}))[1]
        for d, types in fields.items():
            mine.setdefault(d, set()).update(types)
    held = {find(k) for k in pointers} & set(uses)
    out, names = {}, {}
    for k, (node, fields) in uses.items():
        said_of, made = {}, {}
        for start, group in clusters(fields) or ():
            got = shared_field(start, group)
            if got is None:
                break
            made[start], said = got
            said_of.update(((k, d, t), text) for (d, t), text in said.items())
        else:
            if made:
                out[k] = (node, made)
                names.update(said_of)
    if not held & set(out):
        return {}, {}, {}, {}, {}
    sizes: dict = {}
    for a, b, by in steps:
        if find(a) == find(b) and find(a) in out:
            sizes[find(a)] = math.gcd(sizes.get(find(a), 0), by)
    return (out, {(find(k), d): find(key(n)) for (k, d), n in every}, names,
            {k: find(k) for k in set(seen) | set(owner) | set(owner.values())
             | {key(n) for _at, n in every}}, sizes)


def linkable(fn: Function) -> bool:
    """Whether the code reads or writes through a variable."""
    def through(n) -> bool:
        return any(m.kind == "L" and unzext(m.args[1]).kind == "V" for m in ppu_lift.nodes_in(n))
    return any(e[0] == "store" and unzext(e[2]).kind == "V"
               or any(through(a) for a in e[1:] if isinstance(a, Node))
               for evs in fn.events.values() for e in evs)


def shares_bytes(fn: Function) -> bool:
    """Whether the code reaches the same bytes of an object as more than
    one type: it then has the variants of `united_fields` too."""
    events = [e for es in fn.events.values() for e in es]
    copies = ppu_lift.struct_copies([a for e in events for a in e[1:] if isinstance(a, Node)])
    return bool(united_fields(events, [], [], KeyedSet(), copies)[0])


def union_lines(members: list, at: int) -> list[str]:
    """A field that is a union, at the offset `at`."""
    return ["union {"] + ["    %s%s%s;" % (ppu_lift.ptr_name(t), m, "[%d]" % n if n > 1 else "")
                          for m, t, n in members] + ["} f_%x;" % at]


def struct_end(fields: dict) -> tuple[int, int]:
    """(the bytes the fields of a struct take, their widest alignment)."""
    end, wide = 0, 1
    for d, t in fields.items():
        parts = [(x, n) for _m, x, n in t[1]] if t[0] == "union" else [(t, 1)]
        size = max((SIZES.get(x) or type_size(x) or ppu_lift.SIZES.get(x)) * n for x, n in parts)
        align = max(SIZES.get(x) or type_size(x) or ppu_lift.SIZES.get(x) for x, _n in parts)
        end, wide = max(end, d + size + -size % align), max(wide, align)
    return end, wide


def struct_text(structs: dict, loaded: dict, names: dict, sizes: dict = {}) -> str:
    """The declarations of the structs, the fields at their offsets, and
    of the size `sizes` gives."""
    text = "".join("struct %s;\n" % names[k] for k in sorted(structs, key=names.get))
    for k in sorted(structs, key=names.get):
        _node, fields = structs[k]
        text += "struct %s {\n" % names[k]
        at = 0
        for d in sorted(fields):
            if d < at:
                raise Unknown("a field inside the union before it")
            if d > at:
                text += "    char pad_%x[%#x];\n" % (at, d - at)
            t = fields[d]
            inner = loaded.get((k, d))
            pointer = "struct %s *" % names[inner] if inner in names else "char *"
            if t[0] == "union":
                members = [(m, pointer if x == "ptr" else x, n) for m, x, n in t[1]]
                text += "".join("    %s\n" % line for line in union_lines(members, d))
                at = d + max(type_size(x) * n for _m, x, n in t[1])
                at += -at % max(type_size(x) for _m, x, _n in t[1])
                continue
            text += "    %sf_%x;\n" % (ppu_lift.ptr_name(pointer if t == "ptr" else t), d)
            at = d + (SIZES.get(t) or ppu_lift.SIZES.get(t) or type_size(t))
        if sizes.get(k, 0) > at:
            text += "    char pad_%x[%#x];\n" % (at, sizes[k] - at)
        text += "};\n"
    return text + "\n" if text else ""


def pointer_type(n, ctx) -> str:
    """The type of a pointer value: its struct when the code names its
    fields, `char *` otherwise."""
    name = ppu_lift.struct_of(n, ctx)
    return "struct %s *" % name if name else "char *"


def block_lines(events, fn: Function, ctx, roles, ptrloads, ctype, local_mode,
                state) -> list[str]:
    """The statements of a block's loads, stores and calls; `state` counts
    the locals across the blocks."""
    body = []
    for e in events:
        if e[0] == "load":
            load = e[1]
            # a struct is copied where its first doubleword is loaded
            lines = ppu_lift.copy_lines(load, state["copies"], state["named"], ctx)
            if lines is not None:
                for line in lines:
                    ctx.emit(body, line)
                continue
            if load.args[0] in (ppu_lift.SHORTS, ppu_lift.SHORTS_ALIGNED):
                continue                # read where it is copied or handed over
            if load in ctx.local:
                continue
            if load.args[1].kind == "LK":
                wanted = True
            elif load in ptrloads or key(load) in state["held"]:
                ctx.used.add("pointers")
                wanted = local_mode != "none"
            else:
                ctx.used.add("every")
                wanted = local_mode == "all"
            if wanted:
                t = pointer_type(load, ctx) if load in ptrloads else load.args[0]
                ctx.emit(body, "%sv%d = %s;" % (ppu_lift.ptr_name(t), state["v"],
                                             ppu_lift.load_expr(load, ctx, ptype=t)))
                ctx.local[load] = "v%d" % state["v"]
                state["v"] += 1
        elif e[0] == "set":
            ctx.emit(body, "x%d = %s;" % (e[1].args[0], ppu_lift.c_expr(e[2], ctx)))
        elif e[0] == "mat":
            a = e[1]
            if a not in ctx.local:
                name = ppu_lift.struct_of(a, ctx)
                if name:
                    ctx.emit(body, "struct %s *q%d = (struct %s *)(%s + %#x);" % (
                        name, state["q"], name, ppu_lift.as_bytes(a.args[0], ctx), a.args[1]))
                else:
                    ctx.emit(body, "char *q%d = %s + %#x;" % (
                        state["q"], ppu_lift.as_bytes(a.args[0], ctx), a.args[1]))
                ctx.local[a] = "q%d" % state["q"]
                state["q"] += 1
        elif e[0] == "store":
            _, t, b, d, val = e
            ctx.emit(body, ppu_lift.store_text(t, b, d, val, ctx))
        elif e[0] == "call":
            i = e[1]
            c = fn.calls[i]
            text = ppu_lift.call_text(c, ctype[i], roles, ptrloads, ctype, ctx)
            if ctype[i] != "void":
                rt = pointer_type(Node("C", i), ctx) if ctype[i] == "char *" else ctype[i]
                ctx.emit(body, "%sr%d = %s;" % (ppu_lift.ptr_name(rt), i, text))
            else:
                ctx.emit(body, text + ";")
    return body


def render(fn: Function, plan, prepared=None) -> str | None:
    """One C variant for plan = (arities, ret_kind, local_mode, sides,
    early, cast, fields, join, the stack's choice, layout), or None when
    the plan makes no sense for the function; `fields` is "struct" when the code
    names the fields of the structs its pointers point to, "united" when it
    does so for bytes it reaches as more than one type, "cast" when it
    casts a pointer plus an offset; `join` sets a variable where the paths
    that meet before a return disagree on its value, rather than return
    from each side; the stack's choice is that of `ppu_lift.stack_layout`,
    None when the function keeps nothing on the stack; `layout` places the
    floats among the arguments, as `ppu_lift.call_args` does."""
    fn.used = set()
    try:
        return render_plan(fn, plan, prepared)
    except (Unknown, KeyError, AttributeError, StopIteration):
        return None


def unwrap(values: list, meet: list | None = None) -> tuple[list, list]:
    """The conversions every value but the constants goes through last
    (a sign or zero extension), outermost first, and the values before
    them.  With `meet`, the registers where the paths meet, path by path
    (`Function.meeting`): then what the code does to the value after the
    paths meet (`after`), down to the value one register holds there on
    every path, the variable of the meeting."""
    wrappers = []
    while True:
        ops = {(v.args[0], v.args[2] if v.args[0] == "zext" else None)
               for v in values if v.kind == "OP" and v.args[0] in ("extsw", "zext")}
        others = [v for v in values if v.kind != "K"]
        if len(ops) != 1 or not others or any(v.kind != "OP" for v in others):
            break
        op = ops.pop()
        if any((v.args[0], v.args[2] if v.args[0] == "zext" else None) != op for v in others):
            break
        wrappers.append(op)
        values = [v if v.kind == "K" else v.args[1] for v in values]
    if not meet or any(m is None for m in meet):
        return wrappers, values
    held = [[m.get(r) for m in meet] for r in sorted(set().union(*meet), key=str)
            if r[0] == "r" and all(m.get(r) is not None for m in meet)]
    held = [h for h in held if len({key(n) for n in h}) > 1]
    chain, now = [], values
    while True:
        if any(all(key(a) == key(b) for a, b in zip(now, h)) for h in held):
            return wrappers + chain, now
        step = after(now)
        if step is None:
            return wrappers, values
        chain.append(step[0])
        now = step[1]


def after(values: list) -> tuple | None:
    """What every value is made of, last: the low 32 bits of a value
    (`Z`), its low bits masked (`clrldi r3,r3,63`), or one operation the
    values differ in one operand of; and the values before it.  None
    when they do not share one."""
    if len(values) < 2:
        return None
    if all(v.kind == "Z" for v in values):
        return ("Z",), [v.args[0] for v in values]
    masks = {v.args[2].args[0] for v in values
             if v.kind == "OP" and v.args[0] == "&" and isinstance(v.args[2], Node)
             and v.args[2].kind == "K"}
    others = [v for v in values if v.kind != "K"]
    if len(masks) == 1 and others and all(
            v.kind == "OP" and v.args[0] == "&" and isinstance(v.args[2], Node)
            and v.args[2].kind == "K" for v in others):
        return ("&", masks.pop()), [v if v.kind == "K" else v.args[1] for v in values]
    v0 = values[0]
    if any(v.kind != "OP" or len(v.args) != len(v0.args) or v.args[0] != v0.args[0]
           for v in values):
        return None
    apart = [j for j in range(1, len(v0.args))
             if len({key(v.args[j]) if isinstance(v.args[j], Node) else repr(v.args[j])
                     for v in values}) > 1]
    if len(apart) != 1 or not all(isinstance(v.args[apart[0]], Node) for v in values):
        return None
    return ("op", apart[0], v0.args), [v.args[apart[0]] for v in values]


def rewrap(wrappers: list, n):
    """n under what `after` found, outermost first; the conversions
    (`unwrap`) left out."""
    for w in reversed(wrappers):
        if w[0] == "op":
            n = Node("OP", *[n if i == w[1] else a for i, a in enumerate(w[2])])
        elif w[0] == "&":
            n = Node("OP", "&", n, Node("K", w[1]))
        elif w[0] == "Z":
            n = Node("Z", n)
    return n


def peel(w, n):
    """The value under one of the wrappers `unwrap` found."""
    if w[0] == "Z":
        if n.kind != "Z":
            raise Unknown("a variable that depends on the path")
        return n.args[0]
    if w[0] == "op":
        if n.kind != "OP" or len(n.args) != len(w[2]) or n.args[0] != w[2][0]:
            raise Unknown("a variable that depends on the path")
        return n.args[w[1]]
    if n.kind == "K":
        return n
    if len(n.args) < 2:
        # a value on this path that has not the wrapper the others have
        raise Unknown("a variable that depends on the path")
    return n.args[1]


def phi_types(wrappers: list, inner: list, ret_kind, ctx, roles, pl, ctype,
              written) -> tuple[str, str]:
    """(the type of the variable, the type the function returns) for a
    value the paths disagree on."""
    made = [w for w in wrappers if w[0] in ("Z", "&", "op")]
    if made:
        # the variable holds the value where the paths meet; the function
        # returns what the code makes of it after
        first = next((v for v in inner if v.kind != "K"), None)
        var = "unsigned long long" if made[-1][0] == "&" else "int"
        if first is not None:
            got = ppu_lift.return_text(first, ret_kind, ctx, roles, pl, ctype, written)
            if got is None:
                raise Unknown("phi")
            var = got[0]
        conv = [w for w in wrappers if w not in made]
        if all(w[0] == "Z" for w in made):
            # the low word of the variable: the function returns its type
            return var, var
        if conv and conv[0][0] == "extsw":
            return var, "int"
        if conv:
            return var, "unsigned char" if conv[-1][1] == 56 else "unsigned short"
        got = ppu_lift.return_text(rewrap(made, first or inner[0]), ret_kind, ctx, roles, pl,
                                   ctype, written)
        if got is None:
            raise Unknown("phi")
        return var, got[0]
    small = [w for w in wrappers if w[0] == "zext"]
    if small:
        var = "unsigned char" if small[-1][1] == 56 else "unsigned short"
    else:
        var = "int"
        for v in inner:
            if v.kind != "K":
                got = ppu_lift.return_text(v, ret_kind, ctx, roles, pl, ctype, written)
                if got is None:
                    raise Unknown("phi")
                var = got[0]
                break
    if wrappers and wrappers[0][0] == "extsw":
        return var, "int"
    return var, var


def starts(loop: Loop, v: int) -> bool:
    """Whether a round, or the code after the loop when it may run none,
    reads the value the variable has before the loop."""
    first = set(loop.first)
    if loop.kind == "top" and loop.cond is not None:
        vids_in(loop.cond[1], first)
    return v in first or v in loop.outer and (loop.kind != "cond" or loop.middle)


def live_vars(fn: Function, nodes) -> set:
    """The variables of the loops that the values given read, with those
    their rounds read in turn.  The register of a float result, or r3, may
    go round a loop where no code reads it."""
    live, left = set(), set()
    for n in nodes:
        if isinstance(n, Node):
            vids_in(n, left)
    for v, (values, _reg) in fn.phis.items():
        if v not in fn.in_rounds:
            for n in values.values():
                vids_in(n, left)
    while left:
        v = left.pop()
        if v in live:
            continue
        live.add(v)
        if v in fn.in_rounds and v in fn.phis:
            for n in fn.phis[v][0].values():
                vids_in(n, left)
        for loop in fn.loops:
            for n in (loop.init.get(v), loop.update.get(v)):
                if n is not None:
                    vids_in(n, left)
    return live


def counters(fn: Function, events) -> dict:
    """The type of each loop variable that starts from a number and through
    which the code reaches no memory: a counter, or a sum.  A test of the
    whole register is one of an unsigned counter - the compiler knows its
    high word is clear -, and so is a logical compare."""
    found = {v for loop in fn.loops for v, i in loop.init.items() if unzext(i).kind == "K"}
    types = dict.fromkeys(found, "int")
    for e in events:
        if e[0] in ("load", "store"):
            base = e[1].args[1] if e[0] == "load" else e[2]
            while base.kind in ("A", "Z"):
                base = base.args[0]
            if base.kind == "V":
                types.pop(base.args[0], None)
        elif e[0] == "cond" and e[1].args[0] in ("lw", "d", "ld"):
            for n in e[1].args[1:]:
                while n.kind in ("A", "Z"):
                    n = n.args[0]
                if n.kind == "V" and n.args[0] in types:
                    types[n.args[0]] = "unsigned int"
    for loop in fn.loops:
        for v, n in loop.update.items():
            if v in types and ppu_lift.wide_value(n):
                types[v] = "unsigned long long"
    return types


def joined_numbers(events, calls, rets, joined: dict) -> dict:
    """{a variable paths set, or the argument it starts from (("p", i)):
    the type} of those that hold a number: compared with one, or computed
    with as one, and through which the code reaches no memory.  A value
    plus a constant is an address by default (`ppu_lift.analyse`)."""
    owner: dict = {}

    def find(x):
        while owner.setdefault(x, x) != x:
            x = owner[x]
        return x

    def name(n):
        while isinstance(n, Node) and n.kind in ("A", "Z"):
            n = n.args[0]
        if not isinstance(n, Node):
            return None
        if n.kind == "V" and n.args[0] in joined:
            return n.args[0]
        return ("p", n.args[0]) if n.kind == "P" else None

    pointers, numbers, logical = set(), set(), set()

    def walk(n):
        if not isinstance(n, Node):
            return
        if n.kind == "L":
            base = n.args[1]
            pointers.add(name(base.args[0] if isinstance(base, Node) and base.kind == "X"
                              else base))
        if n.kind == "X":
            numbers.add(name(n.args[1]))
        if n.kind == "OP" and n.args[0] in ("<<", ">>", ">>s", "*", "-", "/", "%"):
            numbers.update(map(name, n.args[1:]))
            if n.args[0] == ">>":
                logical.add(name(n.args[1]))
        for a in n.args:
            walk(a)

    for v, (values, _reg) in joined.items():
        for n in values.values():
            walk(n)
            other = name(n)
            if other is not None:
                owner[find(other)] = find(v)
            elif unzext(n).kind in ("G", "SA", "AP") or unzext(n).kind == "A" \
                    and unzext(n).args[0].kind != "OP":
                pointers.add(v)
    for e in events:
        if e[0] == "store":
            pointers.add(name(e[2].args[0] if e[2].kind == "X" else e[2]))
        if e[0] == "cond" and e[1].args[0] in ("w", "lw") and (
                e[1].args[0] == "w" and e[2] != "eq"
                or e[1].args[2].kind == "K" and e[1].args[2].args[0] not in (0, -1)):
            numbers.update(map(name, e[1].args[1:]))
            if e[1].args[0] == "lw":
                logical.update(map(name, e[1].args[1:]))
        for n in e[1:]:
            walk(n)
    for c in calls:
        for a, _f in c.get("args", ()):
            walk(a)
        if c.get("fnptr") is not None:
            pointers.add(name(c["fnptr"]))
            walk(c["fnptr"])
    for n in rets:
        walk(n)
    held = {find(v) for v in joined}
    no, yes, plain = ({find(x) for x in xs if x is not None} for xs in (pointers, numbers, logical))
    return {x: "unsigned int" if find(x) in plain else "int" for x in list(owner)
            if find(x) in held and find(x) in yes and find(x) not in no
            and not (type(x) is int and joined[x][1] == "f")}


def render_inputs(fn: Function, items, calls, ret_kind):
    """Values and types shared by renderings of the same calls and returns."""
    reg = ("r", 3) if ret_kind == "r3" else ("f", 1)
    rets, phis, phi_values = {}, {}, []
    for item in return_items(items):
        ps = fn.returns(item[1], item[2])
        if not ps:
            return None
        if ret_kind is None:
            rets[item] = None
            continue
        nodes = [p[2].get(reg) for p in ps]
        if any(n is None for n in nodes):
            return None
        nodes = [narrow(n, True) for n in nodes]
        if item[0] == "phi":
            meet = fn.meeting(item[1][0][1])
            wrappers, inner = unwrap(nodes, [meet.get(id(p)) for p in ps])
            phis[item[1][0][1]] = (wrappers, len(phis))
            phi_values += nodes
            continue
        if len({key(n) for n in nodes}) > 1:
            return None
        rets[item] = nodes[0]
    events = [e for evs in fn.events.values() for e in evs]
    # the loops: their tests read as conditions, where their variables
    # start and what a round leaves in them as the values they are
    tests = [loop.cond for loop in fn.loops if loop.cond is not None]
    counts = [loop.count[0] for loop in fn.loops if loop.count is not None]
    live = live_vars(fn, [n for e in events + tests for n in e[1:]
                          if e[0] != "set" or e[1].args[0] not in fn.in_rounds] + counts + phi_values
                     + [r for r in rets.values()]
                     + [a for c in calls for a, _f in c.get("args", ())]
                     + [c.get("fnptr") for c in calls])
    loop_values = [n for loop in fn.loops for v in loop.init if v in live
                   for n in (loop.init[v], loop.update[v])
                   if n is not loop.init[v] or starts(loop, v)] + counts
    joined = {v: x for v, x in fn.phis.items() if v not in fn.in_rounds or v in live}
    numbers = counters(fn, events + tests)
    plain = joined_numbers(events + tests, calls, list(rets.values()) + phi_values + loop_values,
                           joined) if fn.joining else None
    roles, ptrloads, ctype = ppu_lift.analyse(events + tests, calls, None,
                                              [r for r in rets.values()] + phi_values,
                                              counters=numbers if fn.loops else None, plain=plain)
    extra = []
    addresses = [("v", v) for v, (values, reg) in joined.items()
                 if reg != "f" and any(unzext(n).kind in ("A", "G") for n in values.values())
                 and v not in (plain or ())]
    roles.update(dict.fromkeys(addresses, "char *"))
    for v, (values, reg) in joined.items():
        want = "float" if reg == "f" else "ptr" if roles.get(("v", v)) == "char *" else "int"
        extra += [(n, want) for n in values.values()]
    for loop in fn.loops:
        for v in loop.init:
            if v not in live:
                continue
            reg = next(r for r, w in loop.carried.items() if w == v)
            want = "float" if reg[0] == "f" else \
                "ptr" if roles.get(("v", v)) == "char *" else "int"
            extra += [(loop.init[v], want)] * starts(loop, v) + [(loop.update[v], want)]
        if loop.count is not None:
            extra.append((loop.count[0], "unsigned int" if loop.count[1] else "int"))
    given = [unzext(n) for n in rets.values() if n is not None]
    if ret_kind == "r3" and any(
            n.kind in ("A", "G") and not ppu_lift.number(n, roles) or n.kind == "L" and n in ptrloads
            or n.kind == "V" and roles.get(("v", n.args[0])) == "char *" for n in given):
        # a pointer one path returns is one on every path
        extra += [(n, "ptr") for n in given if n.kind in ("V", "L", "C", "P")]
    if extra:
        roles, ptrloads, ctype = ppu_lift.analyse(events + tests, calls, None,
                                                  list(rets.values()) + phi_values, extra,
                                                  counters=numbers if fn.loops else None,
                                                  plain=plain)
        # a variable that holds an address on one path is a pointer on all
        roles.update(dict.fromkeys(addresses, "char *"))
    for loop in fn.loops:
        bound = loop.count[0] if loop.count is not None else None
        if bound is not None and bound.kind == "P" and roles.get(bound.args[0]) != "char *":
            roles[bound.args[0]] = "unsigned int" if loop.count[1] else "int"
    vtypes = {}
    shifted = unsigned_vars([n for e in events + tests for n in e[1:] if isinstance(n, Node)]
                            + loop_values)
    for loop in fn.loops:
        for r, v in loop.carried.items():
            # with no value to start from, the value a round leaves in it
            start = loop.update[v] if v in fn.bare else loop.init[v]
            vtypes[v] = var_type(r, v, start, roles, ptrloads, ctype)
            if v == loop.counter:
                vtypes[v] = "unsigned int" if loop.count[1] else "int"
            if v in shifted and vtypes[v] == "int":
                vtypes[v] = "unsigned int"
    for v, (values, reg) in joined.items():
        vtypes[v] = var_type((reg, 0), v, next(iter(values.values())), roles, ptrloads, ctype)
        if v in shifted and vtypes[v] == "int":
            vtypes[v] = "unsigned int"
        if plain and v in plain:
            vtypes[v] = plain[v]
    return (rets, phis, phi_values, events, tests, loop_values, roles, ptrloads, ctype, vtypes,
            held_loads(fn, calls, rets.values()), live)


def held_loads(fn: Function, calls, returned) -> set:
    """The keys of the loads whose value the code uses after a call that
    follows them on a path (`ppu_lift.held_loads`)."""
    held: set = set()
    before = {b: (set(), set()) for b in fn.blocks}
    work = list(fn.blocks)
    while work:
        b = work.pop(0)
        seen, crossed = (set(x) for x in before[b])
        ppu_lift.held_loads(fn.events.get(b, []), calls, key, seen, crossed, held)
        into = [s for s in fn.blocks[b].succ if s in before]
        if len(into) < len(fn.blocks[b].succ) or not into:
            ppu_lift.held_loads([("return", n) for n in returned], calls, key, seen, crossed, held)
        for s in into:
            if not (seen <= before[s][0] and crossed <= before[s][1]):
                before[s][0].update(seen)
                before[s][1].update(crossed)
                work.append(s)
    return held


def store_runs(fn: Function, every: bool = False) -> list[tuple[int, list]]:
    """(block, its stores) for each run of stores between the calls of the
    blocks of a function with one path, in order; with `every`, of each
    block of a function with more, by block."""
    if fn.one_path:
        blocks = [item[1] for item in fn.items if item[0] == "block"]
    elif every:
        blocks = sorted(fn.events)
    else:
        return []
    out = []
    for b in blocks:
        run: list = []
        for e in fn.events.get(b, []):
            if e[0] == "call":
                out.append((b, run))
                run = []
            elif e[0] == "store":
                run.append(e)
        out.append((b, run))
    return out


def store_orders(fn: Function, every: bool = False) -> list:
    """The orders of the stores the variants try, for a function with one
    path: {block: the order of each of its runs}, the code's own first.
    The compiler's scheduler moves stores to different fields, so that the
    source's order need not be the code's.  The natural orders come first
    (`ppu_lift.run_orders`).  With `every`, a function with more than one
    path tries them too, then one run in another order at a time (24 at
    most)."""
    runs = store_runs(fn, every)
    if not any(len(r) > 1 for _b, r in runs):
        return [None]
    stores = [r for _b, r in runs]
    if fn.one_path:
        found = ppu_lift.run_orders(stores, 24)
    else:
        found = ppu_lift.natural_sets(stores)
        own = found[0]
        for i, r in enumerate(stores):
            for p in (ppu_lift.natural_orders(r) + ppu_lift.seg_orders(len(r))) if len(r) > 1 else ():
                found.append(own[:i] + (p,) + own[i + 1:])
        found = list(dict.fromkeys(found))[:25]
    out: list = [None]
    for perms in found[1:]:
        order: dict = {}
        for (b, _r), p in zip(runs, perms):
            order.setdefault(b, []).append(p)
        out.append({b: tuple(ps) for b, ps in order.items()})
    return out


def reordered(events: list, perms) -> list:
    """The events of a block with the stores of each run between its calls
    in the orders `perms`; a run in another order than the code's has its
    other events first, in their order, then its stores."""
    out, run, seg = [], [], 0
    for e in events + [None]:
        if e is not None and e[0] != "call":
            run.append(e)
            continue
        stores = [x for x in run if x[0] == "store"]
        p = perms[seg] if seg < len(perms) else None
        if p is None or list(p) == list(range(len(stores))):
            out += run
        else:
            out += [x for x in run if x[0] != "store"] + [stores[i] for i in p]
        if e is not None:
            out.append(e)
        run, seg = [], seg + 1
    return out


def render_plan(fn: Function, plan, prepared=None) -> str | None:
    arities, ret_kind, local_mode, sides, early, cast, fields, join, choice, layout = plan[:10]
    wide_globals, wide_registers = plan[10] if len(plan) > 10 else (False, False)
    order = plan[11] if len(plan) > 11 else None
    items = fn.joined if join else fn.items
    if items is None:
        return None
    calls = [fn.calls[i] for i in range(len(fn.calls))]
    for c, n in zip(calls, arities):
        ppu_lift.set_arity(c, n, layout, wide_globals, wide_registers)
    # Branch orientation, variable placement and field spelling all reuse
    # this analysis. Bound its memory independently of the number of plans.
    signature = (fn, tuple(arities), ret_kind, join, layout, wide_globals, wide_registers)
    if prepared is not None and signature in prepared:
        inputs = prepared[signature]
    else:
        inputs = render_inputs(fn, items, calls, ret_kind)
        if prepared is not None:
            if len(prepared) >= 32:
                del prepared[next(iter(prepared))]
            prepared[signature] = inputs
    if inputs is None:
        return None
    (rets, phis, phi_values, events, tests, loop_values, roles, ptrloads, ctype, vtypes,
     held, live) = inputs
    reg = ("r", 3) if ret_kind == "r3" else ("f", 1)
    roles = roles.copy()  # a stack layout can give an argument a name and type of its own
    ctype = ctype.copy()
    pl = KeyedSet()
    for n in ptrloads:
        pl.add(n)
    ctx = ppu_lift.Ctx(pl, ctype, roles)
    ctx.wide_globals, ctx.wide_registers = wide_globals, wide_registers
    ctx.local = Keyed()
    ctx.used = fn.used
    ctx.indexes = fn.indexes
    if fields == "linked" or fn.joining:
        ctx.vtypes = vtypes
        roles["narrow"] = True          # an argument cut to a byte is one
    structs_head = ""
    if fields == "packed":
        if not fn.one_path or any(n.kind == "OP" and n.args[0] == "insert64"
                                  for r in rets.values() for n in ppu_lift.nodes_in(r)):
            return None
        ctx.field_statements = []
        ctx.overlaid_words = ppu_lift.overlaid_words(events)
    copies = ppu_lift.struct_copies(
        [a for e in events + tests for a in e[1:] if isinstance(a, Node)]
        + [a for c in calls for a, _f in c.get("args", ())]
        + [r for r in rets.values() if r is not None] + phi_values + loop_values)
    if fields == "linked":
        structs, loaded, ctx.fields, group, sizes = linked_fields(
            fn, events, calls, list(rets.values()) + phi_values + loop_values, pl, copies, vtypes)
        if not structs:
            return None
        for k, by in list(sizes.items()):
            end, wide = struct_end(structs[k][1])
            if by < end or by % wide:
                del sizes[k]            # an array of parts of it
        names = {k: "{fn}_s%d" % i
                 for i, k in enumerate(sorted(structs, key=lambda k: repr(expand(k))))}
        ctx.structs, ctx.sizes = Keyed(), {names[k]: by for k, by in sizes.items()}
        for k, one in group.items():
            if one in names:
                dict.__setitem__(ctx.structs, k, names[one])
        structs_head = struct_text(structs, loaded, names, sizes)
        ctx.key = key
        for (one, d, t), text in list(ctx.fields.items()):
            ctx.fields.update(((k, d, t), text) for k, o in group.items() if o == one)
        ctx.records = {(k, d) for k, o in group.items() if o in structs
                       for d, t in structs[o][1].items() if t == ppu_lift.VEC4}
        ctx.pointees = {(k, d): names.get(loaded.get((o, d)), "char")
                        for k, o in group.items() if o in structs
                        for d, t in structs[o][1].items() if t == "ptr"}
        vtypes = {v: pointer_type(Node("V", v), ctx) if t == "char *" else t
                  for v, t in vtypes.items()}
    elif fields in ("struct", "packed", "large-fields", "united"):
        ctx.large_fields = fields == "large-fields"
        if fields == "united":
            structs, loaded, ctx.fields = united_fields(
                events, calls, list(rets.values()) + phi_values, pl, copies)
        else:
            structs, loaded = struct_fields(events, calls, list(rets.values()) + phi_values, pl,
                                           large=ctx.large_fields)
        if not structs:
            return None
        names = {k: "{fn}_s%d" % i
                 for i, k in enumerate(sorted(structs, key=lambda k: repr(expand(k))))}
        ctx.structs = Keyed()
        for k, name in names.items():
            dict.__setitem__(ctx.structs, k, name)
        structs_head = struct_text(structs, loaded, names)
        ctx.key = key
        if fields == "united":
            ctx.records = {(k, d) for k, (_node, uses) in structs.items()
                           for d, t in uses.items() if t == ppu_lift.VEC4}
        ctx.pointees = {(k, d): names.get(loaded.get((k, d)), "char")
                        for k, (_node, uses) in structs.items() for d, t in uses.items() if t == "ptr"}
    on_stack = None
    if choice is not None:
        on_stack = ppu_lift.stack_layout(events + tests, calls,
                                         list(rets.values()) + phi_values + loop_values,
                                         fn.homes, fn.area_end, roles, pl, choice, fn.temps)
        if on_stack is None:
            return None
        ctx.stack = on_stack.stack
    ctx.copies = Keyed()
    ctx.views = ppu_lift.struct_views(events)
    state = {"v": 0, "q": 0, "copies": copies, "named": {}, "held": held}
    rtype = ["void"]
    nulls = [False]
    decisions = iter(range(1000))

    def chosen(item, matters=True) -> bool:
        """Whether the side of an `if` its branch goes to comes first;
        `matters`, whether the code is another one with the other first."""
        if case_test(item, fn.case_tests):
            return True
        d = next(decisions)
        if matters:
            fn.used.add(d)
        return sides[d] if d < len(sides) else False

    declared = {}

    def phi_value(tail, ways) -> str:
        """The value the variable of the paths' meeting takes on the way
        given."""
        wrappers, _n = phis[tail]
        nodes = [narrow(p[2].get(reg), True) for p in fn.returns((("ret", tail),), ways)]
        inner = set()
        for n in nodes:
            for w in wrappers:
                n = peel(w, n)
            inner.add((key(n), n))
        if len({k for k, _n in inner}) != 1:
            raise Unknown("a variable that depends on the path")
        return ppu_lift.c_expr_c(inner.pop()[1], ctx)

    def loop_lines(item, depth, folded) -> list[str]:
        """A loop: its variables, the loop statement, its body and what a
        round leaves in the variables; `folded` when the test that goes
        round the loop is the loop's own test."""
        loop = fn.loops[item[1]]
        pad = "    " * depth
        out = []
        once = loop.kind == "cond" and not folded and not loop.middle
        first = set(loop.first)
        if (folded or loop.kind == "top") and loop.cond is not None:
            vids_in(loop.cond[1], first)
        for v in sorted(loop.carried.values()):
            if v not in live or v == loop.counter:
                continue            # no code reads what goes round in it
            if key(loop.init[v]) == key(Node("V", v)):
                continue            # set on each path, declared with the function
            if v not in first and (once or v not in loop.outer):
                # no round reads the value it starts from, nor the code
                # after a loop that may not run
                out.append(pad + "%sx%d;" % (ppu_lift.ptr_name(vtypes[v]), v))
                continue
            out.append(pad + "%sx%d = %s;" % (ppu_lift.ptr_name(vtypes[v]), v,
                                              ppu_lift.c_expr(loop.init[v], ctx)))
        # a round reads again what it loads: a variable the code holds
        # from before the loop is not that value
        saved = ctx.local.copy()
        for b in fn.within(loop):
            for e in fn.events.get(b, []):
                if e[0] == "load" and e[1] in ctx.local:
                    dict.pop(ctx.local, key(e[1]))
        outside = ctx.local.copy()
        if loop.test_before_update:
            out.append(pad + "_Bool again%d;" % loop.n)
        if loop.kind == "ctr":
            bound, unsigned = loop.count
            i = "i%d" % loop.n if loop.counter is None else "x%d" % loop.counter
            out.append(pad + "%s %s;" % ("unsigned int" if unsigned else "int", i))
            out.append(pad + "for (%s = 0; %s < %s; %s++) {" % (i, i, ppu_lift.c_expr(bound, ctx),
                                                              i))
        elif loop.kind == "free":
            out.append(pad + "for (;;) {")
        elif folded or loop.kind == "top":
            for i in loop.test_calls:
                ctx.local[Node("C", i)] = ppu_lift.call_text(fn.calls[i], ctype[i], roles,
                                                             ptrloads, ctype, ctx)
            out.append(pad + "while (%s) {" % cond_text(loop.cond, ctx, False, cast))
            for i in loop.test_calls:
                dict.pop(ctx.local, key(Node("C", i)), None)
        else:
            out.append(pad + "do {")
        out += emit(item[2], depth + 1, False)
        if loop.test_before_update:
            if reads_again(loop.cond[1], loop, ctx):
                raise Unknown("loop condition needs the saved load")
            out.append(pad + "    again%d = %s;" %
                       (loop.n, cond_text(loop.cond, ctx, False, cast)))
        out += [pad + "    " + line for line in update_lines(loop, ctx, live)]
        ctx.local = outside             # the test of a `do` sees no variable of the round
        if (not loop.test_before_update and loop.cond is not None
                and loop.kind == "cond" and reads_again(loop.cond[1], loop, ctx)):
            raise Unknown("a test that reads again what the round read before its stores")
        if loop.kind == "cond" and not folded:
            condition = ("again%d" % loop.n if loop.test_before_update
                         else cond_text(loop.cond, ctx, False, cast))
            out.append(pad + "} while (%s);" % condition)
        else:
            out.append(pad + "}")
        ctx.local = saved
        return out

    def folds(item):
        """The loop an `if` only guards with the loop's own test, or None."""
        _, terms, fall, taken, _ways, phi = item
        if phi is not None or len(terms) != 1:
            return None
        b, sense = terms[0]
        cond = next(e for e in fn.events[b] if e[0] == "cond")
        for side_items, other, holds in ((taken, fall, True), (fall, taken, False)):
            while side_items and side_items[-1][0] == "block" \
                    and not fn.events.get(side_items[-1][1]):
                side_items = side_items[:-1]
            if any(x[0] != "block" or x[1] not in fn.skips and fn.events.get(x[1])
                   for x in other) \
                    or not side_items or side_items[-1][0] != "loop":
                continue
            if any(x[0] != "block" or any(e[0] not in ("cond", "load", "mat")
                                          for e in fn.events.get(x[1], []))
                   for x in side_items[:-1]):
                continue
            loop = fn.loops[side_items[-1][1]]
            value = cond[3] if sense == holds else not cond[3]
            if guards(loop, cond[1], cond[2], value):
                return side_items[-1]
        return None

    def no_round(item):
        """(the loop, the return after it) of an `if` with the loop's own
        test around it, whose other way returns what the loop's variables
        start with: one return after the loop.  None for another `if`."""
        _, terms, fall, taken, _ways, phi = item
        if phi is not None or len(terms) != 1:
            return None
        b, sense = terms[0]
        cond = next(e for e in fn.events[b] if e[0] == "cond")
        for inside, other, holds in ((taken, fall, True), (fall, taken, False)):
            if not (inside and other and inside[-1][0] == other[-1][0] == "return"):
                continue
            quiet = [x for x in inside[:-1] + other[:-1] if x[0] != "loop"]
            loops = [x for x in inside if x[0] == "loop"]
            if len(loops) != 1 or any(x[0] == "loop" for x in other) or any(
                    x[0] != "block" or any(e[0] not in ("cond", "load", "mat")
                                           for e in fn.events.get(x[1], [])) for x in quiet):
                continue
            loop = fn.loops[loops[0][1]]
            value, start = rets.get(inside[-1]), rets.get(other[-1])
            if not guards(loop, cond[1], cond[2], cond[3] if sense == holds else not cond[3]):
                continue
            if value is None or start is None:
                if value is start:
                    return loops[0], inside[-1]
                continue
            table = {key(Node("V", v)): n for v, n in loop.init.items()}
            if key(reckoned(substitute(value, table, set()))) == key(reckoned(start)):
                return loops[0], inside[-1]
        return None

    def ret_line(item):
        if item[0] == "phi" and ret_kind is not None:
            tail = item[1][0][1]
            if tail not in declared:
                raise Unknown("phi")
            var, ftype = declared[tail]
            if rtype[0] not in ("void", ftype):
                raise Unknown("two return types")
            rtype[0] = ftype
            made = [w for w in phis[tail][0] if w[0] in ("Z", "&", "op")]
            if not made:
                return "return rv%d;" % phis[tail][1]
            hole = Node("V", -1 - phis[tail][1])
            ctx.local[hole] = "rv%d" % phis[tail][1]
            try:
                return "return %s;" % ppu_lift.c_expr_c(rewrap(made, hole), ctx)
            finally:
                ctx.local.pop(hole, None)
        r = rets[item]
        if r is None:
            return "return;"
        got = ppu_lift.return_text(r, ret_kind, ctx, roles, pl, ctype, fn.written)
        if got is None:
            raise Unknown("return")
        if got in (("int", "0"), ("unsigned int", "0")) and rtype[0] not in ("float", "double"):
            nulls[0] = nulls[0] or got[0]   # a null pointer, or the integer zero
            return "return 0;"
        if {rtype[0], got[0]} == {"char *", "unsigned int"}:
            got = ("unsigned int", got[1])      # a pointer returned as the word it is
        elif rtype[0] not in ("void", got[0]):
            raise Unknown("two return types")
        if nulls[0] and got[0] in ("float", "double"):
            raise Unknown("two return types")
        rtype[0] = got[0]
        return "return %s;" % got[1]

    def unread(e) -> bool:
        """Whether it sets a variable of a round that no code reads."""
        return e[0] == "set" and e[1].args[0] in fn.in_rounds and e[1].args[0] not in live

    def empty(items, tail) -> bool:
        """Whether the items say nothing: no statement, and at most a
        `return;` that ends the function anyway."""
        for k, item in enumerate(items):
            if item[0] == "block":
                if any(e[0] != "cond" and not unread(e) and not (
                        e[0] == "loop" and item[1] in fn.skips)
                       for e in fn.events.get(item[1], [])):
                    return False
            elif item[0] in ("return", "phi"):
                if rets.get(item) is not None or item in phi_items \
                        or not (tail and k == len(items) - 1):
                    return False
            else:
                return False
        return True

    def side(items, depth, tail) -> list[str]:
        """A side of an `if`: its locals end with it."""
        saved = ctx.local.copy()
        out = emit(items, depth, tail)
        ctx.local = saved
        return out

    def emit(items, depth, tail) -> list[str]:
        out = []
        pad = "    " * depth
        for k, item in enumerate(items):
            last = k == len(items) - 1
            if item[0] == "block":
                b = item[1]
                evs = [e for e in fn.events.get(b, []) if e[0] != "cond"
                       and not unread(e)]
                if order and b in order:
                    evs = reordered(evs, order[b])
                out += [pad + s for s in block_lines(evs, fn, ctx, roles, pl, ctype,
                                                     local_mode, state)]
            elif item[0] in ("return", "phi"):
                if not (rets.get(item) is None and item not in phi_items and tail and last):
                    out.append(pad + ret_line(item))
            elif item[0] == "break":
                out.append(pad + "break;")
            elif item[0] == "loop":
                out += loop_lines(item, depth, False)
            elif folds(item) is not None:
                out += loop_lines(folds(item), depth, True)
            elif last and no_round(item) is not None:
                loop_item, returned = no_round(item)
                out += loop_lines(loop_item, depth, True)
                if not (rets.get(returned) is None and tail):
                    out.append(pad + ret_line(returned))
            elif item[5] is not None and ret_kind is not None:
                # the sides set the variable the return after them gives
                _, terms, fall, taken, (w_no, w_yes), phi = item
                if phi not in declared:
                    wrappers, n = phis[phi]
                    every = fn.returns((("ret", phi),), ())
                    meet = fn.meeting(phi)
                    inner = unwrap([narrow(p[2].get(reg), True) for p in every],
                                   [meet.get(id(p)) for p in every])[1]
                    declared[phi] = phi_types(wrappers, inner, ret_kind, ctx, roles, pl,
                                              ctype, fn.written)
                    out.append(pad + "%srv%d;" % (ppu_lift.ptr_name(declared[phi][0]), n))
                first_taken = chosen(item)
                parts = [(taken, w_yes), (fall, w_no)] if first_taken else \
                    [(fall, w_no), (taken, w_yes)]
                text = terms_text(terms, fn, ctx, first_taken, cast)
                for s, (part, w) in enumerate(parts):
                    out.append(pad + ("if (%s) {" % text if s == 0 else "} else {"))
                    lines = side(part, depth + 1, False)
                    if not (part and part[-1][0] == "if" and part[-1][5] == phi):
                        lines.append(pad + "    rv%d = %s;" % (phis[phi][1], phi_value(phi, w)))
                    out += lines
                out.append(pad + "}")
            else:
                _, terms, fall, taken, _ways, _phi = item
                side_tail = tail and last

                def leaves(then, other) -> bool:
                    """Whether a side leaves, and the other may follow the `if`."""
                    return bool(last and then and then[-1][0] in ("return", "break")
                                and not empty(other, side_tail))

                may_leave = leaves(taken, fall) or leaves(fall, taken)
                if may_leave:
                    fn.used.add("early")
                # an `if` with one side is written one way
                whole = (fall[:-1], taken[:-1], False) if last and same_return(fall, taken) \
                    else (fall, taken, side_tail)
                first_taken = chosen(item, may_leave and early or not (
                    empty(whole[0], whole[2]) or empty(whole[1], whole[2])))
                then, other = (taken, fall) if first_taken else (fall, taken)
                if early and leaves(then, other):
                    # if (c) { ...; return; } and the rest after it
                    text = terms_text(terms, fn, ctx, first_taken, cast)
                    out.append(pad + "if (%s) {" % text)
                    out += side(then, depth + 1, False)
                    out.append(pad + "}")
                    out += emit(other, depth, side_tail)
                    continue
                after = None
                if last and same_return(then, other):
                    # both sides end by returning one value: one return after the if
                    after, then, other, side_tail = then[-1], then[:-1], other[:-1], False
                if empty(then, side_tail):
                    if empty(other, side_tail):
                        raise Unknown("an if that does nothing")
                    then, other, first_taken = other, then, not first_taken
                text = terms_text(terms, fn, ctx, first_taken, cast)
                out.append(pad + "if (%s) {" % text)
                out += side(then, depth + 1, side_tail)
                if not empty(other, side_tail):
                    out.append(pad + "} else {")
                    out += side(other, depth + 1, side_tail)
                out.append(pad + "}")
                if after is not None:
                    out.append(pad + ret_line(after))
        return out

    def same_return(a, b) -> bool:
        """Whether two sides end with returns of one value (not none)."""
        if not (a and b and a[-1][0] == "return" and b[-1][0] == "return"):
            return False
        x, y = rets.get(a[-1]), rets.get(b[-1])
        return x is not None and y is not None and key(x) == key(y)

    phi_items = {item for item in return_items(items) if item[0] == "phi"
                 and ret_kind is not None}
    body = prune(declare_results(declare_loop_results(emit(items, 1, True), fn.loops)))
    text = "\n".join(body)
    if any(re.search(r"\bx%d\b" % v, text) for v in fn.unset):
        return None                     # a variable the paths cannot set
    apart = set(fn.phis) - {v for loop in fn.loops for v in loop.carried.values()
                            if v in fn.joined_in} | fn.bare
    body = ["    %sx%d;" % (ppu_lift.ptr_name(vtypes[v]), v) for v in sorted(apart)
            if re.search(r"\bx%d\b" % v, text)] + body
    params = ppu_lift.params_of(roles, layout)
    for i, text in enumerate(params):
        if text.startswith("char *p"):
            params[i] = pointer_type(Node("P", int(text[7:])), ctx) + text[6:]
    head = ppu_lift.head_of(events, calls, [r for r in rets.values()] + phi_values + loop_values
                            + [n for t in tests for n in t[1].args[1:]], roles, pl, ctype)
    if head is None:
        return None
    named = {int(x) for x in re.findall(r"\bx(\d+)\b", "\n".join(body))}
    if named - set(vtypes):
        return None                     # a variable no loop carries
    if ctx.structs:
        for k, name in dict.items(ctx.structs):
            k = expand(k)
            if k[0] == "G":
                g = k[1][1]
                head = head.replace("extern char g_%08X[];" % g,
                                    "extern struct %s g_%08X[];" % (name, g))
    head = structs_head + head
    if on_stack is not None:
        head = on_stack.structs + head
        body = ["    " + d for d in on_stack.decls] + body
    head = ppu_lift.struct_values_head(events, ppu_lift.copied(copies), calls, roles,
                                       "\n".join([head] + body)) \
        + ppu_lift.arrays_head(ctx) + head
    if rtype[0] == "void" and nulls[0]:
        rtype[0] = nulls[0]
    if ctx.used_word_view:
        body = ["    " + line for line in ppu_lift.WORD_VIEW] + body
    sig = "%s{fn}(%s)" % (ppu_lift.ptr_name(rtype[0]), ", ".join(params) or "void")
    code = ppu_lift.finish_arrays(head + sig + "\n{\n" + "".join(s + "\n" for s in body) + "}\n")
    if ctx.fields is not None and "struct {fn}_ivec4 {" in code and "struct {fn}_vec4 {" in code:
        code = ppu_lift.one_record(code)
    return ppu_lift.with_lookup(ppu_lift.with_halves(code), events)


DEFINES = r"^\s*(?:(?:(?!return\b)[A-Za-z_]\w*\s+)+\**)?%s(?: = (.*)| \+= (.*)| -= (.*)|\+\+|--)?;$"
CALL = re.compile(r"[A-Za-z_]\w*\s*\(")
# a local or loop variable, as a word of a line
VARIABLE = re.compile(r"\b[vx]\d+\b")


def declare_loop_results(lines, loops):
    """Give an escaping call result scope at the loop update. The lifter
    already requires each path continuing the loop to supply that value.
    Leave the call itself on precisely the path that performs it."""
    results = {n.args[0] for loop in loops for value in loop.update.values()
               for n in ppu_lift.nodes_in(value) if n.kind == "C"}
    declarations = []
    for result in sorted(results):
        name = "r%d" % result
        uses = re.compile(r"\b%s\b" % name)
        definition = re.compile(r"^( *)([A-Za-z_][\w {}*]*?[ *])%s = " % name)
        definitions = [(i, m) for i, line in enumerate(lines) if (m := definition.match(line))]
        spans = []
        for i, m in definitions:
            end = next((j for j in range(i + 1, len(lines))
                        if len(lines[j]) - len(lines[j].lstrip()) < len(m[1])), len(lines))
            spans.append((i, end))
        outside = [i for i, line in enumerate(lines) if uses.search(line)
                   and not any(lo <= i < hi for lo, hi in spans)]
        if not outside:
            continue
        if (not definitions or outside[0] < definitions[0][0]
                or len({m[2] for _, m in definitions}) != 1 or any(not re.match(r"^ *x\d+ = ", lines[i]) for i in outside)):
            raise Unknown("a call result outside its defining path")
        declarations.append("    %s%s;" % (definitions[0][1][2], name))
        for i, m in definitions:
            lines[i] = m[1] + lines[i][m.end(2):]
    return declarations + lines


def declare_results(lines: list[str]) -> list[str]:
    """The lines with each call result the code reads outside the block
    that makes the call declared first in the function: the paths meet
    after the calls, and the code goes on with the result of one."""
    results = {m.group(1) for line in lines for m in re.finditer(r"\b(r\d+) = ", line)}
    declarations = []
    for name in sorted(results, key=lambda r: int(r[1:])):
        uses = re.compile(r"\b%s\b" % name)
        definition = re.compile(r"^( *)([A-Za-z_][\w {}*]*?[ *])%s = " % name)
        definitions = [(i, m) for i, line in enumerate(lines) if (m := definition.match(line))]
        inside = set()
        for i, m in definitions:
            inside.update(range(i, next((j for j in range(i + 1, len(lines))
                                         if len(lines[j]) - len(lines[j].lstrip()) < len(m[1])),
                                        len(lines))))
        if not definitions or all(i in inside or not uses.search(line)
                                  for i, line in enumerate(lines)):
            continue
        if len({m[2] for _i, m in definitions}) != 1:
            raise Unknown("a call result of two types")
        if any(re.match(r" +(?!return\b)(?:[A-Za-z_][\w {}*]*?[ *])%s;$" % name, line)
               for line in lines):
            continue                    # declared already
        declarations.append("    %s%s;" % (definitions[0][1][2], name))
        for i, m in definitions:
            lines[i] = m[1] + lines[i][m.end(2):]
    return declarations + lines


def prune(lines: list[str]) -> list[str]:
    """The lines without the locals and loop variables nothing reads: a
    load into a local the code never uses, or a variable a loop moves on
    that neither a round nor the code after it reads, is left out, as the
    compiler leaves it out; an `else` they leave empty goes with them."""
    lines = list(lines)
    while True:
        names = {m.group(1) for line in lines
                 for m in [re.match(r"^\s*(?:(?:(?!return\b)[A-Za-z_]\w*\s+)+\**)?([vx]\d+)\b", line)]
                 if m}
        # the lines each name is a word of: a line that defines a name
        # holds it as a word, so only those lines need the definition test
        where = collections.defaultdict(set)
        for i, line in enumerate(lines):
            for word in VARIABLE.findall(line):
                where[word].add(i)
        dead = None
        for n in sorted(names):
            own = [i for i in sorted(where[n]) if re.match(DEFINES % n, lines[i])]
            if not own or len(where[n]) > len(own):
                continue
            if any(CALL.search(re.match(DEFINES % n, lines[i]).group(0).split(n, 1)[1])
                   for i in own):
                continue                # a call is kept for what it does
            dead = own
            break
        if dead is None:
            break
        lines = [line for i, line in enumerate(lines) if i not in dead]
        out = []
        for line in lines:
            if out and line.strip() == "}" and out[-1].strip() == "} else {" \
                    and len(out[-1]) - len(out[-1].lstrip()) == len(line) - len(line.lstrip()):
                out[-1] = line          # `} else {` then `}`: the `if` ends there
                continue
            out.append(line)
        lines = out
    return lines


def return_items(items) -> list:
    """Every return item of a structure."""
    out = []
    for item in items:
        if item[0] in ("return", "phi"):
            out.append(item)
        elif item[0] == "if":
            out += return_items(item[2]) + return_items(item[3])
        elif item[0] == "loop":
            out += return_items(item[2])
    return out


def var_type(r, v, init, roles, ptrloads, ctype) -> str:
    """The type of a loop's variable: a pointer when the code reads
    through it or it starts from one, else what the code makes of it."""
    if r[0] == "f":
        return "double" if init.kind == "L" and init.args[0] == "double" else "float"
    t = roles.get(("v", v))
    if t == "char *":
        return t
    inner = unzext(init)
    if inner.kind in ("A", "G") or (init.kind == "Z" and inner.kind == "C") \
            or (inner.kind == "L" and any(key(inner) == key(n) for n in ptrloads)):
        return "char *"
    if t not in (None, "load", "ptr"):
        return t
    if inner.kind == "L":
        return inner.args[0]
    if inner.kind == "P":
        return roles.get(inner.args[0], "int")
    if inner.kind == "C":
        return ctype.get(inner.args[0], "int")
    return "int"


def shape(n):
    """What a value is made of, wherever the code reads it: two loads of
    one field are the same."""
    n = unzext(n) if isinstance(n, Node) else n
    return (n.kind,) + tuple(map(shape, n.args)) if isinstance(n, Node) else n


def plain_test(cmp, bit: str, value: bool) -> tuple:
    """A test as (relation, the shapes of its sides), one for the tests
    that say the same: `0 < n` is `n > 0`, and `n != 0` for an unsigned n."""
    kind, a, b = cmp.args
    if a.kind == "K" and b.kind != "K":
        a, b, bit = b, a, {"lt": "gt", "gt": "lt"}.get(bit, bit)
    if b.kind == "K" and b.args[0] == 0 and kind in ("lw", "ld") and bit == "gt":
        bit, value = "eq", not value
    return ("" if bit == "eq" else kind, bit, value, shape(a), shape(b))


def guards(loop: Loop, cmp, bit: str, value: bool, reckon: bool = False) -> bool:
    """Whether a test the code runs the loop under (`cmp`, `bit`, `value`)
    is the loop's own: the test of the first round, on the values the
    variables start from, or the count of a counted loop not zero.  One
    that says the same with the constants reckoned - `n != 0` for
    `x < n` where x starts from 0 - counts with `reckon`, or once
    `loop.reckon` asks for it: the loop is then one whose test the code
    may write at its top or apart (`loop.apart`)."""
    kind, a, b = cmp.args
    if loop.kind == "ctr":
        bound, unsigned = loop.count
        if b.kind != "K" or b.args[0] != 0 or key(a) != key(bound):
            return False
        if unsigned:
            return kind in ("w", "lw") and (bit, value) == ("eq", False)
        return kind == "w" and (bit, value) == ("gt", True)
    if loop.test_before_update or loop.cond is None:
        return False
    table = {}
    for v, i in loop.init.items():
        table.setdefault(key(i), Node("V", v))
        table.setdefault(key(unzext(i)), Node("V", v))
    try:
        mine = ("cond", Node("CMP", kind, substitute(a, table, set()), substitute(b, table, set())),
                bit, value)
        if event_key(mine) + (value,) == event_key(loop.cond) + (loop.cond[3],):
            return True
    except Unknown:
        pass
    # the loop's test as the first round would make it, on the memory as it is
    starts = {key(Node("V", v)): i for v, i in loop.init.items()}
    first = reckoned(replaced(loop.cond[1], starts))
    if plain_test(first, loop.cond[2], loop.cond[3]) != plain_test(cmp, bit, value):
        return False
    loop.apart = True
    return reckon or loop.reckon


def reads_again(n, loop: Loop, ctx) -> bool:
    """Whether the C of a value reads again, with no variable of its own,
    a value the round read before one of its stores."""
    if not isinstance(n, Node) or n in ctx.local:
        return False
    if n.kind == "L" and key(n) in loop.early:
        return True
    return any(reads_again(a, loop, ctx) for a in n.args)


def unsigned_vars(nodes) -> set:
    """The variables a logical shift reads: unsigned."""
    out = set()

    def walk(n):
        if not isinstance(n, Node):
            return
        if n.kind == "OP" and n.args[0] == ">>":
            inner = unzext(n.args[1])
            if inner.kind == "V":
                out.add(inner.args[0])
        for a in n.args:
            walk(a)
    for n in nodes:
        walk(n)
    return out


def update_lines(loop: Loop, ctx, live: set) -> list[str]:
    """The statements that leave in the loop's variables what a round
    makes of them, each before the ones whose old value it reads."""
    if any(reads_again(u, loop, ctx) for v, u in loop.update.items() if v in live):
        raise Unknown("an update that reads again what the round read before its stores")
    left = {v: u for v, u in loop.update.items() if v in live and key(u) != key(Node("V", v))
            and v != loop.counter}
    order = []
    while left:
        ready = [v for v in sorted(left)
                 if not any(w != v and v in vids_in(left[w], set()) for w in left)]
        if not ready:
            raise Unknown("variables a round swaps")
        order.append(ready[0])
        del left[ready[0]]
    lines = []
    for v in order:
        u = loop.update[v]
        inner = unzext(u)
        step = None
        if inner.kind == "OP" and inner.args[0] == "+" and inner.args[2].kind == "K" \
                and unzext(inner.args[1]).kind == "V" and unzext(inner.args[1]).args[0] == v:
            step = inner.args[2].args[0]
        elif inner.kind == "A" and unzext(inner.args[0]).kind == "V" \
                and unzext(inner.args[0]).args[0] == v:
            step = inner.args[1]
        name = ppu_lift.struct_of(Node("V", v), ctx) if step is not None else None
        if name is not None:
            # a pointer to a structure moves by whole ones
            size = ctx.sizes.get(name)
            if not size or step % size:
                lines.append("x%d = (struct %s *)((char *)x%d %s %s);" % (
                    v, name, v, "+" if step > 0 else "-", ppu_lift.const(abs(step))))
                continue
            step //= size
        if step == 1:
            lines.append("x%d++;" % v)
        elif step is not None and step > 0:
            lines.append("x%d += %s;" % (v, ppu_lift.const(step)))
        elif step is not None:
            lines.append("x%d -= %s;" % (v, ppu_lift.const(-step)))
        else:
            lines.append("x%d = %s;" % (v, ppu_lift.c_expr(u, ctx)))
    return lines


def terms_text(terms, fn: Function, ctx, holds: bool, cast: bool) -> str:
    """The C condition under which one of the terms holds (`holds`), or
    under which none does."""
    texts = []
    for b, sense in terms:
        cond = next(e for e in fn.events[b] if e[0] == "cond")
        texts.append(cond_text(cond, ctx, negate=sense != holds, cast=cast))
    return (" || " if holds else " && ").join(texts)


def case_test(item, cases) -> bool:
    """Whether an `if` is the test of a jump table's case (`ppu_tables`):
    it becomes a `switch`, whichever side it has first."""
    return bool(cases) and all(t is not ANY and t[0] in cases for t in item[1])


def count_ifs(items, cases=()) -> int:
    n = 0
    for item in items:
        if item[0] == "if":
            n += (not case_test(item, cases)) + count_ifs(item[2], cases) + count_ifs(item[3], cases)
        elif item[0] == "loop":
            n += count_ifs(item[2], cases)
    return n


class Sides:
    """The sides of `n` tests, each test's condition as the code has it or
    inverted: the i-th set is the bits of i, the first test the highest
    bit - the order of `itertools.product((False, True), repeat=n)`,
    without the 2**n sets in memory."""

    def __init__(self, n: int):
        self.n = n

    def __len__(self) -> int:
        return 1 << self.n

    def __getitem__(self, i: int) -> tuple:
        return tuple(bool((i >> (self.n - 1 - j)) & 1) for j in range(self.n))


def with_nonzero(sizes: list[int], k: int):
    """The index tuples over choices of `sizes` values with exactly `k`
    of them off their first value, in lexicographic order."""
    if k > sum(s > 1 for s in sizes):
        return
    if not sizes:
        yield ()
        return
    for v in range(sizes[0]):
        need = k - (v > 0)
        if need < 0:
            return
        for tail in with_nonzero(sizes[1:], need):
            yield (v,) + tail


def ranked_plans(groups, sizes: list[int]):
    """(arity, index tuple) for every plan: group by group, the plans with
    the fewest choices off their first value first - a set of arities after
    the first counts as one -, then by the set of arities, then by the
    indexes.  Generated in that order, so that the variants stop at
    MAX_VARIANTS without the whole product of the choices in memory."""
    for group in groups:
        for cost in range(len(sizes) + 2):
            for a, arity in enumerate(group):
                for idx in with_nonzero(sizes, cost - (a > 0)) if cost >= (a > 0) else ():
                    yield arity, idx


def converted(n) -> bool:
    """Whether a value returned in r3 is converted last: sign extended,
    zero extended, or its low bits kept (`clrldi r3,r3,63`)."""
    if n is None:
        return False
    n = narrow(n, True)
    if n.kind != "OP":
        return False
    if n.args[0] in ("extsw", "zext"):
        return True
    return n.args[0] == "&" and isinstance(n.args[2], Node) and n.args[2].kind == "K" \
        and n.args[2].args[0] in (1, 3, 7, 15, 0xFF, 0xFFFF)


def computed(n) -> bool:
    """Whether r3 holds a variable a loop leaves, a word made of one, or
    what a logical operation gives, where the function returns; a pointer
    plus a constant may be left there by a loop that goes through memory."""
    return n is not None and (n.kind in ("Z", "V") or n.kind == "OP" and n.args[0] in (
        "&", "|", "^", "~", "<<", ">>", ">>s", "equal", "nonzero", "neg", "*"))


def constant(n) -> bool:
    """Whether a value returned in r3 is a constant the code sets."""
    return n is not None and n.kind == "K"


# what the plans of `variants` choose from; a first look at many functions
# takes the choices most matches have, `ptr`, `struct` and no cast
LOCALS = ("ptr", "none", "all")     # the values a local holds: pointers, none, all
FIELDS = ("cast", "struct")         # a field: through a cast, or of a structure
CASTS = (False, True)               # a call's result converted where it is used


def variants(fn: Function, every: bool = False, unnamed: bool = False,
             modes: tuple | None = None) -> list[tuple[str, str, str]]:
    """(key, flags, code) for each variant, at most MAX_VARIANTS; with
    `every`, the orders of the stores of a function with more than one
    path among them (`store_orders`).  A function of one path names the
    fields of its structures; one that has none to name - its code
    reaches no field, or the choice is of structures alone and it has
    several paths - is written `unnamed`, with the casts a function of
    several paths may take.  `modes` gives the ways to write a field."""
    calls = [fn.calls[i] for i in range(len(fn.calls))]
    # the words loaded and copied, whole, to an argument register
    def words(field):
        return {(c["target"], i) for c in calls for i in c.get(field, ())
                if c.get("fnptr") is None and c["target"] is not None
                and c["snap"].get(i) is not None and c["snap"][i].kind == "L"
                and c["snap"][i].args[0] == "unsigned int"}
    whole = words("copied")
    # and those loaded in the argument register through an address computed
    # there: a structure's word, or any word
    direct = words("direct") - whole
    arity_sets = ppu_lift.agreeing_arities(calls)
    more = ppu_lift.agreeing_arities(calls, True, skip=arity_sets)
    rets = [None]
    if ("r", 3) in fn.written:
        # a value every path converts before the return - `extsw r3,r3`,
        # its low bits kept -, or a constant every path sets after its
        # last call, is returned: those variants come first, in what
        # MAX_VARIANTS leaves
        given = [e[2].get(("r", 3)) for e in fn.ends if e[1][0] == "ret"]
        rets = ["r3", None] if given and all(
            converted(n) or constant(n) or fn.loops and computed(n) for n in given) \
            else [None, "r3"]
    if ("f", 1) in fn.written:
        # a float, or an integer the code converted from one; f1 holds a
        # call's float argument or result too, and says nothing against a
        # value the code sets in r3 to return it
        rets = ["r3", None, "f1"] if rets[0] == "r3" \
            else [None, "f1"] + (["r3"] if ("r", 3) in fn.written else [])
    n_if = count_ifs(fn.items, fn.case_tests)
    side_sets = Sides(n_if)
    values = [v for c in fn.calls.values() for v in list(c["snap"].values()) +
              list(c["fsnap"].values())[:c["nf"]]]
    values += [v for _w, _e, regs, _wr in fn.ends for v in regs.values() if v is not None]
    stack = ppu_lift.choices_of(fn.frame, fn.homes,
                                [e for evs in fn.events.values() for e in evs], values)
    layouts = ("pack", "after", "high") if any(c["nf"] or c["nfhi"] for c in calls)         else ("pack",)
    field_modes = ("cast",) if unnamed else ("struct",) if fn.one_path else FIELDS
    if not unnamed and shares_bytes(fn):
        field_modes = ("united",) + field_modes
    if fn.bitfields:
        field_modes += ("packed",)
    if fn.large_fields:
        field_modes += ("large-fields",)
    if modes:
        field_modes = modes
    results = [regs.get(("r", 3)) for _, _, regs, _ in fn.ends]
    wide_modes = ppu_lift.offset_modes(calls, results)
    choices = [rets, side_sets, (False, True), CASTS, LOCALS,
               field_modes, (False, True) if fn.joined else (False,), stack, layouts, wide_modes,
               store_orders(fn, every)]
    # Python's len() cannot represent all side masks for 63 or more tests.
    # ranked_plans consumes integer ranges lazily, so use their full size.
    sizes = [1 << n_if if c is side_sets else len(c) for c in choices]
    out, seen, barren = [], set(), 0
    # the variants at -O1 but the first plan's come after the others, in
    # what MAX_VARIANTS leaves of them: the functions of several paths the
    # chains match at -O1 have few plans, or match the first, and the
    # others' plans run deeper in as many variants
    later = []
    # the variants whose words are declared pointers (`pointed`), as many
    # again: they take no place from the others
    aside = []
    # those that return a pointer to a structure (`struct_result`)
    typed = []
    # and those that set an argument (`own_argument`)
    own = []
    prepared = {}
    # {the other choices: {those a render looked at: {their values: its code}}}
    rendered = {}
    # the codes whose forms are all in `seen`: most plans write one again
    formed = set()
    for arity, idx in ranked_plans((arity_sets + more,), sizes):
        if barren >= MAX_BARREN:
            break
        barren += 1
        ret, sides, early, cast, local_mode, fields, join, choice, layout, wide, order = (
            c[i] for c, i in zip(choices, idx))
        picked = {"early": early, "cast": cast, "pointers": local_mode != "none",
                  "every": local_mode == "all"}

        def looked(used: tuple, picked=picked, sides=sides) -> tuple:
            return tuple(picked[u] if type(u) is str else u < len(sides) and sides[u]
                         for u in used)

        # a plan that only differs from one rendered before by choices that
        # one never looked at gives the same code
        alike = rendered.setdefault((tuple(arity), idx[0]) + tuple(idx[5:]), {})
        code = next((codes[at] for used, codes in alike.items()
                     if (at := looked(used)) in codes), Ellipsis)
        if code is Ellipsis:
            fn.used = None
            code = render(fn, (arity, ret, local_mode, sides, early, cast, fields, join, choice,
                               layout, wide, order), prepared)
            if fn.used is not None:
                used = tuple(sorted(fn.used, key=str))
                alike.setdefault(used, {})[looked(used)] = code
        if code and fn.joining:
            code = set_once(code)
        if not code or (code, ret, choice is None) in formed:
            continue
        formed.add((code, ret, choice is None))
        first = not out and not later
        k = "%s|%s|%s|%s|%d|%d|%s|%d" % (
            ret, ",".join(map(str, arity)), local_mode,
            "".join("t" if s else "f" for s in sides), early, cast, fields, join)
        if choice is not None:
            k += "|%s%s" % ("".join(map(str, choice[0])), "+" if choice[1] else "")
        if layout != "pack":
            k += "|" + layout
        if wide[1]:
            k += "|wide-register"
        elif wide[0]:
            k += "|wide-every-global" if wide[0] == "every" else "|wide-global"
        if order:
            k += "|order:" + ";".join(",".join("".join(map(str, p)) for p in ps)
                                      for _b, ps in sorted(order.items()))
        once, apart, both, tail = hoisted(code), sequential(code), booled(code), failed(code)
        terms = termed(code)
        forms = ([(k + "|hoisted", once)] if once else []) + \
            ([(k + "|sequential", apart)] if apart else []) + [(k, code)] + \
            ([(k + "|booled", both)] if both else []) + \
            ([(k + "|failed", tail)] if tail else []) + \
            ([(k + "|terms", terms)] if terms else [])
        once = asserted(code)
        if once:
            forms += [(k + "|asserted-terms", termed(once)), (k + "|asserted", once)]
        value = tested(code)
        if value:
            forms.append((k + "|tested", value))
        held = checked(code)
        if held:
            forms.append((k + "|checked", held))
        if calls and ret == "r3":
            forms += [(kk + "|one-result", w) for kk, w in
                      ((kk, one_result(cc)) for kk, cc in forms) if w]
        if ret == "f1" and not calls and not fn.loops:
            scale = signed_scale(code)
            if scale:
                forms.append((k + "|signed-scale", scale))
        if fn.joining or fields == "linked":
            # the statements two sides share, whatever they name their locals
            once = hoisted(code, True)
            if once:
                forms.insert(0, (k + "|hoisted-names", once))
            once = asserted(code, True)
            if once:
                forms.insert(0, (k + "|asserted-reads", once))
        if whole:
            # the words handed on whole are structures in each form
            forms = [(kk + "|worded", w) if w else (kk, cc)
                     for kk, cc, w in ((kk, cc, worded(cc, whole)) for kk, cc in forms)]
        if direct:
            forms += [(kk + "|direct", w) for kk, w in
                      ((kk, worded(cc, whole | direct)) for kk, cc in forms) if w]
        if fn.loops:
            forms += [(kk + "|long-count", w) for kk, w in
                      ((kk, long_counted(cc, fn.loops)) for kk, cc in forms) if w]
            forms += [(kk + "|after", w) for kk, w in
                      ((kk, tested_after(cc)) for kk, cc in forms) if w]
            forms += [(kk + "|stepped", w) for kk, w in
                      ((kk, stepped(cc)) for kk, cc in forms) if w]
        if " << 32)" in code:
            forms += [(kk + "|paired", w) for kk, w in
                      ((kk, paired(cc)) for kk, cc in forms) if w]
        if any(c.get("pure") for c in calls):
            forms += [(kk + "|bool-result", w) for kk, w in
                      ((kk, ppu_lift.bool_results(cc)) for kk, cc in forms) if w]
            forms = [f for kk, cc in forms for f in (
                [(kk + "|got", ppu_lift.accessed(cc, calls)), (kk, cc)]) if f[1]]
            forms = [f for kk, cc in forms for f in (
                [(kk, cc), (kk + "|valid", ppu_lift.validated(cc))]) if f[1]]
        if choice is not None:
            forms += [(kk + "|returned", w) for kk, w in
                      ((kk, returned(cc)) for kk, cc in forms) if w]
        if len(own) < MAX_VARIANTS:
            forms += [(kk + "|own", w) for kk, w in
                      ((kk, own_argument(cc)) for kk, cc in forms) if w]
            forms += [(kk + "|minus", w) for kk, w in
                      ((kk, subtracted(cc)) for kk, cc in forms) if w]
            forms += [(kk + "|sum", w) for kk, w in
                      ((kk, summed(cc)) for kk, cc in forms) if w]
            forms += [(kk + "|signed", w) for kk, w in
                      ((kk, signed_words(cc)) for kk, cc in forms) if w]
        if len(aside) < MAX_VARIANTS:
            for tests in ("", "passed", "every"):
                forms += [("%s|pointed%s" % (kk, tests and "-" + tests), w) for kk, w in
                          ((kk, pointed(cc, tests)) for kk, cc in forms if "|pointed" not in kk)
                          if w]
        if ret == "r3" and len(typed) < MAX_VARIANTS:
            forms += [(kk + "|struct-result", w) for kk, w in
                      ((kk, struct_result(cc)) for kk, cc in forms) if w]
        for kk, cc in forms:
            if " u0;" in cc:
                continue                # a copy no form gives a structure
            cc = byte_sums(cc)
            for flags in ppu_lift.flag_sets(fn.fast, fn.file_toc is not None, fn.room):
                if (flags, cc) in seen:
                    continue
                seen.add((flags, cc))
                (own if OWN_FORMS.search(kk) else typed if kk.endswith("|struct-result") else aside if ASIDE.search(kk) else later if flags.startswith("-O1") and not first
                 else out).append((kk, flags, cc))
                barren = 0
                if len(out) >= MAX_VARIANTS:
                    return out + aside + typed + own
    if not modes and not out and not later and not aside and not typed and not own \
            and field_modes[0] != "cast":
        return variants(fn, every, unnamed=True)
    return out + later[:MAX_VARIANTS - len(out)] + aside + typed + own


STEP = re.compile(r"( +)(x\d+)(?:(\+\+)|(--)| ([+-])= (0x[0-9a-f]+|\d+));$")
AGAIN = re.compile(r"( +)(again\d+) = (x\d+) (!=|<) (-?(?:0x[0-9a-f]+|\d+));$")


def step_of(m) -> int:
    """The constant an update line adds to its variable."""
    return 1 if m[3] else -1 if m[4] else int(m[6], 0) * (1 if m[5] == "+" else -1)


@TEXTS
def struct_result(code: str) -> str | None:
    """The code of a function that returns a pointer to one structure on
    every path, or zero, with that pointer as its type.  The compiler
    keeps a conversion of a pointer to another type as a copy of it."""
    m = re.search(r"^char \*\{fn\}\(", code, re.M)
    if not m:
        return None
    body = code[m.start():]
    types = {name: struct for struct, name in
             re.findall(r"(struct \{fn\}_\w+) \*(\w+)(?= =|;|,|\))", body)}
    returned = {types.get(r) for r in re.findall(r"return (.*?);", body) if r != "0"}
    if len(returned) != 1 or None in returned:
        return None
    return "%s%s *%s" % (code[:m.start()], returned.pop(), body[len("char *"):])


NEGATIVE = re.compile(r" \+ -(0x[0-9a-f]+|\d+)\)")
TERMS = re.compile(r"\((?:\w+(?:->\w+)?|0x[0-9a-f]+) (?:[-+*&|^]|<<|>>) (?:\w+(?:->\w+)?|-?0x[0-9a-f]+)\)")


@TEXTS
def subtracted(code: str) -> str | None:
    """The code with each negative constant added written as a subtraction:
    the compiler regroups `a + b + -9` of unsigned numbers, not
    `a + b - 9`.  None when it adds none."""
    new = NEGATIVE.sub(r" - \1)", code)
    return new if new != code else None


UNSIGNED_WORD = re.compile(r"^(    )unsigned int (?=f_|v\d|a\[)", re.M)


@TEXTS
def signed_words(code: str) -> str | None:
    """The code with the words it loads and stores as `int`: a load says
    nothing of the sign, and the compiler regroups and orders sums of
    `unsigned int`, not those of `int`.  None when it reads none, or when
    it writes out an inline function (ppu_inline), whose types are known."""
    if "static inline " in code:
        return None
    new = UNSIGNED_WORD.sub(r"\1int ", code)
    new = new.replace("*(unsigned int const *)", "*(int const *)")
    new = new.replace("*(unsigned int *)", "*(int *)")
    return new if new != code else None


@TEXTS
def summed(code: str) -> str | None:
    """The code with the value it computes most often from the same names
    held in a variable where it is first read: `int s0 = p1 + v1;`.  None
    when it computes none twice."""
    lines = code.split("\n")
    if "{" not in lines:
        return None
    start = lines.index("{") + 1
    if any(re.match(r" *(?:for|while|do)\b", line) for line in lines[start:]):
        return None                     # a round may change what it reads
    count: dict[str, int] = {}
    for line in lines[start:]:
        for m in TERMS.finditer(line):
            count[m[0]] = count.get(m[0], 0) + 1
    for text, n in sorted(count.items(), key=lambda x: -x[1]):
        if n < 2:
            break
        at = next(i for i in range(start, len(lines)) if text in lines[i])
        names = "|".join(re.findall(r"\b[a-z]\w*", text))
        pad = re.match(" *", lines[at])[0]
        if lines[at][len(pad)] == "}" or "->" in text or any(
                re.search(r"\b(?:%s)(?:\+\+|--| [-+*/&|^<>]*= )" % names, line)
                for line in lines[at:]):
            continue
        # every use inside the block the variable is declared in
        inside = next((i for i in range(at, len(lines))
                       if len(lines[i]) - len(lines[i].lstrip()) < len(pad)), len(lines))
        if any(text in line for line in lines[inside:]):
            continue
        rest = [line.replace("(int)" + text, "s0").replace(text, "s0") for line in lines[at:]]
        kind = "unsigned int" if "(unsigned int)" + text in code else "int"
        return "\n".join(lines[:at] + [pad + "%s s0 = %s;" % (kind, text[1:-1])] + rest)
    return None


SET_FROM = re.compile(r"    (?:([A-Za-z_][\w{} ]*?[ *]+))?(x\d+) = (p\d+);$")
SET_AGAIN = re.compile(r" *(x\d+)(?:(?: = ([pv]\d+|g_[0-9A-F]+|-?(?:0x[0-9a-f]+|\d+)))?;$|\+\+|--| [-+*/&|^<>]*= )")


@TEXTS
def set_once(code: str) -> str:
    """The code without the statements that give a variable the value it
    holds: `x = p; if (c) { x = p; ... }`."""
    lines, out = code.split("\n"), []
    known: dict[str, str | None] = {}
    outer: list[tuple[dict, set]] = []
    for i, line in enumerate(lines):
        text = line.strip()
        if text.startswith("}") and outer:
            before, changed = outer.pop()
            changed |= {x for x in known if known[x] != before.get(x)}
            known = dict(before)
            if text.endswith("{"):
                outer.append((before, changed))
            else:
                known.update(dict.fromkeys(changed))
        elif text.endswith("{"):
            if re.match(r"(?:for|while|do)\b", text):
                # what the loop's body changes is not known in it
                depth = len(line) - len(line.lstrip())
                for x in lines[i + 1:]:
                    if len(x) - len(x.lstrip()) <= depth and x.strip():
                        break
                    m = SET_AGAIN.match(x)
                    if m:
                        known[m[1]] = None
            outer.append((dict(known), set()))
        m = SET_AGAIN.match(line)
        if m:
            if m[2] is not None and known.get(m[1]) == m[2]:
                continue
            known[m[1]] = m[2]
        out.append(line)
    return "\n".join(out)


@TEXTS
def own_argument(code: str) -> str | None:
    """The code with each variable that starts as an argument, which
    nothing reads once the variable changes, written as the argument:
    `x = p; if (c) { x = f(p); }` is `if (c) { p = f(p); }`.  None when
    there is no such variable."""
    lines, changed = code.split("\n"), False
    if "{" not in lines:
        return None
    start = lines.index("{")
    at = start + 1
    while at < len(lines):
        m = SET_FROM.match(lines[at])
        at += 1
        if not m:
            continue
        here, (_all, t, x, p) = at - 1, (m[0], m[1], m[2], m[3])
        declared = next((i for i in range(start + 1, len(lines))
                         if re.fullmatch(r"    [A-Za-z_][\w{} ]*?[ *]+%s;" % x, lines[i])), None)
        if t is None:
            if declared is None:
                continue
            t = lines[declared][4:lines[declared].rindex(x)]
        given = re.search(r"([(,] ?)([A-Za-z_{][\w{} ]*?[ *]+)%s(?=[,)])" % p, lines[start - 1])
        if not given:
            continue
        kinds = {t.strip(), given[2].strip()}
        if len(kinds) > 1 and not kinds <= {"int", "unsigned int"}:
            continue
        name, arg = r"\b%s\b" % x, r"\b%s\b" % p
        sets = [i for i in range(here + 1, len(lines))
                if re.match(r" *%s(?:\+\+|--| [-+*/&|^<>]*= )" % x, lines[i])]
        if any(re.search(name, line) for i, line in enumerate(lines[:here]) if i != declared):
            continue
        # from the first loop around a set on, or after the first set
        end, alone = len(lines), sets[0] if sets else None
        if sets:
            end = sets[0] + 1
            depth = len(lines[sets[0]]) - len(lines[sets[0]].lstrip())
            for i in range(sets[0] - 1, here, -1):
                d = len(lines[i]) - len(lines[i].lstrip())
                if d < depth:
                    depth = d
                    if re.match(r" *(?:for|while|do)\b", lines[i]):
                        end, alone = i, None
        if any(re.search(arg, line) for line in lines[end:]):
            continue
        body = [re.sub(name, p, line) for i, line in enumerate(lines) if i not in (here, declared)]
        body[start - 1] = body[start - 1].replace(given[0], given[1] + t + p)
        lines, changed = body, True
        at = start + 1
    return "\n".join(lines) if changed else None


@TEXTS
def tested_after(code: str) -> str | None:
    """The code with the test of a counter against a constant made on the
    value the round leaves, not on the one it starts with; None when no
    loop makes one: `for (i = 0; i < 60; i++)` compares `i` with 59 before
    it adds one, whatever the source compares."""
    lines = code.split("\n")
    changed = False
    for k, line in enumerate(lines):
        m = AGAIN.match(line)
        if not m:
            continue
        end = next((j for j in range(k, len(lines)) if lines[j] == "%s} while (%s);"
                    % (m[1][4:], m[2])), None)
        steps = [u for u in map(STEP.match, lines[k:end]) if u and u[2] == m[3]] if end else []
        if len(steps) != 1 or step_of(steps[0]) <= 0:
            continue
        lines[end] = "%s} while (%s < %s);" % (
            m[1][4:], m[3], ppu_lift.const(int(m[5], 0) + step_of(steps[0])))
        lines[k] = None
        for j in range(k):
            if lines[j] is not None and lines[j].strip() == "_Bool %s;" % m[2]:
                lines[j] = None
        changed = True
    return "\n".join(x for x in lines if x is not None) if changed else None


@TEXTS
def stepped(code: str) -> str | None:
    """The code with a loop's variable stepped where the round first reads
    its next value, `*++p`, and not at the end of the round; None when no
    round reads one."""
    lines = code.split("\n")
    changed = False
    for k in range(len(lines)):
        m = STEP.match(lines[k])
        if not m:
            continue
        pad, var, step = m[1], m[2], step_of(m)
        top = k
        while top > 0 and lines[top - 1].startswith(pad):
            top -= 1
        # the last line of a loop's body, among its updates
        if not re.match(r" *(?:do|while \(.*\)|for \(.*\)) \{$", lines[top - 1]) or not all(
                STEP.match(x) for x in itertools.takewhile(lambda x: x.startswith(pad),
                                                           lines[k:])):
            continue
        later = re.compile(r"\(%s \+ (-?(?:0x[0-9a-f]+|\d+))\)" % var)

        def after(text):
            return later.sub(lambda f: var if int(f[1], 0) == step else f[0], text)
        plain = [j for j in range(top, k) if re.search(r"\b%s\b" % var, later.sub(
            lambda f: "" if int(f[1], 0) == step else f[0], lines[j]))]
        at = plain[-1] + 1 if plain else top
        while at < k and (lines[at].startswith(pad + " ") or lines[at].startswith(pad + "}")):
            at += 1             # not within a statement
        if at >= k or not any(after(x) != x for x in lines[at:k]):
            continue
        lines[at:k + 1] = [lines[k]] + [after(x) for x in lines[at:k]]
        changed = True
    return "\n".join(lines) if changed else None


def long_counted(code: str, loops: list) -> str | None:
    """The code with the counters whose whole register a loop tests held in
    64 bits; None when it has none."""
    found = {n.args[0] for loop in loops if loop.cond is not None and loop.cond[1].args[0] == "d"
             for n in map(unzext, loop.cond[1].args[1:]) if n.kind == "V"}
    out = code
    for v in found:
        out = re.sub(r"^( +)unsigned int x%d\b" % v, r"\1long long x%d" % v, out, flags=re.M)
    return out if out != code else None


STATEMENT = re.compile(r"( *)if \(.*\) \{$")


def statements(lines: list[str], indent: int) -> list[list[str]]:
    """The statements of a side whose lines are indented by `indent`, each
    with the lines of the blocks it opens."""
    out: list[list[str]] = []
    for line in lines:
        depth = len(line) - len(line.lstrip())
        if depth == indent and not line.lstrip().startswith("}") or not out:
            out.append([line])
        else:
            out[-1].append(line)
    return out


@TEXTS
def signed_scale(code: str) -> str | None:
    """Two returns differ only in a factor of +1 or -1. Read the common
    float field once and select the factor before multiplying. Separate
    constant expressions can lose the multiply to constant folding."""
    if "-1.0f * " not in code or "\nfloat {fn}(" not in code:
        return None
    head, sep, body = code.partition("\n{\n")
    lines = body.splitlines()
    if (not sep or len(lines) != 6 or lines[2] != "    } else {"
            or lines[4:] != ["    }", "}"]):
        return None
    guard = re.fullmatch(r"    if \(((g_[0-9A-F]{8})->f_[0-9a-f]+ [!=]= 0)\) \{", lines[0])
    if not guard:
        return None
    match = re.match(r"        return \(\((-?1\.0f) \* \((" + guard[2] + r"->f_[0-9a-f]+) \+ ", lines[1])
    if not match or f"float {match[2].split('->')[1]};" not in head:
        return None
    other = "1.0f" if match[1] == "-1.0f" else "-1.0f"
    if lines[3] != lines[1].replace(match[1], other, 1):
        return None
    result = lines[1][4:].replace(match[1], "direction", 1).replace(match[2], "scale", 1)
    return (head + sep + f"    float scale = {match[2]};\n"
            f"    float direction = {guard[1]} ? {match[1]} : {other};\n"
            f"{result}\n}}\n")


def same_but_names(a: list[str], b: list[str]) -> bool:
    """Whether two runs of lines say the same but for the names of the
    locals `v<n>` each declares."""
    if a == b:
        return True
    if renumbered(a) != renumbered(b):
        return False
    one, two = "\n".join(a), "\n".join(b)
    mine, other = (set(re.findall(r"\b(v\d+) = ", x)) for x in (one, two))
    return all(x == y or x in mine and y in other
               for x, y in zip(re.findall(r"\bv\d+\b", one), re.findall(r"\bv\d+\b", two)))


@TEXTS
def hoisted(code: str, named: bool = False) -> str | None:
    """The code with the statements both sides of an `if` end with written
    once, after the `if`; None when no `if` has such statements, or when
    the first side would be left empty (the variant that puts the other
    side first writes it).  With `named`, statements that differ by the
    names of the locals they declare are the same."""
    lines = code.split("\n")
    changed = False
    i = 0
    while i < len(lines):
        m = STATEMENT.match(lines[i])
        if not m:
            i += 1
            continue
        pad = m.group(1)
        marks = [j for j in range(i + 1, len(lines))
                 if len(lines[j]) - len(lines[j].lstrip()) <= len(pad) and lines[j].strip()]
        if len(marks) < 2 or lines[marks[0]] != pad + "} else {" or lines[marks[1]] != pad + "}":
            i += 1
            continue
        e, c = marks[0], marks[1]
        then = statements(lines[i + 1:e], len(pad) + 4)
        other = statements(lines[e + 1:c], len(pad) + 4)
        k = 0
        while k < min(len(then), len(other)) and then[-1 - k] == other[-1 - k]:
            k += 1
        if named:
            k = max((n for n in range(1, min(len(then), len(other)) + 1)
                     if same_but_names([x for st in then[-n:] for x in st],
                                       [x for st in other[-n:] for x in st])), default=0)
        if k == 0 or k == len(then):
            i += 1
            continue
        tail = [line[4:] for st in then[len(then) - k:] for line in st]
        body = [line for st in then[:len(then) - k] for line in st]
        rest = [line for st in other[:len(other) - k] for line in st]
        lines[i + 1:c + 1] = body + ([pad + "} else {"] + rest if rest else []) + \
            [pad + "}"] + tail
        changed = True
    return "\n".join(lines) if changed else None


EQUALITY = re.compile(r"(p\d+) (==|!=) (-?(?:0x[0-9a-f]+|\d+))$")


def single_if(statement: list[str], pad: str) -> str | None:
    """The condition of a statement that is an `if` without an `else`, its
    first line at `pad`; None for any other statement."""
    m = STATEMENT.match(statement[0])
    if not m or m.group(1) != pad or statement[-1] != pad + "}" or \
            any(line == pad + "} else {" for line in statement):
        return None
    return statement[0][len(pad) + 4:-3]


@TEXTS
def sequential(code: str) -> str | None:
    """The code with each `if` that tests a parameter against a constant,
    and whose other side is only an `if` that tests the same parameter
    against another constant, written as two `if`s one after the other:
    the side of the first constant, its own test joined to the first one
    when it is a single `if`, then the other.  None when no `if` has that
    form, or when the first side assigns the parameter."""
    lines = code.split("\n")
    changed = False
    i = 0
    while i < len(lines):
        m = STATEMENT.match(lines[i])
        test = EQUALITY.match(lines[i][len(m.group(1)) + 4:-3]) if m else None
        if not test:
            i += 1
            continue
        pad, (param, op, value) = m.group(1), test.groups()
        marks = [j for j in range(i + 1, len(lines))
                 if len(lines[j]) - len(lines[j].lstrip()) <= len(pad) and lines[j].strip()]
        if len(marks) < 2 or lines[marks[0]] != pad + "} else {" or lines[marks[1]] != pad + "}":
            i += 1
            continue
        e, c = marks[0], marks[1]
        then, other = lines[i + 1:e], lines[e + 1:c]
        same, rest = (then, other) if op == "==" else (other, then)
        inner = statements(rest, len(pad) + 4)
        cond = single_if(inner[0], pad + "    ") if len(inner) == 1 else None
        first = re.match(r"(p\d+) == (-?(?:0x[0-9a-f]+|\d+))(?: &&|$)", cond or "")
        if not first or first.group(1) != param or first.group(2) == value or not same or \
                any(re.search(r"\b%s\b\s*(?:[-+*/%%&|^]|<<|>>)?=(?!=)" % param, line)
                    for line in same):
            i += 1
            continue
        joined = "%s == %s" % (param, value)
        body = same
        own = statements(same, len(pad) + 4)
        inner_cond = single_if(own[0], pad + "    ") if len(own) == 1 else None
        if inner_cond is not None:
            joined += " && " + ("(%s)" % inner_cond if "||" in inner_cond else inner_cond)
            body = [line[4:] for line in same[1:-1]]
        lines[i:c + 1] = [pad + "if (%s) {" % joined] + body + [pad + "}"] + \
            [line[4:] for line in rest]
        changed = True
        i += 1
    return "\n".join(lines) if changed else None


# a call whose result the code keeps in a variable
RESULT = re.compile(r"( *)[A-Za-z_][\w ]*[ *](r\d+) = (.*\(.*\));$")


@TEXTS
def booled(code: str) -> str | None:
    """The code with each `if` whose only statement is another `if` -
    after, it may be, the call whose result only that `if` tests - written
    as one test of both conditions, whose value is a `_Bool`: `a && f(a)`
    as a value, which GCC lays out as C++ does the condition of an `if`,
    the side that returns early falling through with its own copy of the
    epilogue.  None when no `if` has that form."""
    lines = code.split("\n")
    changed = False
    n = 0
    i = 0
    while i < len(lines):
        m = STATEMENT.match(lines[i])
        if not m:
            i += 1
            continue
        pad = m.group(1)
        marks = [j for j in range(i + 1, len(lines))
                 if len(lines[j]) - len(lines[j].lstrip()) <= len(pad) and lines[j].strip()]
        if not marks or lines[marks[0]] != pad + "}":
            i += 1
            continue
        c = marks[0]
        inner = statements(lines[i + 1:c], len(pad) + 4)
        call = None
        if len(inner) == 2 and len(inner[0]) == 1:
            r = RESULT.match(inner[0][0])
            if r and r.group(1) == pad + "    " and \
                    len(re.findall(r"\b%s\b" % r.group(2), code)) == 2:
                call = r
                inner = inner[1:]
        q = pad + "    "
        test = STATEMENT.match(inner[0][0]) if len(inner) == 1 else None
        body = inner[0][1:-1] if test else []
        if not test or test.group(1) != q or inner[0][-1] != q + "}" or \
                any(line.startswith(q + "}") for line in body):
            # not one `if`, or one with an else
            i += 1
            continue
        outer = lines[i][len(pad) + 4:-3]
        cond = inner[0][0][len(q) + 4:-3]
        if call:
            if not re.search(r"\b%s\b" % call.group(2), cond):
                i += 1
                continue
            cond = re.sub(r"\b%s\b" % call.group(2), lambda _m: call.group(3), cond)

        def part(t: str) -> str:
            return "(%s)" % t if "||" in t or "?" in t else t
        lines[i:c + 1] = [pad + "_Bool c%d = %s && %s;" % (n, part(outer), part(cond)),
                          pad + "if (c%d) {" % n] + [line[4:] for line in body] + [pad + "}"]
        n += 1
        changed = True
        i += 1
    return "\n".join(lines) if changed else None


def side_lines(stmt: list[str], pad: str) -> tuple[str, list[str], list[str] | None] | None:
    """The condition and the two sides of the `if` statement `stmt`, whose
    lines are indented by `pad`; the else side is None when it has none,
    and None is returned for an `else if`."""
    if stmt[-1] != pad + "}":
        return None
    cond = stmt[0][len(pad) + 4:-3]
    for j, line in enumerate(stmt):
        if line == pad + "} else {":
            return cond, stmt[1:j], stmt[j + 1:-1]
        if line.startswith(pad + "} else"):
            return None
    return cond, stmt[1:-1], None


def dedent(lines: list[str], n: int) -> list[str]:
    return [line[n:] if line.startswith(" " * n) else line.lstrip() for line in lines]


NEGATED = {"==": "!=", "!=": "==", "<": ">=", ">=": "<", ">": "<=", "<=": ">"}


def negated(cond: str) -> str:
    """The condition that holds when `cond` does not: its one comparison
    turned round, or `!(cond)`."""
    depth, tops = 0, []
    for k, ch in enumerate(cond):
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
        elif depth == 0:
            for op in ("&&", "||", "?", " == ", " != ", " >= ", " <= ", " < ", " > "):
                if cond.startswith(op, k):
                    tops.append((k, op))
                    break
    if len(tops) == 1 and tops[0][1].strip() in NEGATED:
        k, op = tops[0]
        return cond[:k] + " %s " % NEGATED[op.strip()] + cond[k + len(op):]
    return "!(%s)" % cond


def always_returns(lines: list[str], indent: int) -> bool:
    """Whether the statements `lines`, indented by `indent`, end in a
    `return` on every path."""
    stmts = statements(lines, indent)
    if not stmts:
        return False
    last = stmts[-1]
    if last[0].strip().startswith("return"):
        return True
    pad = " " * indent
    if last[0].startswith(pad + "if") and STATEMENT.match(last[0]):
        sides = side_lines(last, pad)
        if sides and sides[2] is not None:
            return always_returns(sides[1], indent + 4) and always_returns(sides[2], indent + 4)
    return False


# a variable declared, outside any block
DECLARED = re.compile(r"(?!return\b)[A-Za-z_][\w{} ]*[ *]\w+ = ")


@TEXTS
def failed(code: str) -> str | None:
    """The code with a chain of tests that all fail into one block - an
    `if` one side of which is that block and the other the next test, the
    last test's other side the code that passes them all - written as one
    value, `_Bool c0 = fail1 || fail2 ...;`, that jumps to the block, once,
    at the end of the function: `if (c0) goto e0;`, as generated bindings
    check their arguments.  The compiler lays out such a value as the
    disc does: the failure first, a test away from it after each call,
    where two `if`s, or C's `||` in the `if`, put the failure out of the
    way.  None when the function's last statement is not such a chain of
    two tests or more."""
    end = "\n" if code.endswith("\n") else ""
    lines = code[:len(code) - len(end)].split("\n")
    if "{" not in lines or lines[-1] != "}":
        return None
    start = lines.index("{") + 1
    stmts = statements(lines[start:-1], 4)
    trailing = []
    if stmts and len(stmts[-1]) == 1 and stmts[-1][0].startswith("    return"):
        trailing = stmts.pop()
    if not stmts or not stmts[-1][0].startswith("    if") or not STATEMENT.match(stmts[-1][0]):
        return None

    def inline(result, cond: str) -> str | None:
        """`cond` with the call whose result only it tests written in it."""
        if result is None:
            return cond
        name = result.group(2)
        if len(re.findall(r"\b%s\b" % name, code)) != 2 or not re.search(r"\b%s\b" % name, cond):
            return None
        return re.sub(r"\b%s\b" % name, lambda _m: result.group(3), cond, count=1)

    def walk(result, stmt: list[str], pad: str, fail: list[str] | None):
        """(the conditions of failure, the failing block, the code that
        passes them) of the chain from the `if` `stmt`, the call `result`
        before it, or None."""
        sides = side_lines(stmt, pad)
        if sides is None or sides[2] is None:
            return None
        cond, then, other = sides
        cond = inline(result, cond)
        if cond is None:
            return None
        n = len(pad) + 4
        for bad, good, fails in ((then, other, cond), (other, then, negated(cond))):
            block = dedent(bad, n)
            if fail is not None and block != fail:
                continue
            rest = statements(good, n)
            last = rest[-1][0] if rest else ""
            nxt = None
            if len(rest) in (1, 2) and last.startswith(" " * n + "if") and STATEMENT.match(last):
                r = RESULT.match(rest[0][0]) if len(rest) == 2 and len(rest[0]) == 1 else None
                if len(rest) == 1 or r and r.group(1) == " " * n:
                    nxt = walk(r, rest[-1], " " * n, block)
            if nxt is not None:
                return [fails] + nxt[0], block, nxt[2]
            if fail is not None:
                return [fails], block, dedent(good, n)
        return None

    result = RESULT.match(stmts[-2][0]) if len(stmts) >= 2 and len(stmts[-2]) == 1 else None
    if result and result.group(1) != "    ":
        result = None
    found = walk(result, stmts[-1], "    ", None)
    if found is None or len(found[0]) < 2:
        return None
    fails, block, passed = found
    if not trailing and not always_returns(passed, 0) and \
            not re.search(r"^void \{fn\}\(", code, re.M):
        return None
    out = [line for s in stmts[:-2 if result else -1] for line in s]
    out += ["    _Bool c0 = %s;" % " || ".join("(%s)" % f if "?" in f else f for f in fails),
            "    if (c0)",
            "        goto e0;",
            "    {"] + [line and "        " + line for line in passed] + ["    }"]
    if trailing:
        out += trailing
    elif not always_returns(passed, 0):
        out.append("    return;")
    if any(DECLARED.match(line) for line in block):
        # a label stands before a statement, not before a declaration
        block = ["{"] + [line and "    " + line for line in block] + ["}"]
    out += ["e0:"] + [line and "    " + line for line in block]
    if trailing and not always_returns(found[1], 0):
        out += trailing
    return "\n".join(lines[:start] + out + ["}"]) + end


def split_args(text: str) -> list[str]:
    """The arguments of a call, its text between the parentheses."""
    out, depth, start = [], 0, 0
    for k, ch in enumerate(text):
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
        elif ch == "," and depth == 0:
            out.append(text[start:k].strip())
            start = k + 1
    if text.strip():
        out.append(text[start:].strip())
    return out


LOCAL = re.compile(r"^    ((?:struct )?[^\n;=(\[]*?[ *])(l\d+);$", re.M)


@TEXTS
def returned(code: str) -> str | None:
    """The code with each local that only one callee fills - its address
    the first argument of the calls of that callee, whose result nothing
    reads, and handed to no other - read after the call as the structure
    the callee returns.  A structure comes back in memory, at an address
    the caller hands over as a hidden first argument: the compiler gives it
    a temporary slot, after the locals.  None when no local is so."""
    at = code.find("{fn}(")
    protos = {int(m.group(2), 16): split_args(m.group(3)) for m in
              re.finditer(r"^extern (.*?)\{callee:([0-9A-F]+)\}\((.*)\)", code[:at], re.M)}
    out = code
    for target, types in sorted(protos.items()):
        callee = "{callee:%X}(" % target
        body = out[out.find("{fn}("):]
        calls = re.findall(r"(?m)^ *%s&(l\d+)(?=[,)])" % re.escape(callee), body)
        if not calls or len(calls) != body.count(callee):
            continue
        kinds, ok = set(), True
        for name in set(calls):
            decl = re.search(LOCAL.pattern.replace(r"(l\d+)", "(%s)" % name), body, re.M)
            kinds.add(decl.group(1).strip() if decl else None)
            ok = ok and len(re.findall(r"&%s\b" % name, body)) == calls.count(name) \
                and not re.search(r"(?m)^ *%s(\.\w+)? = " % name, body) \
                and len(re.findall(r"\b%s\b" % name, body)) > calls.count(name) + 1
        if not ok or len(kinds) != 1 or None in kinds:
            continue
        kind = kinds.pop()
        head = ""
        new = re.sub(r"(?m)^( *)%s&(l\d+)(?:, )?" % re.escape(callee),
                     lambda m: "%s%s = %s" % (m.group(1), m.group(2), callee), body)
        if not kind.startswith("struct "):
            # a scalar: a structure of that one field
            tag = "struct {fn}_%s" % min(set(calls))
            if tag + " {" in out:
                continue
            head = "%s {\n    %sf_0;\n};\n\n" % (tag, ppu_lift.ptr_name(kind))
            for name in set(calls):
                new = re.sub(r"(?m)^    %s\b%s;$" % (re.escape(ppu_lift.ptr_name(kind)), name),
                             "    %s @%s;" % (tag, name), new)
                new = re.sub(r"(?<!@)\b%s\b(?! = \{callee)" % name, name + ".f_0", new)
                new = new.replace("@" + name, name)
            kind = tag
        front = re.sub(r"(?m)^extern (.*?)(\{callee:%X\})\((.*?)\)(?=[ ;])" % target,
                       lambda m: "extern %s %s(%s)" % (kind, m.group(2),
                                                       ", ".join(types[1:]) or "void"),
                       out[:out.find("{fn}(")])
        # the slot holds the structure alone: the room after it is free
        front = re.sub(r"(?m)^(%s \{\n(?:    .*\n)*?)    char pad_[0-9a-f]+\[\d+\];\n\};"
                       % re.escape(kind), r"\1};", front)
        out = head + front + new
    return out if out != code else None


STRUCT_POINTER = re.compile(r"\bstruct (\{fn\}_s\d+) \*(\w+)\b(?!\()")
STRUCT_BODY = re.compile(r"^struct (\{fn\}_s\d+) \{\n((?:    .*\n)*)\}", re.M)
# what a sum starts with: a name, and the fields read from it
SUM_LEFT = re.compile(r"(?<![\w>)])(\(*)(\w+(?:\)*->f_[0-9a-f]+)*)(\)*) (?=[+-] (?:0x|\())")
SUM_RIGHT = re.compile(r"(?<=\)) \+ (\w+(?:->f_[0-9a-f]+)*)(?=[);,])")


@TEXTS
def byte_sums(code: str) -> str:
    """The code with every pointer to a structure it adds bytes to cast to
    `char *`: C counts in structures there, and the offset is in bytes."""
    if "struct {fn}_s" not in code:
        return code
    fields = {tag: {field: of for of, field in STRUCT_POINTER.findall(body)}
              for tag, body in STRUCT_BODY.findall(code)}
    start = code.rfind("\n", 0, code.find("{fn}(")) + 1
    names = {name: tag for tag, name in STRUCT_POINTER.findall(code[start:])}
    names.update((name, tag) for tag, name in re.findall(
        r"^extern struct (\{fn\}_s\d+) \*(g_[0-9A-F]{8});", code[:start], re.M))

    def structure(text: str) -> bool:
        """Whether the expression is a pointer to a structure."""
        parts = text.replace("(", "").replace(")", "").split("->")
        tag = names.get(parts[0])
        for field in parts[1:]:
            tag = fields.get(tag, {}).get(field)
        return tag is not None

    def left(m):
        opened, text, closed = m.groups()
        before = body[:m.start()]
        # the parentheses the operand closes itself
        own = len(closed) + text.count(")")
        if len(opened) < own or not structure(text) or \
                re.search(r"\((?:char|unsigned int|int|unsigned long long)(?: const)? ?\*?\)\Z",
                          before + opened[:len(opened) - own]):
            return m.group(0)
        cut = len(opened) - own
        return opened[:cut] + "(char *)" + opened[cut:] + text + closed + " "

    def right(m):
        return " + (char *)" + m.group(1) if structure(m.group(1)) else m.group(0)
    body = code[start:]
    body = SUM_LEFT.sub(left, body)
    return code[:start] + SUM_RIGHT.sub(right, body)


INTEGER = r"(?:unsigned int|int)"
# a word the code reads through a cast: `*(unsigned int const *)(p0 + 0x14)`
WORD_READ = r"\*\(%s(?: const)? \*\)\((?:[^()]|\([^()]*\))*\)" % INTEGER
ZERO_TEST = re.compile(r"((?:\w+->)?\w+|%s) [!=]= 0(?![\w.])" % WORD_READ)


def callee_arguments(body: str, target: str) -> list[list[str]]:
    """The arguments of each call of `target` in the function's text."""
    out = []
    for m in re.finditer(re.escape(target) + r"\(", body):
        i, depth = m.end(), 1
        while depth:
            depth += {"(": 1, ")": -1}.get(body[i], 0)
            i += 1
        out.append(split_args(body[m.end():i - 1]))
    return out


@TEXTS
def pointed(code: str, tests: str = "") -> str | None:
    """The code with the words it uses as pointers declared so: those it
    passes where the callee takes a pointer; with `tests` "passed", those
    it tests against zero and passes, and the callee takes a pointer; with
    "every", each word it tests against zero.  The compiler takes a
    pointer to be other than zero, and says nothing of an integer: it
    keeps the code behind `if (p != 0)` in line, and moves the call behind
    `if (n != 0)` out of the way (docs/COMPILER.md).  None when no word
    changes."""
    start = code.rfind("\n", 0, code.find("{fn}(")) + 1
    head, body = code[:start], code[start:]
    protos = {m.group(1): split_args(m.group(2)) for m in re.finditer(
        r"^extern .*?(\{callee:[0-9A-F]+\})\((.*?)\)(?=[ ;])", head, re.M)}
    tested = {m.group(1) for m in ZERO_TEST.finditer(body)}
    want, taken = sorted(tested) if tests == "every" else [], set()
    for target, types in protos.items():
        for args in callee_arguments(body, target):
            if len(args) != len(types):
                continue
            for i, (arg, t) in enumerate(zip(args, types)):
                if t.endswith("*"):
                    want.append(arg)
                elif tests and arg in tested and re.fullmatch(INTEGER, t):
                    want.append(arg)
                    taken.add((target, i))
    done = set()
    while want:
        word = want.pop()
        if word in done:
            continue
        done.add(word)
        if re.search(r"(?<![\w>])%s(?:\([^()]*\))? (?:[&|^*/%%]|<<|>>) |(?:[|^*/%%-]| &|<<|>>) %s(?!\w|->)"
                     % (re.escape(word), re.escape(word)), body):
            return None                 # an operand of an integer operation
        field = re.fullmatch(r"(\w+)->(f_[0-9a-f]+)", word)
        called = re.match(r"(\{callee:[0-9A-F]+\})\(", word)
        if field:
            of = re.search(r"struct (\{fn\}_s\d+) \*%s\b" % field.group(1), code)
            if of:
                head = re.sub(r"(^struct %s \{\n(?:    .*\n)*?    )%s (%s;)" % (
                    re.escape(of.group(1)), INTEGER, field.group(2)), r"\1char *\2", head,
                    count=1, flags=re.M)
        elif re.fullmatch(r"g_[0-9A-F]{8}", word):
            head = re.sub(r"(?m)^(extern )%s (%s;)" % (INTEGER, word), r"\1char *\2", head)
        elif re.fullmatch(r"[vr]\d+", word):
            given = re.search(r"(?m)^( +)%s %s( = (.*))?;$" % (INTEGER, word), body)
            if given:
                body = "%s%schar *%s%s;%s" % (body[:given.start()], given.group(1), word,
                                              given.group(2) or "", body[given.end():])
                want += [given.group(3)] if given.group(3) else []
                want += re.findall(r"(?m)^ +%s = (.*);$" % word, body)
        elif re.fullmatch(r"p\d+", word):
            body = re.sub(r"\A([^\n]*?)\b%s (%s)(?=[,)])" % (INTEGER, word), r"\1char *\2", body)
        elif re.fullmatch(WORD_READ, word):
            body = body.replace(word, re.sub(r"\A\*\(%s( const)? \*\)" % INTEGER,
                                             lambda m: "*(char *%s*)" % ("const " if m.group(1) else ""),
                                             word))
        elif called:
            head = re.sub(r"(?m)^(extern )%s (%s\()" % (INTEGER, re.escape(called.group(1))),
                          r"\1char *\2", head)
    for target, i in sorted(taken):
        def taking(m, i=i):
            types = split_args(m.group(2))
            types[i] = "char *"
            return "%s(%s)" % (m.group(1), ", ".join(types))
        head = re.sub(r"(?m)^(extern .*?%s)\((.*?)\)(?=[ ;])" % re.escape(target), taking, head)
    return head + body if head + body != code else None


WORD_AT = re.compile(r"\*\(unsigned int const \*\)\((\w+) \+ (0x[0-9a-f]+)\)$")
WORD_ARG = re.compile(r"\*\((?:unsigned int|struct \{fn\}_word) const \*\)"
                      r"(\(\w+ \+ 0x[0-9a-f]+\))$")
HALF = r"(\*\(unsigned int const \*\)\(\w+ \+ 0x[0-9a-f]+\)|v\d+|[lu]\d+\.f_[0-9a-f]+)"
PAIR_ARG = re.compile(r"\((?:%s|\(\(unsigned long long\)%s & 0xffffffffULL\)) \| "
                      r"\(\(unsigned long long\)%s << 32\)\)" % (HALF, HALF, HALF))


@TEXTS
def paired(code: str) -> str | None:
    """The code with each argument made of two words that lie next to each
    other in memory passed as a structure of the two, by value: the
    compiler loads such a structure word by word and puts the words in
    one register.  Where the code also keeps the words on the stack, the
    argument is a copy of the structure the code read: the compiler reads
    the first in registers, the last word first, and the copy lies on the
    stack.  None when no argument is so."""
    start = code.find("{fn}(")
    head, body = code[:start], code[start:]
    held = {m.group(2): (m.group(3), m.group(0)) for m in re.finditer(
        r"(?m)^( *)unsigned int (v\d+) = (\*\(.*\));\n", body)}
    kept = {m.group(2): (m.group(3), m.group(0)) for m in re.finditer(
        r"(?m)^( *)([lu]\d+\.f_[0-9a-f]+) = (.*);\n", body)}

    def place(text: str):
        """(base, offset, whether the stack keeps it) of the word."""
        on_stack = text in kept
        if on_stack:
            text = kept[text][0]
        if text in held:
            text = held[text][0]
        m = WORD_AT.match(text)
        return (m.group(1), int(m.group(2), 16), on_stack) if m else None

    calls = []
    for m in PAIR_ARG.finditer(body):
        lo, hi = place(m.group(1) or m.group(2)), place(m.group(3))
        if lo is None or hi is None or lo[0] != hi[0] or lo[1] != hi[1] + 4:
            return None
        line = body[body.rfind("\n", 0, m.start()) + 1:m.start()]
        callee = line.rfind("{callee:")
        if callee < 0:
            return None
        target = line[callee:line.index("}", callee) + 1]
        i = len(split_args(line[callee + len(target) + 1:] + "0")) - 1
        calls.append((m, hi[0], hi[1], target, i))
    if not calls or len({c[3:] for c in calls}) != 1 \
            or body.count(calls[0][3] + "(") != len(calls):
        return None
    out, names, wholes = body, {}, set()
    for m, base, at, target, _i in calls:
        load = "*(struct {fn}_pair const *)(%s + %#x)" % (base, at)
        words = {(base, at): 0, (base, at + 4): 4}
        copies = [k for k in kept if (place(k) or ())[:2] in words]
        if copies:
            # the copy: the two fields next to each other, in the same order
            spots = {words[place(k)[:2]]: k for k in copies}
            if len(copies) != 2 or len(spots) != 2 \
                    or spots[0].split(".")[0] != spots[4].split(".")[0] \
                    or int(spots[4].split("_")[1], 16) != int(spots[0].split("_")[1], 16) + 4:
                return None
            if (base, at) in names:
                return None
            name = names.setdefault((base, at), "w%d" % (2 * len(names)))
            copy = "w%d" % (2 * len(names) - 1)
            text = "struct {fn}_pair %s = %s;\n" % (name, load)
            lines = [kept[k][1] for k in copies]
            lines += [held[v][1] for v in held if (place(v) or ())[:2] in words]
            first = min(lines, key=out.find)
            pad = first[:len(first) - len(first.lstrip())]
            at = out.rindex("\n", 0, out.index(m.group(0))) + 1
            line = out[at:out.index("\n", at)]
            before = line[:len(line) - len(line.lstrip())]
            new = line.replace(m.group(0), copy, 1)
            # the words the call hands on too, structures of one word, it
            # reads before the copy
            others = []
            start = line.index(target + "(") + len(target) + 1
            for j, arg in enumerate(split_args(line[start:line.rindex(")")])):
                load = WORD_ARG.match(arg)
                if load:
                    others.append("%sstruct {fn}_word t%d = *(struct {fn}_word const *)%s;\n"
                                  % (before, len(others), load.group(1)))
                    new = new.replace(arg, "t%d" % (len(others) - 1), 1)
                    wholes.add(j)
            out = out[:at] + "".join(others) + "%sstruct {fn}_pair %s = %s;\n" % (
                before, copy, name) + new + out[at + len(line):]
            out = out.replace(first, pad + text, 1)
            for line in lines:
                if line != first:
                    out = out.replace(line, "", 1)
            for k in copies:
                local, field = k.split(".")
                head = re.sub(r"(struct \{fn\}_%s \{\n(?:    .*\n)*?)    unsigned int %s;\n"
                              % (local, field), r"\1", head)
                if re.search(r"\b%s\.%s\b" % (local, field), out):
                    return None
        else:
            out = out.replace(m.group(0), load)
            for v in held:
                if (place(v) or ())[:2] in words:
                    out = out.replace(held[v][1], "", 1)
        if any(re.search(r"\b%s\b" % v, out) and held[v][1] not in out for v in held):
            return None                 # a word the code uses alone too
    # a local that held only the copy
    for m in re.finditer(r"struct (\{fn\}_([lu]\d+)) \{\n\};\n\n?", head):
        if re.search(r"\b%s\b(?!;)" % m.group(2), out):
            return None
        head = head.replace(m.group(0), "")
        out = out.replace("    struct %s %s;\n" % (m.group(1), m.group(2)), "")
    target, i = calls[0][3:]
    m = re.search(r"(?m)^extern .*?%s\((.*?)\)(?=[ ;])" % re.escape(target), head)
    types = split_args(m.group(1)) if m else []
    if i >= len(types):
        return None
    types[i] = "struct {fn}_pair"
    for j in wholes:
        types[j] = "struct {fn}_word"
    head = head[:m.start(1)] + ", ".join(types) + head[m.end(1):]
    if wholes and "struct {fn}_word {" not in head:
        head = "struct {fn}_word {\n    unsigned int w;\n};\n\n" + head
    return "struct {fn}_pair {\n    unsigned int f_0;\n    unsigned int f_4;\n};\n\n" + head + out


WORD_LOAD = re.compile(r"^\*\(unsigned int const \*\)(\(.*\))$")


def worded(code: str, copied) -> str | None:
    """The code with each word it loads and hands to a callee whole - an
    argument the code copied there with `mr`, at the positions `copied`,
    (callee, index) pairs - passed as a structure of one word, by value.
    The compiler hands on a word it loaded as it is only so: an `unsigned
    int`, or a 64-bit integer, it extends again once the load is behind
    it.  None when no such argument is a load, or a variable that holds
    only a load and is read only there."""
    head = code[:code.find("{fn}(")] if "{fn}(" in code else ""
    protos = {}
    for m in re.finditer(r"^extern (.*?)\{callee:([0-9A-F]+)\}\((.*)\);$", head, re.M):
        protos[int(m.group(2), 16)] = (m, split_args(m.group(3)))
    out = code
    changed = set()
    for target, i in sorted(x for x in copied if x[0] is not None):
        if target not in protos or i >= len(protos[target][1]) or \
                protos[target][1][i] != "unsigned int":
            continue
        new, ok, edits = out, True, []
        for m in re.finditer(r"\{callee:%X\}\(" % target, out[len(head):]):
            start = len(head) + m.end()
            depth, k = 1, start
            while depth:
                depth += {"(": 1, ")": -1}.get(out[k], 0)
                k += 1
            args = split_args(out[start:k - 1])
            if i >= len(args):
                ok = False
                break
            arg = args[i]
            load = WORD_LOAD.match(arg)
            if load is None:
                var = re.fullmatch(r"v\d+", arg)
                decl = re.search(r"^( *)unsigned int %s = \*\(unsigned int const \*\)(\(.*\));$"
                                 % arg, out, re.M) if var else None
                if decl is None or len(re.findall(r"\b%s\b" % arg, out)) != 2:
                    ok = False
                    break
                edits.append((decl.start(), decl.end(), "%sstruct {fn}_word %s = *(struct {fn}_word const *)%s;"
                              % (decl.group(1), arg, decl.group(2))))
            else:
                # the argument's own text, where it starts in the call
                at = start + out[start:k - 1].index(arg)
                edits.append((at, at + len(arg), "*(struct {fn}_word const *)" + load.group(1)))
        if not ok or not edits:
            continue
        for a, b, text in sorted(set(edits), reverse=True):
            new = new[:a] + text + new[b:]
        out = new
        changed.add(target)
        head = out[:out.find("{fn}(")]
        protos = {int(m.group(2), 16): (m, split_args(m.group(3)))
                  for m in re.finditer(r"^extern (.*?)\{callee:([0-9A-F]+)\}\((.*)\);$", head, re.M)}
        m, types = protos[target]
        types[i] = "struct {fn}_word"
        out = out[:m.start(3)] + ", ".join(types) + out[m.end(3):]
        head = out[:out.find("{fn}(")]
        protos = {int(mm.group(2), 16): (mm, split_args(mm.group(3)))
                  for mm in re.finditer(r"^extern (.*?)\{callee:([0-9A-F]+)\}\((.*)\);$", head, re.M)}
    if not changed:
        return None
    return "struct {fn}_word {\n    unsigned int w;\n};\n\n" + out


def joined_terms(cond: str) -> bool:
    """Whether a condition joins terms with `&&` or `||` outside any
    parentheses."""
    depth = 0
    for k, ch in enumerate(cond):
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
        elif depth == 0 and cond.startswith((" && ", " || "), k):
            return True
    return False


# the forms written besides the others, which take no place from them
OWN_FORMS = re.compile(r"\|(?:own|minus|sum|signed)\b")
ASIDE = re.compile(r"\|(?:one-result|tested|pointed|asserted|checked|valid|got|bool-result|after|stepped|long-count)")


RETURNED_TEST = re.compile(
    r"^( *)if \((.*)\) \{\n +return \(unsigned char\)([01]);\n"
    r"(?:\1\} else \{\n +return \(unsigned char\)([01]);\n\1\}\n"
    r"|\1\}\n\1return \(unsigned char\)([01]);\n)", re.M)


@TEXTS
def tested(code: str) -> str | None:
    """The code with a test whose two ways return the bytes 0 and 1 written
    as the truth value it is, held in a byte: what returning the result of
    an inline function that returns `a == b` leaves.  None when no test
    is one."""
    count = [0]

    def value(m):
        pad, cond, yes, no = m[1], m[2], m[3], m[4] or m[5]
        if yes == no:
            return m[0]
        count[0] += 1
        return "%sunsigned char b%d = %s;\n%sreturn b%d;\n" % (
            pad, count[0], cond if yes == "1" else negated(cond), pad, count[0])
    changed = RETURNED_TEST.sub(value, code)
    return changed if count[0] else None


RETURN = re.compile(r"( *)return (.*);$")
SET_RESULT = re.compile(r"(?:\(unsigned char\))?(-?(?:0x[0-9a-f]+|\d+))$")


def opposite(cond: str) -> str:
    """`negated`, but of `!(cond)`, which is `cond`."""
    inner = cond[2:-1] if cond.startswith("!(") and cond.endswith(")") else ""
    depth = 0
    for ch in inner:
        depth += (ch == "(") - (ch == ")")
        if depth < 0:
            return negated(cond)
    return inner or negated(cond)


@TEXTS
def one_result(code: str) -> str | None:
    """The code with one return, of a variable that starts as the constant
    a way returns and that the other ways set: `int z = 0; if (a) { z = 1;
    } return z;`.  The compiler keeps such a value in one register through
    the calls, and each way that sets it keeps its own copy of the return.
    None when the code has one return, returns no constant, or returns
    from within a loop."""
    lines = code.split("\n")
    if "{" not in lines or "}" not in lines[lines.index("{"):]:
        return None
    start = lines.index("{") + 1
    end = len(lines) - 1 - lines[::-1].index("}")
    values = [m[2] for m in map(RETURN.match, lines[start:end]) if m]
    constants = [SET_RESULT.match(v)[1] for v in values if SET_RESULT.match(v)]
    if len(values) < 2 or not constants or re.search(r"\bz\b", code):
        return None
    first = "0" if "0" in constants else max(constants, key=constants.count)
    kind = "unsigned char" if any(v.startswith("(unsigned char)") for v in values) else "int"
    left = [len(values)]

    def walk(body: list[str], n: int) -> list[str] | None:
        """The statements up to and with their return, None when they reach
        their end without one."""
        out = []
        found = statements(body, n)
        for k, stmt in enumerate(found):
            m = RETURN.match(stmt[0])
            if m:
                left[0] -= 1
                same = SET_RESULT.match(m[2])
                return out if same and same[1] == first else out + [
                    " " * n + "z = %s;" % (same[1] if same else m[2])]
            got = side_lines(stmt, " " * n) if STATEMENT.match(stmt[0]) else None
            if got is None or not any(RETURN.match(x) for x in stmt):
                out += stmt
                continue
            cond, then, other = got[0], got[1], got[2] or []
            rest = [" " * 4 + x if x else x for s in found[k + 1:] for x in s]
            then, other = (walk(side if ends(side) else side + rest, n + 4)
                           for side in (then, other))
            if then is None or other is None:
                return None
            if not then:
                cond, then, other = opposite(cond), other, then
            if then:
                out += [" " * n + "if (%s) {" % cond] + then
                out += [" " * n + "} else {"] + other if other else []
                out.append(" " * n + "}")
            return out
        return None

    def ends(side: list[str]) -> bool:
        """True when every way through the side returns."""
        found = statements(side, len(side[0]) - len(side[0].lstrip())) if side else []
        if not found:
            return False
        if RETURN.match(found[-1][0]):
            return True
        got = side_lines(found[-1], found[-1][0][:len(found[-1][0]) - len(found[-1][0].lstrip())]) \
            if STATEMENT.match(found[-1][0]) else None
        return bool(got and got[2]) and ends(got[1]) and ends(got[2])

    body = walk(lines[start:end], 4)
    if body is None or left[0]:
        return None
    return "\n".join(lines[:start] + ["    %s z = %s;" % (kind, first)] + body
                     + ["    return z;"] + lines[end:])


def renumbered(lines: list[str]) -> list[str]:
    """The lines with their locals `v<n>` numbered from 0 on."""
    names: dict[str, str] = {}
    return [re.sub(r"\bv\d+\b", lambda m: names.setdefault(m[0], "v%d" % len(names)), x)
            for x in lines]


LOCAL_READ = re.compile(r" *[A-Za-z_][\w ]*[ *](v\d+) = (.*);$")


@TEXTS
def asserted(code: str, reads: bool = False) -> str | None:
    """The code with each block that two tests of a chain fail into, written
    on a side of both, written once: `if (a != 0) { r = f(a); if (r == 0) {
    fail } } else { fail }` is `if (a == 0 || f(a) == 0) { fail }`, what an
    assertion of `a && f(a)` expands to.  None when no block is shared.
    With `reads`, a local only the second test or its call reads is
    written there."""
    lines = code.split("\n")
    if "{" not in lines or "}" not in lines[lines.index("{"):]:
        return None
    start = lines.index("{") + 1
    end = len(lines) - 1 - lines[::-1].index("}")
    changed = [False]

    def chained(side: list[str], n: int):
        """(the condition, the two sides) of the `if` that is all of a side
        - after, it may be, the call whose result only that `if` reads."""
        found = statements(side, n)
        while reads and len(found) > 1 and len(found[0]) == 1:
            # a local the next statement alone reads, once
            read = LOCAL_READ.match(found[0][0])
            name = read and r"\b%s\b" % read[1]
            if not read or len(re.findall(name, found[1][0])) != 1 \
                    or len(re.findall(name, "\n".join(lines))) != 2:
                break
            value = read[2] if re.fullmatch(r"[\w>.\[\]-]+", read[2]) else "(%s)" % read[2]
            found[1][0] = re.sub(name, lambda _m: value, found[1][0])
            del found[0]
        if not found or not STATEMENT.match(found[-1][0]) or len(found) > 2:
            return None
        got = side_lines(found[-1], " " * n)
        if got is None:
            return None
        cond, then, other = got
        if len(found) == 2:
            result = RESULT.match(found[0][0]) if len(found[0]) == 1 else None
            if not result or len(re.findall(r"\b%s\b" % result[2], "\n".join(lines))) \
                    != 1 + len(re.findall(r"\b%s\b" % result[2], cond)) \
                    or len(re.findall(r"\b%s\b" % result[2], cond)) != 1:
                return None
            cond = re.sub(r"\b%s\b" % result[2], lambda _m: result[3], cond)
        return cond, dedent(then, 4), dedent(other or [], 4)

    def term(cond: str) -> str:
        return "(%s)" % cond if "&&" in cond or "?" in cond else cond

    def merged(cond: str, then: list[str], other: list[str], n: int):
        for fails, block, rest in ((cond, then, other), (negated(cond), other, then)):
            got = chained(rest, n + 4) if block and rest else None
            if got is None:
                continue
            inner, yes, no = got
            for fails2, block2, passed in ((inner, yes, no), (negated(inner), no, yes)):
                if renumbered(block2) == renumbered(block):
                    changed[0] = True
                    return "%s || %s" % (term(fails), term(fails2)), block, passed
        return None

    def walk(body: list[str], n: int) -> list[str]:
        out = []
        for stmt in statements(body, n):
            got = side_lines(stmt, " " * n) if STATEMENT.match(stmt[0]) else None
            if got is None:
                out += stmt             # a loop's body stays as it is
                continue
            cond, then, other = got[0], walk(got[1], n + 4), walk(got[2] or [], n + 4)
            once = merged(cond, then, other, n)
            while once:
                cond, then, other = once
                once = merged(cond, then, other, n)
            out += [" " * n + "if (%s) {" % cond] + then
            out += [" " * n + "} else {"] + other if other else []
            out.append(" " * n + "}")
        return out

    body = walk(lines[start:end], 4)
    return "\n".join(lines[:start] + body + lines[end:]) if changed[0] else None


def last_term(cond: str) -> tuple[str | None, str]:
    """(the terms before the last, the last one) of terms joined by `&&`."""
    depth, at = 0, None
    for k, ch in enumerate(cond):
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
        elif depth == 0 and cond.startswith(" && ", k):
            at = k
        elif depth == 0 and cond.startswith(" || ", k):
            return None, cond
    return (None, cond) if at is None else (cond[:at], cond[at + 4:])


@TEXTS
def checked(code: str) -> str | None:
    """The code with a test of a value and of a call that takes it, both
    failing into the same code, held in one variable: `_Bool t = 0; if (a
    != 0) { t = f(a) != 0; } if (t) { ... }` is what an inline function
    `is(a) { if (!a) return 0; return f(a); }` leaves, and the compiler
    lays out the failure where that function returns 0.  None when the
    code has no such pair of tests."""
    lines = code.split("\n")
    if "{" not in lines or "}" not in lines[lines.index("{"):]:
        return None
    start = lines.index("{") + 1
    end = len(lines) - 1 - lines[::-1].index("}")
    count = [0]

    def pair(cond: str, then: list[str], other: list[str], n: int) -> list[str] | None:
        """The statements for one `if`, its sides indented by n + 4."""
        for holds, side, fail in ((cond, then, other), (negated(cond), other, then)):
            found = statements(side, n + 4) if side else []
            if len(found) != 2 or len(found[0]) != 1 or not STATEMENT.match(found[1][0]):
                continue
            result, got = RESULT.match(found[0][0]), side_lines(found[1], " " * (n + 4))
            if not result or got is None:
                continue
            name = r"\b%s\b" % result[2]
            if len(re.findall(name, code)) != 2 or len(re.findall(name, got[0])) != 1:
                continue
            test = re.sub(name, lambda _m: result[3], got[0])
            yes, no = dedent(got[1], 4), dedent(got[2] or [], 4)
            if renumbered(no) == renumbered(fail):
                passed = yes
            elif renumbered(yes) == renumbered(fail):
                test, passed = negated(test), no
            else:
                continue
            before, last = last_term(holds)
            if before is not None and fail or joined_terms(last):
                continue
            pad = " " * (n if before is None else n + 4)
            t = "t%d" % count[0]
            count[0] += 1
            out = [pad + "_Bool %s = 0;" % t, pad + "if (%s) {" % last,
                   pad + "    %s = %s;" % (t, test), pad + "}"]
            if before is not None:
                passed = ["    " + x for x in passed]
            if passed:
                out += [pad + "if (%s) {" % t] + passed
                out += [pad + "} else {"] + fail if fail else []
            else:
                out += [pad + "if (!%s) {" % t] + fail
            out.append(pad + "}")
            if before is not None:
                out = [" " * n + "if (%s) {" % before] + out + [" " * n + "}"]
            return out
        return None

    def walk(body: list[str], n: int) -> list[str]:
        out = []
        for stmt in statements(body, n):
            got = side_lines(stmt, " " * n) if STATEMENT.match(stmt[0]) else None
            if got is None:
                out += stmt
                continue
            cond, then, other = got[0], walk(got[1], n + 4), walk(got[2] or [], n + 4)
            new = pair(cond, then, other, n)
            if new is None:
                new = [" " * n + "if (%s) {" % cond] + then
                new += [" " * n + "} else {"] + other if other else []
                new.append(" " * n + "}")
            out += new
        return out

    body = walk(lines[start:end], 4)
    return "\n".join(lines[:start] + body + lines[end:]) if count[0] else None


@TEXTS
def termed(code: str) -> str | None:
    """The code with the condition of each `if` that joins tests with `&&`
    or `||` held first in a variable, `_Bool tN = a && b; if (tN)`: the
    compiler keeps such a value - a C++ `bool` the same - and lays out the
    tests otherwise than `a && b` written in the `if`, in C as in C++.
    None when no `if` joins tests."""
    out, n = [], 0
    for line in code.split("\n"):
        m = STATEMENT.match(line)
        cond = line[len(m.group(1)) + 4:-3] if m else ""
        if m and joined_terms(cond):
            out += [m.group(1) + "_Bool t%d = %s;" % (n, cond), m.group(1) + "if (t%d) {" % n]
            n += 1
        else:
            out.append(line)
    return "\n".join(out) if n else None


def protected_callback(fn, known, elf):
    """Recover a linked handler on the stack around an indirect call.

    The first argument of the known returns-twice routine points just
    beyond the saved link. Derive the context length from the status
    store. Other registers saved across the call are parameter spills,
    not fields of the context or additional arguments to the call.
    """
    if not known or len(fn.calls) != 2 or len(fn.ends) != 2 or fn.loops:
        return None
    save, invoke = sorted(fn.calls.values(), key=lambda c: c["at"])
    callee = save["target"]
    if callee is None or invoke["target"] is not None or save["tail"] or invoke["tail"]:
        return None
    if callee not in known and ppu_arity.resolve(elf, callee) not in known:
        return None
    address = save["snap"].get(0)
    if address is None or address.kind != "SA":
        return None
    link = address.args[0] - 4
    # Only the zero edge invokes the callback. Both paths must rejoin
    # at the restoration, and both return the signed status word.
    entry = fn.entry
    if (len(fn.blocks) != 3 or fn.blocks[entry].term[0] != "cond"
            or len(fn.blocks[entry].succ) != 2):
        return None
    events = fn.events[entry]
    expect = ("cond", Node("CMP", "w", Node("C", save["id"]), Node("K", 0)), "eq", False)
    if not events or event_key(events[-1]) != event_key(expect):
        return None
    # The successors are fall-through and taken. event_key deliberately
    # ignores the sense of the branch, so select the zero edge here.
    zero = int(events[-1][3])
    action, restore = fn.blocks[entry].succ[zero], fn.blocks[entry].succ[1 - zero]
    if action not in fn.blocks or restore not in fn.blocks:
        return None
    if (fn.events[action] != [("call", invoke["id"])]
            or fn.blocks[action].succ != [restore] or fn.blocks[restore].term != ("ret",)):
        return None
    if [e for e in events if e[0] == "call"] != [("call", save["id"])]:
        return None
    before, after = events[:events.index(("call", save["id"]))], fn.events[restore]
    if (any(e[0] != "load" for e in events[len(before)+1:-1])
            or any(e[0] not in ("load", "store") for e in before + after)):
        return None
    homes = {}
    state_slot = previous = status = None
    for event in before:
        if event[0] == "load":
            continue
        _, kind, base, offset, value = event
        if kind != "unsigned int":
            return None
        if base.kind == "SB":
            if value.kind == "P":
                homes[value.args[0]] = offset
            elif value.kind == "K" and value.args == (0,):
                status = offset
            elif value.kind == "L" and offset == link:
                previous = value
            else:
                return None
        elif (ppu_lift.same_value(base, Node("Z", Node("P", 0)))
              and value.kind == "SA" and value.args == (link,)):
            state_slot = offset
        else:
            return None
    if (set(homes) != {0, 1, 2} or len(set(homes.values())) != 3
            or sum(e[0] == "store" for e in before) != 6
            or state_slot is None or state_slot <= 0 or state_slot % 4
            or status is None or status - link < 8 or (status - link) % 4
            or link % 4 or link < -fn.frame or status + 4 > min(homes.values())
            or any(h % 4 or h >= 0 for h in homes.values())
            or not ppu_lift.same_value(previous, Node("L", "unsigned int",
                                                       Node("Z", Node("P", 0)), state_slot))):
        return None

    def reload_at(node, offset):
        return ppu_lift.same_value(node, Node("L", "unsigned int", Node("SB"), offset))

    if not (reload_at(invoke["fnptr"], homes[1]) and reload_at(invoke["snap"].get(0), homes[0])
            and reload_at(invoke["snap"].get(1), homes[2])):
        return None
    stores = [e for e in after if e[0] == "store"]
    if (len(stores) != 1 or stores[0][1] != "unsigned int" or stores[0][3] != state_slot
            or not reload_at(stores[0][2], homes[0]) or not reload_at(stores[0][4], link)):
        return None
    for _, _, regs, _ in fn.ends:
        value = regs.get(("r", 3))
        if (value is None or value.kind != "OP" or value.args[0] != "extsw"
                or not reload_at(value.args[1], status)):
            return None
    words = (status - link - 4) // 4
    return f"""struct {{fn}}_link {{
    struct {{fn}}_link *previous;
    unsigned int context[{words}];
    volatile int status;
}};
struct {{fn}}_state {{
    char prefix[{state_slot}];
    struct {{fn}}_link *handler;
}};

extern int {{callee:{callee:X}}}(unsigned int *) __attribute__((returns_twice));

int {{fn}}(struct {{fn}}_state *state, void (*run)(struct {{fn}}_state *, void *), void *data)
{{
    struct {{fn}}_link current;
    current.status = 0;
    current.previous = state->handler;
    state->handler = &current;
    if ({{callee:{callee:X}}}(current.context) == 0) {{
        run(state, data);
    }}
    state->handler = current.previous;
    return current.status;
}}
"""


def lift_variants(rows: list, address: int, target: ppu_lift.Target,
                  orders: bool = False) -> tuple[Function | None, list[tuple[str, str, str]]]:
    """The lifted function and its variants (`first_variants`), with the
    forms of the second compiler when it is the target's."""
    whole = rows
    try:
        rows, tables = ppu_tables.expanded(rows, address)
    except Unknown:
        return None, []
    rows = ppu_signed.signed_bytes(rows, address)
    fn, found = first_variants(rows, address, target, orders)
    for way in ppu_zeros.float_zeros(rows, address) if fn is not None else ():
        found += [(k + "|float-zero", flags, code) for k, flags, code in
                  first_variants(way, address, target, orders)[1]]
    found = ppu_signs.with_signs(ppu_records.with_records(found))
    if hasattr(target, "makes"):
        found = ppu_handles.with_handles(found, target.makes)
    found = ppu_switch.with_switches(ppu_blocks.with_blocks(found))
    if tables and fn is not None:
        with_tables(fn, whole, tables, target)
        # only a `switch` makes a jump table
        found = [(k, flags, new) for k, flags, code in found
                 if (new := ppu_tables.labelled(code, tables)) is not None]
    if found and getattr(target, "compiler", None) == ppu_second.COMPILER:
        found = ppu_second.with_second(found, rows)
    return fn, ppu_cxx.with_cplusplus(
        ppu_returns.with_returns(found, getattr(target, "returns", None)))


def with_tables(fn: Function, rows: list, tables: list, target: ppu_lift.Target) -> None:
    """The TOC entries of the function's jump tables, with those it reads."""
    if fn.base is None:
        fn.base = target.bases.get(fn.address)
    if fn.base is not None:
        fn.slots = ppu_tables.slots(rows, fn.base, fn.slots, tables)


def read(rows: list, address: int, target: ppu_lift.Target) -> tuple[Function, bool]:
    """(the function, whether the copies of a loop's code before it are
    folded into the loop): when it reads no other way, or when the loop as
    it is has no test of its own or a way out in the middle - the compiler
    copies the tests such a loop starts with before it."""
    fn = None
    try:
        fn = Function(rows, address, target)
        if not any(loop.free or loop.broken for loop in fn.loops):
            return fn, False
    except (Unknown, KeyError, ValueError, IndexError):
        pass
    try:
        KEYED.clear()
        return Function(rows, address, target, folded=True), True
    except (Unknown, KeyError, ValueError, IndexError):
        if fn is None:
            for fold in (False, True):
                try:
                    KEYED.clear()
                    return Function(rows, address, target, folded=fold, joining=True), fold
                except (Unknown, KeyError, ValueError, IndexError):
                    pass
            raise
    KEYED.clear()
    return Function(rows, address, target), False


def function(rows: list, address: int, target: ppu_lift.Target) -> Function:
    """The lifted function, as `lift_variants` reads it: with the copies of
    a loop's code folded into it when it reads no other way."""
    whole = rows
    rows, tables = ppu_tables.expanded(rows, address)
    rows = ppu_signed.signed_bytes(rows, address)
    fn, _folded = read(rows, address, target)
    if tables:
        with_tables(fn, whole, tables, target)
    return fn


def first_variants(rows: list, address: int, target: ppu_lift.Target,
                   orders: bool = False) -> tuple[Function | None, list[tuple[str, str, str]]]:
    """The lifted function and its variants; (None, []) when the module
    gives up.  With `orders`, only the variants that put the stores of a
    run in another order than the code's - one run at a time, for a
    function with more than one path -, of the MAX_VARIANTS the lifter
    tries with them."""
    KEYED.clear()
    INTERNED.clear()
    STRUCTURES.clear()
    try:
        fn, folded = read(rows, address, target)
    except (Unknown, KeyError, ValueError, IndexError):
        return None, []
    finally:
        KEYED.clear()
    try:
        found = ppu_lift.with_record_returns(variants(fn, orders))
        if fn.joining:
            found = [(v[0] + "|meeting",) + tuple(v[1:]) for v in found]
        if any(loop.apart for loop in fn.loops):
            # the test before a loop as the loop's own test
            KEYED.clear()
            seen = {(flags, code) for _k, flags, code in found}
            for loop in fn.loops:
                loop.reckon = True
            wider = [(v[0] + "|while",) + tuple(v[1:])
                     for v in ppu_lift.with_record_returns(variants(fn, orders))
                     if (v[1], v[2]) not in seen]
            for loop in fn.loops:
                loop.reckon = False
        else:
            wider = []
        if fn.unjoined is not None:
            # after the tests joined, each test that writes a return
            # register on its own: the source may write either
            joined = fn.items, fn.joined
            fn.items, fn.joined = fn.unjoined
            KEYED.clear()
            seen = {(flags, code) for _k, flags, code in found}
            found += [v for v in ppu_lift.with_record_returns(variants(fn, orders))
                      if (v[1], v[2]) not in seen]
            if seen:
                fn.items, fn.joined = joined
        try:
            # the copies of one return made one: the source may return
            # after the paths meet, where the compiler copied the return
            KEYED.clear()
            again = Function(rows, address, target, shared=True, folded=folded)
            seen = {(flags, code) for _k, flags, code in found}
            found += [v for v in ppu_lift.with_record_returns(variants(again, orders))
                      if (v[1], v[2]) not in seen]
        except (Unknown, KeyError, ValueError, IndexError):
            pass
        try:
            # the code after an `if` one side of which returns early
            # written once, where the other paths meet: the source may
            # return from inside the `if`, where the compiler gave the
            # return a copy of the epilogue
            KEYED.clear()
            met = Function(rows, address, target, met=True, folded=folded)
            if (met.items, met.joined) != (fn.items, fn.joined):
                seen = {(flags, code) for _k, flags, code in found}
                found += [v for v in ppu_lift.with_record_returns(variants(met, orders))
                          if (v[1], v[2]) not in seen]
        except (Unknown, KeyError, ValueError, IndexError):
            pass
        try:
            # the tests a loop's condition has before the loop, and what
            # else of a round is copied there, folded into the loop
            KEYED.clear()
            if not folded:
                again = Function(rows, address, target, folded=True)
                seen = {(flags, code) for _k, flags, code in found}
                found += [("folded|" + v[0],) + tuple(v[1:])
                          for v in ppu_lift.with_record_returns(variants(again, orders))
                          if (v[1], v[2]) not in seen]
        except (Unknown, KeyError, ValueError, IndexError):
            pass
        seen = {(flags, code) for _k, flags, code in found}
        found += [v for v in wider if (v[1], v[2]) not in seen]
        readings = [("", fn, "")]       # those with pointers to follow
        try:
            KEYED.clear()
            if not folded:
                readings.append(("folded|", Function(rows, address, target, folded=True), ""))
        except (Unknown, KeyError, ValueError, IndexError):
            pass
        for fold in (folded, True) if fn.loops else ():
            # the loops written with an index
            try:
                KEYED.clear()
                again = Function(rows, address, target, folded=fold, indexed=True)
                for loop in again.loops:
                    loop.reckon = True
                if again.indexes:
                    readings.append(("folded|" * (fold and not folded), again, "|index"))
                    seen = {(flags, code) for _k, flags, code in found}
                    found += [("folded|" * (fold and not folded) + v[0] + "|index",) + tuple(v[1:])
                              for v in ppu_lift.with_record_returns(variants(again, orders))
                              if (v[1], v[2]) not in seen]
            except (Unknown, KeyError, ValueError, IndexError):
                pass
            if folded:
                break
        joined = []                     # the forms read, and the readings of others
        for fold in (folded, True) if fn.loops else (folded,):
            for met in (False, True):
                # a variable for each register the paths reach a place with
                # different values in
                try:
                    KEYED.clear()
                    again = Function(rows, address, target, folded=fold, met=met, joining=True)
                    if met and joined and (again.items, again.joined) == (
                            joined[-1].items, joined[-1].joined):
                        continue
                    joined.append(again)
                    for loop in again.loops:
                        loop.reckon = True
                    before = "folded|" * (fold and not folded)
                    readings.append((before, again, "|meeting"))
                    seen = {(flags, code) for _k, flags, code in found}
                    found += [(before + v[0] + "|meeting",) + tuple(v[1:])
                              for v in ppu_lift.with_record_returns(variants(again, orders))
                              if (v[1], v[2]) not in seen]
                except (Unknown, KeyError, ValueError, IndexError):
                    pass
            if folded:
                break
        for before, one, after in readings:
            # the variables that point to a structure declared so
            if not linkable(one):
                continue
            KEYED.clear()
            for loop in one.loops:
                loop.reckon = True
            seen = {(flags, code) for _k, flags, code in found}
            found += [(before + v[0] + after,) + tuple(v[1:]) for v in
                      ppu_lift.with_record_returns(variants(one, orders, modes=("linked",)))
                      if (v[1], v[2]) not in seen]
        if orders:
            found = [v for v in found if "|order:" in v[0]]
        elif getattr(target, "returns_twice", None):
            code = protected_callback(fn, target.returns_twice, target.elf)
            if code:
                found += [("protected-callback", f, code) for f in ppu_lift.FLAG_SETS]
        return fn, found
    finally:
        KEYED.clear()


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("elf")
    parser.add_argument("disassembly")
    parser.add_argument("addresses", nargs="+", type=lambda s: int(s, 16))
    parser.add_argument("--show", type=int, default=4, help="variants shown per function")
    args = parser.parse_args(argv)
    with open(args.elf, "rb") as handle:
        target = ppu_lift.Target(PpuElf(handle.read(), args.elf))
    with open(args.disassembly, encoding="utf-8") as handle:
        rows = json.load(handle)
    for a in args.addresses:
        fn, vs = lift_variants(rows.get("%X" % a, []), a, target)
        print("// 0x%X: %d variants" % (a, len(vs)))
        for k, flags, code in vs[:args.show]:
            print("//", k, flags)
            print(code)
    return 0


if __name__ == "__main__":
    sys.exit(main())
