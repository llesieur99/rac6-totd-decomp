"""The lifter for functions with branches: if, if-else and early returns.

A function this module takes has no loop, no indirect call, and at most
a few conditional branches, which go forward.  It is cut into basic
blocks; each path from the entry to a return is a straight line, which
`ppu_lift.lift` follows like any other, with a row that says which way
each branch goes on that path (`?br`).  The blocks are then put back
together as structured C: a conditional branch becomes an `if`, its two
sides run to the block both reach - the immediate post-dominator - or to
a return, and the code after the join follows the `if`.

A block is written once, so it must say the same thing on every path
that reaches it: a value that depends on the way the code came (a phi)
makes the module give up on the function, as does anything else the
lifter does not know.

The variants are those of the straight-line lifter - the return, the
arities of the calls, which loads get a local - and those of the
branches: which side of each `if` comes first, and whether a side that
returns is written as an early return.  They are screened against the
retail bytes like the straight-line ones (`ppu_screen.py`).

    python ppu_branch.py <eboot.elf> <disassembly.json> <address> [...]

prints the first variants of each function.
"""
from __future__ import annotations

import argparse
import itertools
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import ppu_lift  # noqa: E402
from ppu_lift import Node, Unknown  # noqa: E402
from ppu_elf import PpuElf  # noqa: E402

BLR_WORD = 0x4E800020
MAX_PATHS = 8
MAX_VARIANTS = 400
BITS = ("lt", "gt", "eq", "so")
# the relation a path's condition gives, by bit and value, and its negation
RELATIONS = {("lt", True): "<", ("lt", False): ">=", ("gt", True): ">", ("gt", False): "<=",
             ("eq", True): "==", ("eq", False): "!="}


# ---------------------------------------------------------------- the blocks
def has_branch(rows: list) -> bool:
    """Whether the code has a conditional branch or a conditional return."""
    for w, _t in rows:
        op = w >> 26
        if op == 16:
            return True
        if op == 19 and (w >> 1) & 0x3FF in (16, 528) and (w >> 21) & 0x14 != 0x14:
            return True
    return False


