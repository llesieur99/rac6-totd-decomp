#!/usr/bin/env python3
"""The copies of a loop's code the compiler writes before the loop.

GCC tests a loop's condition once before the loop, and again at the end of
each round: `while (p && p->key != k) p = p->next;` has its two tests
written twice.  Its last passes copy more of the round there, so that the
loop itself starts at another of its blocks.  Read as they are, the copies
are an `if` around a loop that has two ways out, in the middle of a round.

`fold` gives the loop back: a row outside a loop from which the code runs
as it does from a row of the loop - the same instructions on the same
values, the same branches, to the same places - is that row.  What reaches
it goes into the loop, and the copy is no longer there.

The two are followed together, row by row (`Pair`).  A copy may use other
registers than the loop for what it computes, so the values are compared
and not the registers' names: the registers that hold the same value where
the two start are known (`equals`), and each pair of instructions that
does the same adds the registers it writes.  Where the loop reads a value
in a register the copy does not have it in, and another register holds it
in both, the loop's row is written again with that one.

Nothing is assumed of the source: the folded code does what the code does,
and the variants written from it are screened like the others.
"""

from __future__ import annotations

import re

EXIT = -1               # ppu_branch's
MAX_FOLDS = 8
MAX_STEPS = 400
REG = re.compile(r"(?<![\w.])(?:cr|r|f|v)\d+(?!\w)")
VOLATILE = frozenset(["r%d" % i for i in range(14)] + ["f%d" % i for i in range(14)]
                     + ["v%d" % i for i in range(20)] + ["cr0", "cr1", "cr5", "cr6", "cr7", "ctr"]) \
    - {"r1", "r2", "r13"}
# what a caller may read when the function returns, and the registers the
# function gives back as they were
RETURNED = frozenset(["r1", "r2", "r3", "r13", "f1"] + ["r%d" % i for i in range(14, 32)]
                     + ["f%d" % i for i in range(14, 32)])
SHORT_LOADS = ("lwz", "lbz", "lhz", "lwzx", "lbzx", "lhzx", "lwzu", "lbzu", "lhzu",
               "andi.", "cntlzw", "cntlzd")
OPAQUE = ("mfcr", "mtcrf", "mfocrf", "mtocrf", "crand", "cror", "crxor", "crnor", "crandc",
          "crorc", "creqv", "crnand", "mcrf", "sc", "mftb", "isync", "sync", "lwsync", "eieio",
          "stwcx.", "lwarx", "stdcx.", "ldarx")


class Row:
    """An instruction: its mnemonic, its operands with the registers taken
    out (`shape`), the registers it reads and writes, in order."""
    __slots__ = ("mn", "shape", "reads", "writes", "places", "opaque")

    def __init__(self, text: str):
        text = text.split("#")[0].strip()
        self.mn, _, ops = text.partition(" ")
        ops = [o.strip() for o in ops.split(",")] if ops.strip() else []
        mn = self.mn
        self.opaque = mn in OPAQUE
        self.writes = []
        store = mn.startswith("st")
        compare = mn.startswith(("cmp", "fcmp"))
        if compare and not (ops and ops[0].startswith("cr")):
            ops.insert(0, "cr0")
        if mn == "mtctr":
            ops.insert(0, "ctr")
        first = 0 if store or mn.startswith(("dcb", "icb", "mt")) and mn != "mtctr" else 1
        if first and ops:
            self.writes.append(ops[0])
        self.places = []                    # (operand, register) of what it reads
        for i, o in enumerate(ops):
            if i >= first:
                self.places += [(i, r) for r in REG.findall(o)]
        if mn in ("rlwimi", "rldimi", "rlwimi.", "rldimi.") and ops:
            self.places.append((0, ops[0]))
        base = mn.rstrip(".")
        if first and base.startswith("l") and base.endswith(("u", "ux")) \
                or store and base.endswith(("u", "ux")):
            held = REG.findall(ops[1])
            if held:
                self.writes.append(held[0])
        if mn.endswith(".") and not self.opaque:
            self.writes.append("cr0")
        self.reads = [r for _i, r in self.places]
        self.shape = (mn,) + tuple("" if i < first else REG.sub("R", o)
                                   for i, o in enumerate(ops))

    def copied(self, short: set) -> str | None:
        """The register whose value it gives another, or None."""
        if self.mn in ("mr", "fmr"):
            return self.reads[0]
        if self.mn == "clrldi" and self.reads[0] in short and int(self.shape[3], 0) <= 32:
            return self.reads[0]
        return None