def section_padding(rows: list, address: int, flags: str) -> int:
    """The bytes of padding the assembler adds after the function, alone in
    its section.  At -O2 the compiler aligns on eight bytes a label only a
    branch reaches - one after a return or a jump, alignment `nop`s aside
    (`.p2align 3`); the section's alignment is then eight, and its size
    is rounded to it with a `nop`."""
    if "-O2" not in flags.split():
        return 0
    targets = set()
    for i, (w, _t) in enumerate(rows):
        try:
            info = branch_info(w, address + 4 * i)
        except Unknown:
            continue
        if info and info[0] in ("cond", "goto"):
            targets.add(info[1])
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
    conditional branch taken when the bit has that value, ("condret", cr,
    bit, value) for a conditional return, ("goto", target), ("tail",
    target), ("ret",), or None for an instruction that does not branch.
    Raises Unknown for a branch on the count register or through it."""
    op = word >> 26
    if op == 16:
        bo, bi = (word >> 21) & 31, (word >> 16) & 31
        if word & 3:
            raise Unknown("absolute or linking conditional branch")
        return ("cond", at + ((word & 0xFFFC) ^ 0x8000) - 0x8000) + condition(bo, bi)
    if op == 18:
        if word & 2:
            raise Unknown("absolute branch")
        if word & 1:
            return None                       # a call
        return ("goto", ppu_lift.branch_target(word, at))
    if op == 19:
        xo = (word >> 1) & 0x3FF
        if xo == 528:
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


def blocks(rows: list, address: int) -> dict[int, Block]:
    """The basic blocks of the function, by their start; `succ` is the
    list of successors (EXIT for a return), the fall-through first."""
    end = address + 4 * len(rows)
    info = [branch_info(w, address + 4 * k) for k, (w, _t) in enumerate(rows)]
    leaders = {address}
    for k, b in enumerate(info):
        at = address + 4 * k
        if b is None:
            continue
        if b[0] in ("cond", "goto"):
            target = b[1]
            if not address <= target < end:
                if b[0] == "goto" and k == len(rows) - 1:
                    info[k] = ("tail", target)
                    continue
                raise Unknown("branch out of the function")
            if target <= at:
                raise Unknown("loop")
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
        elif last[0] == "cond":
            term, succ = last, [e, last[1]]
        elif last[0] == "condret":
            term, succ = last, [e, EXIT]
        elif last[0] == "goto":
            term, succ = last, [last[1]]
        else:                                  # ret, tail
            term, succ = last, [EXIT]
        for k in range(k0, k1 - 1):
            if info[k] is not None:
                raise Unknown("branch inside a block")
        out[s] = Block(s, e, list(range(k0, k1)), term, succ)
    return out


def reachable(bl: dict[int, Block], start: int) -> list[int]:
    seen, todo = [], [start]
    while todo:
        b = todo.pop()
        if b == EXIT or b in seen:
            continue
        seen.append(b)
        todo += bl[b].succ
    return sorted(seen)


def postdominators(bl: dict[int, Block], live: list[int]) -> dict[int, int]:
    """The immediate post-dominator of each block (EXIT when the paths
    only meet at the end)."""
    pdom = {EXIT: {EXIT}}
    for b in sorted(live, reverse=True):          # forward branches only
        sets = [pdom[s] for s in bl[b].succ]
        pdom[b] = {b} | set.intersection(*sets)
    ipdom = {}
    for b in live:
        others = pdom[b] - {b}
        # the closest: the one every other post-dominator post-dominates
        ipdom[b] = min(others, key=lambda x: (x == EXIT, x))
    return ipdom


# ---------------------------------------------------------------- the paths
def paths(bl: dict[int, Block], rows: list, address: int) -> list[dict]:
    """Every path from the entry to a return: its rows (with a `?br` row
    at each conditional branch), their addresses, its blocks, its end
    and the way it goes at each branch ({block: taken})."""
    out = []

    def walk(b, acc_rows, acc_addrs, acc_blocks, ways=()):
        if len(out) >= MAX_PATHS:
            raise Unknown("too many paths")
        block = bl[b]
        r, a = list(acc_rows), list(acc_addrs)
        term = block.term
        body = block.rows if term[0] == "fall" else block.rows[:-1]
        for k in body:
            r.append(rows[k])
            a.append(address + 4 * k)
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

    walk(address, [], [], [])
    return out


# ---------------------------------------------------------------- keys
def key(n) -> tuple:
    """A value's identity across the paths: a load by its instruction, a
    call by its id, the rest by what it is made of."""
    if not isinstance(n, Node):
        return ("v", n)
    if n.kind == "L":
        return ("L", n.args[0], key(n.args[1]), n.args[2], getattr(n, "at", None))
    return (n.kind,) + tuple(key(a) for a in n.args)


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
    code, the events of each block and the value of each return."""

    def __init__(self, rows: list, address: int, target: ppu_lift.Target):
        self.address = address
        self.blocks = blocks(rows, address)
        live = reachable(self.blocks, address)
        self.ipdom = postdominators(self.blocks, live)
        self.preds = {b: [] for b in live}
        for b in live:
            for s in self.blocks[b].succ:
                if s != EXIT:
                    self.preds[s].append(b)
        ps = paths(self.blocks, rows, address)
        if len(ps) < 2:
            raise Unknown("no branch")
        end = address + 4 * len(rows)
        ids: dict[int, int] = {}
        self.calls: dict[int, dict] = {}
        self.events: dict[int, list] = {}     # block -> events
        # per path: (the way it goes at each branch, its end, the return
        # registers, the registers written)
        self.ends: list[tuple] = []
        self.slots: list[int] = []
        self.base = None
        for p in ps:
            lifted = ppu_lift.lift(p["rows"], address, target, p["addrs"], end, ids)
            self.base = lifted.base
            for s in lifted.slots:
                if s not in self.slots:
                    self.slots.append(s)
            for c in lifted.calls:
                self.calls.setdefault(c["id"], c)
            per_block = {}
            for e, at in zip(lifted.events, lifted.event_at):
                b = max(s for s in p["blocks"] if s <= at)
                per_block.setdefault(b, []).append(e)
            for b in p["blocks"]:
                evs = per_block.get(b, [])
                if b in self.events:
                    if [event_key(e) for e in self.events[b]] != [event_key(e) for e in evs]:
                        raise Unknown("a value that depends on the path")
                else:
                    self.events[b] = evs
            regs = {r: lifted.regs.get(r) for r in (("r", 3), ("f", 1))}
            self.ends.append((p["ways"], p["end"], regs, lifted.written))
        if sorted(self.calls) != list(range(len(self.calls))):
            raise Unknown("call ids")
        self.drop_tests()
        # each condition, as the one under which the branch is taken
        for b, evs in self.events.items():
            term = self.blocks[b].term
            for i, e in enumerate(evs):
                if e[0] == "cond":
                    kind, a, c = e[1].args
                    evs[i] = ("cond", Node("CMP", kind, narrow(a), c), e[2], term[-1])
        self.written = set()
        for _w, _e, _r, w in self.ends:
            self.written |= w
        self.phi_tails: set[int] = set()
        self.items = self.structure(self.address, EXIT, {}, True)
        # the same code with a variable for a value the paths that meet
        # before a return disagree on, or None when they never do
        self.joined = self.structure(self.address, EXIT, {}, False) if self.phi_tails else None

    def drop_tests(self) -> None:
        """A register written before a call only for a test is not one of
        the call's arguments: the arities start below it."""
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
            kept = [j for j in c["since"] if key(c["snap"][j]) not in tested]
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

    def returns(self, ends, ways) -> list[tuple]:
        """The paths that end at one of `ends` and go the `ways` given."""
        return [p for p in self.ends
                if p[1] in ends and all(p[0].get(b) == v for b, v in ways)]

    def tests(self, b: int) -> bool:
        """Whether the block only tests: a condition and the loads it
        reads, nothing else."""
        if b == EXIT or self.blocks[b].term[0] not in ("cond", "condret"):
            return False
        return all(e[0] in ("load", "cond") for e in self.events.get(b, []))

    def compound(self, b: int) -> tuple[list, int, int]:
        """The condition that starts at block b: ([(block, sense)], the
        block it goes to when one of the terms holds, the block it goes
        to otherwise).  A term is the block's condition when sense is
        True, its negation otherwise; the terms chain blocks that only
        test, as `a || b` (or its negation, `!a && !b`) does."""
        no, yes = self.blocks[b].succ
        best = ([(b, True)], yes, no)
        for terms, yes, no in (([(b, True)], yes, no), ([(b, False)], no, yes)):
            while self.tests(no) and self.preds[no] == [terms[-1][0]]:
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

    def plain_tail(self, b: int) -> int | None:
        """The return block that b runs to with no statement and no
        branch on the way, or None."""
        while b != EXIT:
            block = self.blocks[b]
            if self.events.get(b) or block.term[0] in ("cond", "condret"):
                return None
            if block.term[0] in ("ret", "tail"):
                return b if block.term[0] == "ret" else None
            b = block.term[1] if block.term[0] == "goto" else block.succ[0]
        return None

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
                phi = None
                tail = self.plain_tail(j) if j != EXIT else None
                if tail is not None:
                    values = {tuple(key(v) if v is not None else None for v in p[2].values())
                              for p in self.returns((("ret", tail),), ways.items())}
                    if len(values) > 1:
                        self.phi_tails.add(tail)
                        if split:
                            j = EXIT        # each side returns its own value
                        else:
                            phi = tail
                w_no, w_yes = dict(ways), dict(ways)
                if len(terms) == 1:
                    w_no[b], w_yes[b] = not terms[0][1], terms[0][1]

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