class Code:
    """The rows the function runs, what may follow each, and what the
    analysis knows where each starts."""

    def __init__(self, bl: dict, live, rows: list, address: int):
        self.bl, self.rows, self.address = bl, rows, address
        self.row, self.kind, self.after, self.block = {}, {}, {}, {}
        self.jumps = {}

        def first(b):
            return EXIT if b == EXIT else bl[b].rows[0]
        for b in live:
            block = bl[b]
            for i, k in enumerate(block.rows):
                self.block[k] = b
                word = rows[k][0]
                self.row[k] = Row(rows[k][1])
                self.kind[k] = ("call", address + 4 * k + (((word & 0x03FFFFFC) ^ 0x02000000)
                                                           - 0x02000000)) \
                    if word >> 26 == 18 else ("row",)
                self.after[k] = tuple(block.rows[i + 1:i + 2])
            last, term = block.rows[-1], block.term
            if term[0] == "goto":
                self.jumps[last] = first(term[1])
            elif term[0] == "fall":
                self.after[last] = (first(block.succ[0]),)
            elif term[0] in ("cond", "condret"):
                no, yes = map(first, block.succ)
                cr, bit, value = term[-3:]
                self.kind[last] = ("branch", cr, bit)
                self.after[last] = (yes, no) if value else (no, yes)
            elif term[0] == "ctr":
                self.kind[last] = ("count",)
                self.after[last] = tuple(map(first, block.succ))
            elif term[0] == "ret":
                self.kind[last], self.after[last] = ("ret",), ()
            else:
                self.kind[last], self.after[last] = ("out",) + tuple(term), ()
        for k in self.jumps:
            self.kind[k] = ("goto",)
        self.after = {k: tuple(map(self.past, v)) for k, v in self.after.items()
                      if k not in self.jumps}
        self.row[EXIT], self.kind[EXIT], self.after[EXIT] = Row("blr"), ("ret",), ()

    def past(self, k):
        seen = set()
        while k in self.jumps and k not in seen:
            seen.add(k)
            k = self.jumps[k]
        return k

    def written(self, k) -> tuple:
        kind = self.kind[k][0]
        if kind == "call":
            return tuple(VOLATILE)
        if kind == "count":
            return ("ctr",)
        return tuple(self.row[k].writes) if kind == "row" else ()

    def read(self, k) -> tuple:
        kind = self.kind[k]
        if kind[0] in ("ret", "out"):
            return tuple(RETURNED)
        if kind[0] == "branch":
            return (kind[1],)
        if kind[0] == "count":
            return ("ctr",)
        if kind[0] == "call":
            return ("r3",)
        return tuple(self.row[k].reads)

    def live(self) -> dict:
        """row -> the registers a row from it on reads before it writes."""
        out = {k: frozenset() for k in self.after}
        before: dict = {}
        for k, v in self.after.items():
            for s in v:
                before.setdefault(s, []).append(k)
        todo = list(out)
        while todo:
            k = todo.pop()
            new = frozenset().union(*(out[s] for s in self.after[k])) \
                - frozenset(self.written(k)) | frozenset(self.read(k))
            if new != out[k]:
                out[k] = new
                todo += before.get(k, [])
        return out

    def equals(self, start: int) -> dict:
        """row -> (register -> the first of the registers that hold the
        same value there, the registers whose upper half is clear)."""
        state = {start: ({}, frozenset())}
        todo = [start]
        while todo:
            k = todo.pop()
            same, short = state[k]
            same, short = dict(same), set(short)
            row = self.row[k]
            for d in self.written(k):
                source = row.copied(short) if self.kind[k] == ("row",) else None
                if source is not None and same.get(source, source) == same.get(d, d):
                    if row.mn == "clrldi" or source in short:
                        short.add(d)
                    continue
                forget(same, d)
                clear = row.mn == "clrldi" and int(row.shape[3], 0) >= 32 \
                    or row.mn in SHORT_LOADS and d == row.writes[0] \
                    or row.mn == "li" and not row.shape[2].startswith("-") \
                    or source is not None and source in short
                short.discard(d)
                if clear and self.kind[k] == ("row",):
                    short.add(d)
                if source is not None:
                    join(same, source, d)
            for s in self.after[k]:
                if s == EXIT:
                    continue
                if s not in state:
                    state[s] = (same, frozenset(short))
                    todo.append(s)
                    continue
                old, was = state[s]
                new = meet(old, same)
                if new != old or not was <= short:
                    state[s] = (new, was & short)
                    todo.append(s)
        return state