# ---------------------------------------------------------------- C text
def cond_text(e, ctx, negate: bool, cast: bool) -> str:
    """The C condition of a `cond` event, or its negation."""
    _, cmp, bit, value = e
    kind, a, b = cmp.args
    if bit == "so":
        raise Unknown("unordered test")
    if negate:
        value = not value
    if kind == "f":
        rel = RELATIONS[(bit, True)]
        text = "%s %s %s" % (ppu_lift.c_expr(a, ctx), rel, ppu_lift.c_expr(b, ctx))
        return text if value else "!(%s)" % text
    rel = RELATIONS[(bit, value)]
    left, right = ppu_lift.c_expr(a, ctx), ppu_lift.c_expr(b, ctx)
    if a.kind == "OP" and a.args[0] == "zext" and a.args[1].kind == "C":
        left = "r%d" % a.args[1].args[0]
    if cast:
        if kind not in ("w", "lw"):
            raise Unknown("a cast on a doubleword compare")
        t = {"w": "int", "lw": "unsigned int"}[kind]
        left = "(%s)%s" % (t, left)
        if b.kind != "K":
            right = "(%s)%s" % (t, right)
    return "%s %s %s" % (left, rel, right)


# the bytes of a field, by its type
SIZES = {"unsigned char": 1, "signed char": 1, "unsigned short": 2, "short": 2,
         "unsigned int": 4, "int": 4, "float": 4, "ptr": 4,
         "unsigned long long": 8, "double": 8}


def struct_fields(events, calls, rets, ptrloads) -> tuple[dict, dict]:
    """The fields the code reads and writes through each base pointer -
    a parameter, a loaded pointer, a call's result or a global: ({base key: (base,
    {offset: type})}, {(base key, offset): the key of the pointer loaded
    there}).  A base whose fields overlap, or sit off their alignment,
    keeps the casts."""
    seen, bad, loaded = {}, set(), {}

    def note(b, d, t):
        while b.kind == "Z":
            b = b.args[0]
        if b.kind not in ("P", "L", "C", "G"):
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
            k = note(b, d, "ptr" if n in ptrloads else t)
            if k is not None and n in ptrloads:
                loaded[(k, d)] = key(n)
        for a in n.args:
            walk(a)
    for e in events:
        if e[0] == "store":
            note(e[2], e[3], e[1])
        for a in e[1:]:
            walk(a)
    for c in calls:
        for j in range(c["n"]):
            walk(c["snap"][j])
    for r in rets:
        walk(r)
    out = {}
    for k, (node, fields) in seen.items():
        end, ok = 0, k not in bad
        for d in sorted(fields):
            size = SIZES.get(fields[d])
            if size is None or d < end or d % size:
                ok = False
                break
            end = d + size
        if ok:
            out[k] = (node, fields)
    return out, loaded


def struct_text(structs: dict, loaded: dict, names: dict) -> str:
    """The declarations of the structs, the fields at their offsets."""
    text = "".join("struct %s;\n" % names[k] for k in sorted(structs, key=names.get))
    for k in sorted(structs, key=names.get):
        _node, fields = structs[k]
        text += "struct %s {\n" % names[k]
        at = 0
        for d in sorted(fields):
            if d > at:
                text += "    char pad_%x[%#x];\n" % (at, d - at)
            t = fields[d]
            if t == "ptr":
                inner = loaded.get((k, d))
                t = "struct %s *" % names[inner] if inner in names else "char *"
            text += "    %sf_%x;\n" % (ppu_lift.ptr_name(t), d)
            at = d + SIZES[fields[d]]
        text += "};\n"
    return text + "\n" if text else ""


def pointer_type(n, ctx) -> str:
    """The type of a pointer value: its struct when the code names its
    fields, `char *` otherwise."""
    name = ppu_lift.struct_of(n, ctx)
    return "struct %s *" % name if name else "char *"