def members(same: dict, r: str) -> set:
    head = same.get(r, r)
    return {x for x, h in same.items() if h == head} | {r}


def order(r: str) -> tuple:
    return (r.rstrip("0123456789"), int(re.sub(r"\D", "", r) or 0))


def forget(same: dict, r: str) -> None:
    rest = members(same, r) - {r}
    for x in rest | {r}:
        same.pop(x, None)
    if len(rest) > 1:
        head = min(rest, key=order)
        same.update((x, head) for x in rest)


def join(same: dict, a: str, b: str) -> None:
    every = members(same, a) | members(same, b)
    head = min(every, key=order)
    same.update((x, head) for x in every)


def meet(a: dict, b: dict) -> dict:
    groups: dict = {}
    for r in set(a) & set(b):
        groups.setdefault((a[r], b[r]), set()).add(r)
    out = {}
    for g in groups.values():
        if len(g) > 1:
            head = min(g, key=order)
            out.update((x, head) for x in g)
    return out


class Pair:
    """The code from a row outside the loop and from a row of the loop,
    followed together."""

    def __init__(self, code: Code, live: dict, known: dict):
        self.code, self.live, self.known = code, live, known
        self.changes: dict = {}

    def same(self, x: int, y: int) -> dict | None:
        """The operands to write again in the loop's rows ({row: {place:
        register}}) when the code runs alike from the two; None when it
        does not."""
        code = self.code
        # what the copy's register u holds, the loop's register v would:
        # the pairs that are not (r, r), and the r for which (r, r) is not
        start = (frozenset((u, v) for u, h in self.known[x][0].items()
                           for v in members(self.known[x][0], u) if v != u), frozenset())
        seen = {(x, y): start}
        todo, steps = [(x, y)], 0
        self.changes = {}
        while todo:
            steps += 1
            if steps > MAX_STEPS:
                return None
            x, y = todo.pop()
            pairs, broken = seen[(x, y)]
            if x == y:
                if any(r in broken for r in self.live[x]):
                    return None
                continue
            if self.idle(x):
                after, ends = (pairs, broken), [(code.after[x][0], y)]
            elif self.idle(y):
                # the loop's copy may be of a register this code does not have
                self.changes[y] = {0: code.row[y].writes[0]}
                after, ends = (pairs, broken), [(x, code.after[y][0])]
            else:
                after = self.step(x, y, pairs, broken) \
                    if code.kind[x][0] == code.kind[y][0] else None
                if after is None or len(code.after[x]) != len(code.after[y]):
                    return None
                ends = list(zip(code.after[x], code.after[y]))
            for pair in ends:
                if pair not in seen:
                    seen[pair] = after
                    todo.append(pair)
                else:
                    had, lost = seen[pair]
                    now = (had & after[0], lost | after[1])
                    if now != (had, lost):
                        seen[pair] = now
                        todo.append(pair)
        return {k: v for k, v in self.changes.items() if v}

    def idle(self, k: int) -> bool:
        """Whether the row copies a register to one that holds the same."""
        if k == EXIT or self.code.kind[k] != ("row",):
            return False
        same, short = self.known[k]
        source, row = self.code.row[k].copied(short), self.code.row[k]
        return source is not None and same.get(source, source) == \
            same.get(row.writes[0], row.writes[0])

    def step(self, x: int, y: int, pairs: frozenset, broken: frozenset) -> tuple | None:
        code = self.code
        a, b, kind = code.row[x], code.row[y], code.kind[x]

        def held(u, v):
            return u == v and u not in broken or (u, v) in pairs
        if kind[0] == "branch":
            return (pairs, broken) if kind[2] == code.kind[y][2] \
                and held(kind[1], code.kind[y][1]) else None
        if kind[0] == "count":
            return (pairs, broken) if held("ctr", "ctr") else None
        if kind[0] in ("ret", "out"):
            if kind != code.kind[y] or any(r in broken for r in RETURNED):
                return None
            return pairs, broken
        if kind[0] == "call":
            if kind != code.kind[y] or not held("r3", "r3"):
                return None
            return (frozenset(p for p in pairs if not set(p) & VOLATILE), broken - VOLATILE)
        if a.opaque or a.shape != b.shape or len(a.places) != len(b.places):
            return None
        change = {}
        for n, ((_i, u), (_j, v)) in enumerate(zip(a.places, b.places)):
            if held(u, v):
                continue
            others = [w for w in sorted(members(self.known[y][0], v), key=order) if held(u, w)]
            if not others:
                return None
            change[n] = others[0]
        self.changes[y] = change
        pairs, broken = set(pairs), set(broken)
        source = None
        if a.mn in ("mr", "fmr"):
            source = a.reads[0], b.reads[0]
        for d, e in zip(a.writes, b.writes):
            if source is not None:
                ends = {v for u, v in pairs if u == source[0]} | {source[1]}
                starts = {u for u, v in pairs if v == source[1]} | {source[0]}
            pairs = {(u, v) for u, v in pairs if u != d and v != e}
            broken |= {d, e}
            if d == e:
                broken.discard(d)
            else:
                pairs.add((d, e))
            if source is not None:
                pairs |= {(d, v) for v in ends if v not in (d, e)}
                pairs |= {(u, e) for u in starts if u not in (d, e)}
        return frozenset(pairs), frozenset(broken)