def block_lines(events, fn: Function, ctx, ptrloads, ctype, local_mode, state) -> list[str]:
    """The statements of a block's loads, stores and calls; `state` counts
    the locals across the blocks."""
    body = []
    for e in events:
        if e[0] == "load":
            load = e[1]
            if (local_mode == "all" or (local_mode == "ptr" and load in ptrloads)) \
                    and load not in ctx.local:
                t = pointer_type(load, ctx) if load in ptrloads else load.args[0]
                body.append("%sv%d = %s;" % (ppu_lift.ptr_name(t), state["v"],
                                             ppu_lift.load_expr(load, ctx)))
                ctx.local[load] = "v%d" % state["v"]
                state["v"] += 1
        elif e[0] == "mat":
            a = e[1]
            if a not in ctx.local:
                body.append("char *q%d = %s + %#x;" % (state["q"], ppu_lift.as_bytes(a.args[0], ctx),
                                                       a.args[1]))
                ctx.local[a] = "q%d" % state["q"]
                state["q"] += 1
        elif e[0] == "store":
            _, t, b, d, val = e
            if ppu_lift.struct_of(b, ctx):
                body.append("%s->f_%x = %s;" % (ppu_lift.base_expr(b, ctx), d,
                                                ppu_lift.c_expr(val, ctx)))
            else:
                body.append("*(%s*)(%s + %#x) = %s;" % (ppu_lift.ptr_name(t),
                                                         ppu_lift.base_expr(b, ctx), d,
                                                         ppu_lift.c_expr(val, ctx)))
        elif e[0] == "call":
            i = e[1]
            c = fn.calls[i]
            args = ", ".join(ppu_lift.c_expr(c["snap"][j], ctx) for j in range(c["n"]))
            text = "{callee:%X}(%s)" % (c["target"], args)
            if ctype[i] != "void":
                rt = pointer_type(Node("C", i), ctx) if ctype[i] == "char *" else ctype[i]
                body.append("%sr%d = %s;" % (ppu_lift.ptr_name(rt), i, text))
            else:
                body.append(text + ";")
    return body


def render(fn: Function, plan) -> str | None:
    """One C variant for plan = (arities, ret_kind, local_mode, sides,
    early, cast, fields, join), or None when the plan makes no sense for
    the function; `fields` is "struct" when the code names the fields of
    the structs its pointers point to, "cast" when it casts a pointer plus
    an offset; `join` sets a variable where the paths that meet before a
    return disagree on its value, rather than return from each side."""
    try:
        return render_plan(fn, plan)
    except (Unknown, KeyError, AttributeError, StopIteration):
        return None


def unwrap(values: list) -> tuple[list, list]:
    """The conversions every value but the constants goes through last
    (a sign or zero extension), outermost first, and the values before
    them."""
    wrappers = []
    while True:
        ops = {(v.args[0], v.args[2] if v.args[0] == "zext" else None)
               for v in values if v.kind == "OP" and v.args[0] in ("extsw", "zext")}
        others = [v for v in values if v.kind != "K"]
        if len(ops) != 1 or not others or any(v.kind != "OP" for v in others):
            return wrappers, values
        op = ops.pop()
        if any((v.args[0], v.args[2] if v.args[0] == "zext" else None) != op for v in others):
            return wrappers, values
        wrappers.append(op)
        values = [v if v.kind == "K" else v.args[1] for v in values]


def phi_types(wrappers: list, inner: list, ret_kind, ctx, roles, pl, ctype,
              written) -> tuple[str, str]:
    """(the type of the variable, the type the function returns) for a
    value the paths disagree on."""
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


def render_plan(fn: Function, plan) -> str | None:
    arities, ret_kind, local_mode, sides, early, cast, fields, join = plan
    items = fn.joined if join else fn.items
    if items is None:
        return None
    calls = [fn.calls[i] for i in range(len(fn.calls))]
    for c, n in zip(calls, arities):
        c["n"] = n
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
            wrappers, inner = unwrap(nodes)
            phis[item[1][0][1]] = (wrappers, len(phis))
            phi_values += nodes
            continue
        if len({key(n) for n in nodes}) > 1:
            return None
        rets[item] = nodes[0]
    events = [e for evs in fn.events.values() for e in evs]
    roles, ptrloads, ctype = ppu_lift.analyse(events, calls, None,
                                              [r for r in rets.values()] + phi_values)
    pl = KeyedSet()
    for n in ptrloads:
        pl.add(n)
    ctx = ppu_lift.Ctx(pl, ctype)
    ctx.local = Keyed()
    structs_head = ""
    if fields == "struct":
        structs, loaded = struct_fields(events, calls, list(rets.values()) + phi_values, pl)
        if not structs:
            return None
        names = {k: "{fn}_s%d" % i for i, k in enumerate(sorted(structs, key=repr))}
        ctx.structs = Keyed()
        for k, name in names.items():
            dict.__setitem__(ctx.structs, k, name)
        structs_head = struct_text(structs, loaded, names)
    state = {"v": 0, "q": 0}
    rtype = ["void"]
    decisions = iter(range(1000))

    declared = {}

    def phi_value(tail, ways) -> str:
        """The value the variable of the paths' meeting takes on the way
        given."""
        wrappers, _n = phis[tail]
        nodes = [narrow(p[2].get(reg), True) for p in fn.returns((("ret", tail),), ways)]
        inner = set()
        for n in nodes:
            for w in wrappers:
                if n.kind != "K":
                    n = n.args[1]
            inner.add((key(n), n))
        if len({k for k, _n in inner}) != 1:
            raise Unknown("a variable that depends on the path")
        return ppu_lift.c_expr_c(inner.pop()[1], ctx)

    def ret_line(item):
        if item[0] == "phi" and ret_kind is not None:
            tail = item[1][0][1]
            if tail not in declared:
                raise Unknown("phi")
            var, ftype = declared[tail]
            if rtype[0] not in ("void", ftype):
                raise Unknown("two return types")
            rtype[0] = ftype
            return "return rv%d;" % phis[tail][1]
        r = rets[item]
        if r is None:
            return "return;"
        got = ppu_lift.return_text(r, ret_kind, ctx, roles, pl, ctype, fn.written)
        if got is None:
            raise Unknown("return")
        if rtype[0] not in ("void", got[0]):
            raise Unknown("two return types")
        rtype[0] = got[0]
        return "return %s;" % got[1]

    def empty(items, tail) -> bool:
        """Whether the items say nothing: no statement, and at most a
        `return;` that ends the function anyway."""
        for k, item in enumerate(items):
            if item[0] == "block":
                if any(e[0] != "cond" for e in fn.events.get(item[1], [])):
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
                evs = [e for e in fn.events.get(b, []) if e[0] != "cond"]
                out += [pad + s for s in block_lines(evs, fn, ctx, pl, ctype, local_mode, state)]
            elif item[0] in ("return", "phi"):
                if not (rets.get(item) is None and item not in phi_items and tail and last):
                    out.append(pad + ret_line(item))
            elif item[5] is not None and ret_kind is not None:
                # the sides set the variable the return after them gives
                _, terms, fall, taken, (w_no, w_yes), phi = item
                if phi not in declared:
                    wrappers, n = phis[phi]
                    inner = unwrap([narrow(p[2].get(reg), True)
                                    for p in fn.returns((("ret", phi),), ())])[1]
                    declared[phi] = phi_types(wrappers, inner, ret_kind, ctx, roles, pl,
                                              ctype, fn.written)
                    out.append(pad + "%srv%d;" % (ppu_lift.ptr_name(declared[phi][0]), n))
                d = next(decisions)
                first_taken = sides[d] if d < len(sides) else False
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
                d = next(decisions)
                first_taken = sides[d] if d < len(sides) else False
                then, other = (taken, fall) if first_taken else (fall, taken)
                side_tail = tail and last
                if early and last and then and then[-1][0] == "return" \
                        and not empty(other, side_tail):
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
    body = emit(items, 1, True)
    params = ppu_lift.params_of(roles, "pack")
    for i, text in enumerate(params):
        if text.startswith("char *p"):
            params[i] = pointer_type(Node("P", int(text[7:])), ctx) + text[6:]
    head = ppu_lift.head_of(events, calls, [r for r in rets.values()] + phi_values, roles, pl,
                            ctype)
    if head is None:
        return None
    if ctx.structs:
        for k, name in dict.items(ctx.structs):
            if k[0] == "G":
                g = k[1][1]
                head = head.replace("extern char g_%08X[];" % g,
                                    "extern struct %s g_%08X[];" % (name, g))
    head = structs_head + head
    sig = "%s{fn}(%s)" % (ppu_lift.ptr_name(rtype[0]), ", ".join(params) or "void")
    return head + sig + "\n{\n" + "".join(s + "\n" for s in body) + "}\n"