def loops_of(bl: dict, start: int) -> dict:
    """header -> the blocks of its loop."""
    back, state = [], {}
    todo = [(start, iter(bl[start].succ))]
    state[start] = "open"
    while todo:
        b, rest = todo[-1]
        for s in rest:
            if s == EXIT:
                continue
            if state.get(s) == "open":
                back.append((b, s))
            elif s not in state:
                state[s] = "open"
                todo.append((s, iter(bl[s].succ)))
                break
        else:
            state[b] = "done"
            todo.pop()
    before: dict = {}
    for b in state:
        for s in bl[b].succ:
            before.setdefault(s, []).append(b)
    bodies: dict = {}
    for latch, header in back:
        body = bodies.setdefault(header, {header})
        left = [latch]
        while left:
            b = left.pop()
            if b not in body:
                body.add(b)
                left += before.get(b, [])
    return bodies


def reached(bl: dict, start: int) -> list[int]:
    """The blocks the code reaches, each before those only it leads to."""
    seen, todo = [], [start]
    while todo:
        b = todo.pop(0)
        if b != EXIT and b not in seen:
            seen.append(b)
            todo += bl[b].succ
    return seen


def sets_field(code: Code, block, i: int) -> bool:
    """Whether the rows of the block from the i-th set the condition field
    its branch reads: a branch alone is no place to go into a loop."""
    if block.term[0] not in ("cond", "condret"):
        return True
    return any(block.term[-3] in code.row[k].writes for k in block.rows[i:-1])