def return_items(items) -> list:
    """Every return item of a structure."""
    out = []
    for item in items:
        if item[0] in ("return", "phi"):
            out.append(item)
        elif item[0] == "if":
            out += return_items(item[2]) + return_items(item[3])
    return out


def terms_text(terms, fn: Function, ctx, holds: bool, cast: bool) -> str:
    """The C condition under which one of the terms holds (`holds`), or
    under which none does."""
    texts = []
    for b, sense in terms:
        cond = next(e for e in fn.events[b] if e[0] == "cond")
        texts.append(cond_text(cond, ctx, negate=sense != holds, cast=cast))
    return (" || " if holds else " && ").join(texts)


def count_ifs(items) -> int:
    n = 0
    for item in items:
        if item[0] == "if":
            n += 1 + count_ifs(item[2]) + count_ifs(item[3])
    return n


def variants(fn: Function) -> list[tuple[str, str, str]]:
    """(key, flags, code) for each variant, at most MAX_VARIANTS."""
    calls = [fn.calls[i] for i in range(len(fn.calls))]
    arity_sets = list(itertools.islice(itertools.product(
        *[range(c["arity"][0], c["arity"][1] + 1) for c in calls]), 8))
    more = [a for a in itertools.islice(itertools.product(
        *[list(range(c["arity"][0], c["arity"][1] + 1)) + c["fewer"] for c in calls]), 64)
        if a not in arity_sets][:8]
    rets = [None]
    if ("r", 3) in fn.written:
        rets = [None, "r3"]
    if ("f", 1) in fn.written:
        rets = [None, "f1"]
    n_if = count_ifs(fn.items)
    side_sets = list(itertools.product((False, True), repeat=n_if))
    choices = [rets, side_sets, (False, True), (False, True), ("ptr", "none", "all"),
               ("cast", "struct"), (False, True) if fn.joined else (False,)]
    # the plans with the fewest choices off their first value come first
    plans = []
    for g, group in enumerate((arity_sets, more)):
        for a, arity in enumerate(group):
            for idx in itertools.product(*[range(len(c)) for c in choices]):
                cost = (a > 0) + sum(i > 0 for i in idx)
                plans.append(((g, cost, a) + idx, arity, idx))
    plans.sort(key=lambda p: p[0])
    out, seen = [], set()
    for _rank, arity, idx in plans:
        ret, sides, early, cast, local_mode, fields, join = (c[i] for c, i in zip(choices, idx))
        code = render(fn, (arity, ret, local_mode, sides, early, cast, fields, join))
        if not code:
            continue
        for flags in ppu_lift.FLAG_SETS:
            if (flags, code) in seen:
                continue
            seen.add((flags, code))
            k = "%s|%s|%s|%s|%d|%d|%s|%d" % (
                ret, ",".join(map(str, arity)), local_mode,
                "".join("t" if s else "f" for s in sides), early, cast, fields, join)
            out.append((k, flags, code))
            if len(out) >= MAX_VARIANTS:
                return out
    return out


def lift_variants(rows: list, address: int,
                  target: ppu_lift.Target) -> tuple[Function | None, list[tuple[str, str, str]]]:
    """The lifted function and its variants; (None, []) when the module
    gives up."""
    try:
        fn = Function(rows, address, target)
    except (Unknown, KeyError, ValueError, IndexError):
        return None, []
    return fn, variants(fn)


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