def find(bl: dict, rows: list, address: int, start: int) -> tuple | None:
    """(the block, how many of its rows stay, the loop's row it goes on
    at, the operands to write again) of the first copy, or None."""
    seen = reached(bl, start)
    loops = loops_of(bl, start)
    if not loops:
        return None
    depth: dict = {}
    for body in loops.values():
        for b in body:
            depth[b] = depth.get(b, 0) + 1
    code = Code(bl, seen, rows, address)
    live, known = code.live(), code.equals(code.past(bl[start].rows[0]))
    pair = Pair(code, live, known)
    into: dict = {}                 # block -> the blocks it leads to
    for b in seen:
        into[b] = set(reached(bl, b))
    shapes: dict = {}
    for b in seen:
        if depth.get(b):
            for k in bl[b].rows:
                if code.kind[k][0] == "row":
                    shapes.setdefault(code.row[k].shape, []).append(k)
    for b in seen:
        block = bl[b]
        for i, k in enumerate(block.rows):
            if code.kind[k][0] != "row" or b == start and not i \
                    or not sets_field(code, block, i):
                continue
            for y in shapes.get(code.row[k].shape, ()):
                at = code.block[y]
                if depth[at] <= depth.get(b, 0) or at not in into[b] \
                        or not sets_field(code, bl[at], bl[at].rows.index(y)):
                    continue
                changes = pair.same(k, y)
                if changes is not None:
                    return b, i, y, changes
    return None


def again(text: str, places: dict) -> str:
    """The instruction with some of the registers it reads replaced."""
    text = text.split("#")[0].strip()
    row = Row(text)
    mn, _, ops = text.partition(" ")
    ops = [o.strip() for o in ops.split(",")]
    shift = 1 if row.mn.startswith(("cmp", "fcmp")) and not ops[0].startswith("cr") else 0
    for n, new in places.items():
        i, old = row.places[n]
        i -= shift
        ops[i] = re.sub(r"(?<!\w)%s(?!\w)" % old, new, ops[i], count=1)
    if mn in ("mr", "fmr") and ops[0] == ops[1]:
        return "nop"
    return "%s %s" % (mn, ",".join(ops))


def fold(bl: dict, rows: list, address: int, start: int, make) -> bool:
    """Send what reaches a copy of a loop's rows into the loop, in `bl`
    and in `rows` (`make` makes a block); whether there was one."""
    changed = False
    for _ in range(MAX_FOLDS):
        found = find(bl, rows, address, start)
        if found is None:
            break
        changed = True
        b, i, y, changes = found
        for k, places in changes.items():
            rows[k] = (rows[k][0], again(rows[k][1], places))
        at = address + 4 * y
        holder = next(x for x in bl if y in bl[x].rows)
        if holder != at:
            block = bl[holder]
            n = block.rows.index(y)
            bl[holder] = make(block.start, at, block.rows[:n], ("fall",), [at])
            bl[at] = make(at, block.end, block.rows[n:], block.term, block.succ)
        block = bl[b]
        if i:
            bl[b] = make(block.start, address + 4 * block.rows[i], block.rows[:i], ("fall",), [at])
            continue
        for x, block in list(bl.items()):
            if b in block.succ:
                term = block.term
                if term[0] in ("cond", "goto", "ctr") and term[1] == b:
                    term = (term[0], at) + term[2:]
                bl[x] = make(block.start, block.end, block.rows, term,
                             [at if s == b else s for s in block.succ])
        del bl[b]
    return changed
