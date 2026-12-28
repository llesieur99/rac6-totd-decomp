#!/usr/bin/env python3
"""The tests of a loop the compiler makes once before it, mixed with other
code.

GCC copies every test a round starts with to the way into the loop:
`for (i = 0; i < n; i++) if (!a[i]) return 0;` tests `n` and `a[0]` before
the loop, which then starts at `i++`.  `ppu_copies` finds such a copy when
its rows are the loop's, one after the other; the scheduler puts the
copy's rows among others - the count of the rounds, an address -, and the
copy knows the values the first round starts from, which the loop has in
registers.

`enter` compares what the two tests compute instead of their rows.  Each
is an expression of the registers its code starts with (`Values`); the
loop's is a pattern whose registers stand for the values of the first
round (`match`).  When the two agree, and each register the loop reads
has a value the code before it can give, the code goes into the loop at
the test, and its own test is no longer there.

Nothing is assumed of the source: the variants written from the folded
code are screened like the others.
"""

from __future__ import annotations

from ppu_copies import EXIT, RETURNED, Code, Row, loops_of, reached

MAX_ENTRIES = 4
KINDS = ("reg", "const", "plus", "sum", "load", "op", "after")
NOP = (0x60000000, "nop")
WIDTHS = ("extsw", "clrldi")
TESTS = ("cond", "condret")     # a branch, or a return, under a condition


def plus(value: tuple, n: int) -> tuple:
    if value[0] == "const":
        return ("const", value[1] + n)
    if value[0] == "plus":
        value, n = value[1], value[2] + n
    return ("plus", value, n) if n else value


def split(value: tuple) -> tuple:
    """(the value without the constant added to it, that constant)"""
    if value[0] == "const":
        return ("const", 0), value[1]
    return (value[1], value[2]) if value[0] == "plus" else (value, 0)


def total(a: tuple, b: tuple) -> tuple:
    """The sum of two values, the constants out of it."""
    (a, m), (b, n) = split(a), split(b)
    terms = [x for v in (a, b) for x in (v[1:] if v[0] == "sum" else (v,))
             if x != ("const", 0)]
    if not terms:
        return ("const", m + n)
    return plus(terms[0] if len(terms) == 1 else ("sum",) + tuple(sorted(terms, key=repr)), m + n)


def signed(text: str) -> int | None:
    try:
        return int(text, 0)
    except ValueError:
        return None


class Values:
    """What each register holds after some rows, as an expression of what
    the registers held before them.  The width of a word is not kept: a
    word extended to a doubleword is the word."""

    def __init__(self):
        self.held: dict = {}
        self.fields: dict = {}          # condition field -> what set it
        self.sources: dict = {}         # register -> the rows its value comes from
        self.calls = self.stores = 0

    def copy(self) -> "Values":
        out = Values()
        out.held, out.fields, out.sources = dict(self.held), dict(self.fields), dict(self.sources)
        out.calls, out.stores = self.calls, self.stores
        return out

    def get(self, r: str) -> tuple:
        return self.held.get(r, ("reg", r))

    def run(self, code: Code, k: int) -> None:
        """The row k of the function."""
        kind, row = code.kind[k], code.row[k]
        if kind[0] == "call":
            self.calls += 1
            for r in code.written(k):
                self.held[r] = ("after", k, r)
                self.fields.pop(r, None)
                self.sources[r] = set()     # the call is not one to take out
            return
        if kind[0] != "row":
            return
        if row.mn.startswith("st"):
            self.stores += 1
        if not row.writes:
            return
        used = {k}
        for r in row.reads:
            used |= self.sources.get(r, set())
        value = self.value(row, k)
        for r in row.writes:
            if r.startswith("cr"):
                self.fields[r] = value
            self.held[r] = value if r == row.writes[0] else ("after", k, r)
            self.sources[r] = used

    def value(self, row: Row, k: int) -> tuple:
        mn, shape = row.mn, row.shape
        read = [self.get(r) for r in row.reads]
        last = signed(shape[-1]) if len(shape) > 1 else None
        if mn in ("mr", "fmr", "mtctr") or mn == "extsw" or mn == "clrldi" and last == 32:
            return read[0]
        if mn == "li":
            return ("const", last) if last is not None else ("after", k, "")
        if mn == "addi" and last is not None and row.reads:
            return plus(read[0], last)
        if mn == "add":
            return total(read[0], read[1])
        if mn in ("rlwinm", "sldi", "mulli", "rldicr") and read and read[0] == ("const", 0):
            return ("const", 0)
        if mn.startswith("l") and not mn.startswith(("li", "lv")) and not row.opaque:
            place = shape[-1]
            if mn.endswith("x"):
                where = total(read[0], read[1]) if len(read) == 2 else read[0]
            elif "(" in place:
                n = signed(place.split("(")[0])
                if n is None or not read:
                    return ("load", mn, shape[1:], self.stores) + tuple(read)
                where = plus(read[0], n)
            else:
                return ("after", k, "")
            return ("load", mn.rstrip("x")) + (where,)
        if row.opaque:
            return ("after", k, "")
        return reckon(("op",) + shape[:1] + tuple(shape[1:]) + tuple(read))


def match(want: tuple, have: tuple, given: dict) -> bool:
    """Whether the loop's value `want` is `have` for some value of the
    registers it starts with; `given` takes them."""
    if want == have and want[0] == "const":
        return True
    if want[0] == "reg":
        return given.setdefault(want[1], have) == have
    if want[0] == "plus" and want[1][0] != "sum":
        return match(want[1], plus(have, -want[2]), given)
    base, n = split(want)
    if base[0] == "sum":
        rest, m = split(have)
        terms = list(rest[1:]) if rest[0] == "sum" else [rest] if rest != ("const", 0) else []
        # what the loop does not change is in both; what is left goes to
        # the one register left, a constant when nothing is
        left = [t for t in base[1:] if not (t in terms and not terms.remove(t))]
        for t in list(left):
            if t[0] == "reg" and t[1] in given:
                known, c = split(given[t[1]])
                if known in terms:
                    terms.remove(known)
                elif known != ("const", 0):
                    continue
                m -= c
                left.remove(t)
        if not left:
            return not terms and m == n
        if len(left) > len(terms) + 1:
            return False
        for t in list(left[:-1]):
            took = next((x for x in terms if match(t, x, dict(given))), None)
            if took is None:
                return False
            match(t, took, given)
            terms.remove(took)
            left.remove(t)
        value = ("const", 0)
        for x in terms:
            value = total(value, x)
        return match(left[0], plus(value, m - n), given)
    if want[0] != have[0] or len(want) != len(have) or want[0] in ("const", "after"):
        return want == have
    for a, b in zip(want[1:], have[1:]):
        if isinstance(a, tuple) and a and isinstance(b, tuple) and b and isinstance(a[0], str) \
                and a[0] in KINDS:
            if not match(a, b, given):
                return False
        elif a != b:
            return False
    return True


EQUALITY = {"cmpw": "cmpw", "cmplw": "cmpw", "cmpd": "cmpw", "cmpld": "cmpw",
            "cmpwi": "cmpwi", "cmplwi": "cmpwi", "cmpdi": "cmpwi", "cmpldi": "cmpwi"}


def rotated(value: int, n: int, first: int, last: int) -> int:
    """`rlwinm` of a word."""
    value &= 0xFFFFFFFF
    value = (value << n | value >> 32 - n) & 0xFFFFFFFF
    mask = 0xFFFFFFFF >> first & 0xFFFFFFFF << 31 - last
    return value & mask if first <= last else value & (
        0xFFFFFFFF >> first | 0xFFFFFFFF << 31 - last) & 0xFFFFFFFF


def reckon(value: tuple) -> tuple:
    """The operation on constants done: what an index is worth in the first
    round."""
    mn, reads = value[1], [x for x in value[2:] if isinstance(x, tuple)]
    ns = [signed(x) for x in value[2:] if isinstance(x, str) and signed(x) is not None]
    held = [x[1] if x[0] == "const" else None for x in reads]
    if mn == "and" and len(held) == 2 and 1 in held:
        return ("op", "clrlwi", "", "R", "31", reads[1 - held.index(1)])
    if not held or None in held:
        return value
    if mn == "rlwinm" and len(ns) == 3:
        return ("const", rotated(held[0], *ns))
    if mn == "clrlwi" and len(ns) == 1:
        return ("const", held[0] & 0xFFFFFFFF >> ns[0])
    if mn == "mulli" and len(ns) == 1:
        return ("const", held[0] * ns[0])
    if mn == "slw" and len(held) == 2 and 0 <= held[1] < 32:
        return ("const", held[0] << held[1] & 0xFFFFFFFF)
    if mn in ("extsw", "extsh", "extsb"):
        return ("const", held[0])
    if mn == "not":
        return ("const", ~held[0])
    if mn == "neg":
        return ("const", -held[0])
    if mn == "srawi" and len(ns) == 1:
        return ("const", held[0] >> ns[0])
    if mn in ("xor", "or", "and", "subf", "mullw") and len(held) == 2:
        a, b = held
        return ("const", {"xor": a ^ b, "or": a | b, "and": a & b, "subf": b - a,
                          "mullw": a * b}[mn])
    return value


def goes(test: tuple | None, term: tuple) -> int | None:
    """The side a branch goes to when what it tests is a number."""
    if test is None or test[:1] != ("op",) or EQUALITY.get(test[1]) != "cmpwi" \
            or test[-1][0] != "const" or signed(test[-2]) is None:
        return None
    one, other = test[-1][1], signed(test[-2])
    held = {"lt": one < other, "gt": one > other, "eq": one == other}.get(term[-2])
    return None if held is None or one < 0 and test[1] in ("cmplwi", "cmpldi") \
        else int(held == bool(term[-1]))


def settle(value: tuple, given: dict) -> tuple:
    """The value with each register `given` holds replaced by what it is
    worth."""
    if value[0] == "reg":
        return given.get(value[1], value)
    if value[0] == "plus":
        return plus(settle(value[1], given), value[2])
    if value[0] == "sum":
        out = settle(value[1], given)
        for x in value[2:]:
            out = total(out, settle(x, given))
        return out
    if value[0] not in ("op", "load"):
        return value
    parts = tuple(settle(x, given) if isinstance(x, tuple) and x and isinstance(x[0], str)
                  and x[0] in KINDS else x for x in value)
    return reckon(parts) if value[0] == "op" else parts


def same_test(want: tuple, have: tuple, equal: bool, given: dict) -> bool:
    """Whether the loop's test is the one before it for some value of the
    registers the loop starts with, which `given` takes; for `equal`,
    values compared for equality are in either order, words with or
    without a sign."""
    trials = [(want, have)]
    if equal and want[:1] == have[:1] == ("op",) and EQUALITY.get(want[1]):
        want, have = (x[:1] + (EQUALITY.get(x[1], x[1]),) + x[2:] for x in (want, have))
        trials.append((want, have))
        if want[1] == "cmpw":
            trials.append((want[:-2] + (want[-1], want[-2]), have))
    elif equal and swapped(want) is not None:
        trials.append((swapped(want), have))
    for one, other in trials:
        found = dict(given)
        if one == other or match(one, other, found):
            given.update(found)
            return True
    return False


class Way:
    """The end of the code that goes to a loop's header: the block whose
    branch may go elsewhere (`test`), the blocks after it (`rest`)."""

    def __init__(self, test: int, rest: list):
        self.test, self.rest = test, rest


def way_to(bl: dict, before: dict, last: int, stop: int | None = None) -> Way | None:
    """From the block `last`, back to a branch: the blocks between only go on."""
    rest, b = [], last
    while True:
        term = bl[b].term
        if term[0] in TESTS or term[0] == "ctr":
            return Way(b, rest)
        if term[0] not in ("fall", "goto") or b == stop or len(before.get(b, ())) != 1:
            return None
        rest.insert(0, b)
        b = before[b][0]


def ending(bl: dict, rows: list, b: int) -> tuple:
    """What the code does from the block on, up to a branch: two ways out
    that do the same are one."""
    out, seen = [], set()
    while b != EXIT and b not in seen:
        seen.add(b)
        block = bl[b]
        keep = block.rows if block.term[0] == "fall" else block.rows[:-1]
        out += [rows[k][1].split("#")[0].strip() for k in keep]
        if block.term[0] in ("fall", "goto"):
            b = block.succ[0]
            continue
        if block.term[0] == "ret":
            return tuple(out) + ("blr",)
        return tuple(out) + (("at", b),)
    return tuple(out) + (("blr",) if b == EXIT else (("at", b),))


def leaves_alike(bl: dict, live: dict, code: Code, ways: list, values: list,
                 given: dict) -> bool:
    """Whether the two ways out of the test, from what the registers hold
    there, end at the same place with the same values.  A branch on a
    number goes one way: the first round knows its index."""
    before, loop = values
    first = loop.copy()                 # the loop's, in its first round
    first.held = dict(given)
    first.held.update((r, settle(v, given)) for r, v in loop.held.items())
    ends = []
    for b, held in ((ways[0], [before.copy()]), (ways[1], [first, loop.copy()])):
        seen = set()
        while b != EXIT and b not in seen:
            seen.add(b)
            for values_ in held:
                for k in bl[b].rows:
                    values_.run(code, k)
            term = bl[b].term
            if term[0] in TESTS:
                side = goes(held[0].fields.get(term[-3]), term)
            else:
                side = 0 if term[0] in ("fall", "goto", "ret") else None
            if side is None:
                break
            b = EXIT if term[0] == "ret" else bl[b].succ[side]
        ends.append((b, held))
    (a, (have,)), (b, (first, want)) = ends
    if a != b:
        return False
    reads = RETURNED if b == EXIT else live[code.past(bl[b].rows[0])]
    return all(first.get(r) == have.get(r) or match(want.get(r), have.get(r), dict(given))
               for r in sorted(reads))


def sense(term: tuple, side: int) -> tuple:
    """(bit, its value) under which the branch goes to that side."""
    return term[-2], term[-1] if side == 1 else not term[-1]


def known(values: Values, term: tuple, side: int, test: tuple) -> None:
    """After a test that two values are equal, what holds the one holds
    the other: a constant the test names."""
    if test[:1] != ("op",) or test[1] not in ("cmpwi", "cmplwi", "cmpdi", "cmpldi") \
            or sense(term, side) != ("eq", True) or signed(test[-2]) is None:
        return
    for r, value in values.held.items():
        if value == test[-1]:
            values.held[r] = ("const", signed(test[-2]))


def pack(op: int, d: int, a: int, n: int) -> int:
    return op << 26 | d << 21 | a << 16 | n & 0xFFFF


def number(r: str) -> int:
    return int(r[1:])


def gives(value: tuple, d: str, end: Values, live_regs: set) -> tuple | None:
    """(the row that puts the value in the register d, the register it
    reads) from what the registers hold."""
    base, n = split(value)
    if d.startswith("r") and value[0] == "const":
        return ((pack(14, number(d), 0, n), "li %s,%d" % (d, n)), None) \
            if -0x8000 <= n < 0x8000 else None
    for q in sorted(set(end.held) | live_regs, key=lambda r: (r[0], len(r), r)):
        if q[0] != d[0] or not q[1:].isdigit():
            continue
        other, m = split(end.get(q))
        if other != base or not -0x8000 <= n - m < 0x8000:
            continue
        if d[0] == "f":
            return ((63 << 26 | number(d) << 21 | number(q) << 11 | 72 << 1,
                     "fmr %s,%s" % (d, q)), q) if n == m else None
        if n == m:
            return ((31 << 26 | number(q) << 21 | number(d) << 16 | number(q) << 11 | 444 << 1,
                     "mr %s,%s" % (d, q)), q)
        if q != "r0":
            return ((pack(14, number(d), number(q), n - m), "addi %s,%s,%d" % (d, q, n - m)), q)
    return None


def moves(needs: dict, end: Values, live_regs: set) -> list | None:
    """The rows that give each register its value, none written before
    another row reads it."""
    todo = {}
    for d, value in needs.items():
        found = gives(value, d, end, live_regs)
        if found is None:
            return None
        todo[d] = found
    out = []
    while todo:
        free = next((d for d in sorted(todo)
                     if not any(q == d for x, (_r, q) in todo.items() if x != d)), None)
        if free is None:
            return None
        out.append(todo.pop(free)[0])
    return out


class Entry:
    """A test before a loop that is one of the loop's."""

    def __init__(self, header, outer: Way, inner: Way, drop: set, add: list,
                 early: int | None = None):
        self.header, self.outer, self.inner, self.drop, self.add = header, outer, inner, drop, add
        self.early = early


def values_to(bl: dict, before: dict, code: Code, way: Way, far: bool,
              early: int | None = None) -> tuple:
    """What the registers hold at the end of the way, its test and what
    they hold there; with `far`, from the first of the blocks only one
    way leads to; `early` is the row of the test's compare when it is
    before the way (`early_compare`)."""
    line = [way.test] + way.rest
    seen = set(line)
    while far and len(before.get(line[0], ())) == 1 and before[line[0]][0] not in seen:
        line.insert(0, before[line[0]][0])
        seen.add(line[0])
    values = Values()
    if early is not None:
        values.run(code, early)
    test = there = None
    for b in line:
        for k in bl[b].rows:
            values.run(code, k)
        if b == way.test and bl[b].term[0] in TESTS:
            field = bl[b].term[-3]
            test = values.fields.get(field), values.sources.get(field)
            there = values.copy()
    return values, test, there


def early_compare(bl: dict, before: dict, body: set, code: Code, b: int) -> int | None:
    """The row that sets the condition field the loop's block b tests, when
    it is in the block before: the scheduler moves a compare over the
    branch of the test a round makes before.  None when something the
    compare reads changes on the way."""
    field = bl[b].term[-3]
    inside = [p for p in before.get(b, ()) if p in body]
    if len(inside) != 1 or any(field in code.written(k) for k in bl[b].rows):
        return None
    later: set = set()
    for k in reversed(bl[inside[0]].rows):
        if field in code.written(k):
            return k if code.kind[k] == ("row",) and not later & set(code.row[k].reads) else None
        later |= set(code.written(k))
    return None


def swapped(test: tuple) -> tuple | None:
    """The test of two values for equality with the values exchanged."""
    if test[:1] == ("op",) and test[1] in ("cmpw", "cmplw", "cmpd", "cmpld", "fcmpu"):
        return test[:-2] + (test[-1], test[-2])
    return None


def next_test(bl: dict, before: dict, body: set, b: int) -> int | None:
    """The block of the loop that tests, or counts, right before b does."""
    inside = [p for p in before.get(b, ()) if p in body]
    if len(inside) != 1:
        return None
    way = way_to(bl, {x: [p for p in v if p in body] for x, v in before.items()}, inside[0], b)
    if way is None or all(s in body for s in bl[way.test].succ):
        return None
    return way.test


def first_round(reads, want: Values, have: Values, given: dict) -> dict:
    """The registers the loop starts with that the registers `reads`, read
    where a round starts, give a value to: what a round leaves there, a
    register or that and a number, is what the code before it has there."""
    out = dict(given)
    for r in sorted(reads):
        value, n = split(want.get(r))
        if value[0] == "reg" and value[1] not in out:
            out[value[1]] = plus(have.get(r), -n)
    return out


def find(bl: dict, rows: list, address: int, start: int) -> Entry | None:
    seen = reached(bl, start)
    before: dict = {}
    for b in seen:
        for s in dict.fromkeys(bl[b].succ):
            before.setdefault(s, []).append(b)
    code = live = None
    for header, body in sorted(loops_of(bl, start).items()):
        outside = [p for p in before[header] if p not in body]
        latches = [p for p in before[header] if p in body]
        if len(outside) != 1 or len(latches) != 1:
            continue
        outer, inner = way_to(bl, before, outside[0]), way_to(
            bl, {b: [p for p in v if p in body] for b, v in before.items()}, latches[0], header)
        if outer is None or inner is None or inner.test == header:
            continue
        a, b = bl[outer.test], bl[inner.test]
        if a.term[0] not in TESTS or b.term[0] not in TESTS:
            continue
        ins = [(outer.rest + [header])[0], (inner.rest + [header])[0]]
        if ins[0] not in a.succ or ins[1] not in b.succ:
            continue
        sides = [a.succ.index(ins[0]), b.succ.index(ins[1])]
        outs = [a.succ[1 - sides[0]], b.succ[1 - sides[1]]]
        if outs[1] in body or outs[0] == header or sense(a.term, sides[0]) != sense(
                b.term, sides[1]):
            continue
        # the loop still ends with a test: the one a round makes before
        last = next_test(bl, before, body, inner.test)
        if last is None or last == inner.test:
            continue
        if bl[last].term[0] in TESTS and not made_before(bl, rows, before, body, outer, last):
            continue
        if code is None:
            code = Code(bl, seen, rows, address)
            live = code.live()
        have, test, there = values_to(bl, before, code, outer, True)
        early = early_compare(bl, before, body, code, inner.test)
        want, tested, here = values_to(bl, before, code, inner, False, early)
        if test is None or tested is None or test[0] is None or tested[0] is None \
                or test[1] is None or want.calls or want.stores:
            continue
        # what the loop does not write keeps the value it has before it
        rows_in = [k for x in body for k in bl[x].rows]
        written = {r for k in rows_in for r in code.written(k)}
        fixed = {r: have.get(r) for k in rows_in for r in code.read(k) if r not in written}
        given: dict = dict(fixed)
        equal = a.term[-2] == "eq"
        reads = live[code.past(bl[header].rows[0])]
        if not same_test(tested[0], test[0], equal, given):
            # what a round leaves in a register is what the first starts
            # with: with that, an index is a number
            given = first_round(reads, want, have, fixed)
            if not same_test(settle(tested[0], given), test[0], equal, given):
                continue
        given = first_round(reads, want, have, given)
        if ending(bl, rows, outs[0]) != ending(bl, rows, outs[1]) \
                and not leaves_alike(bl, live, code, outs, [there, here], given):
            continue
        held = have.copy()              # the test that made it known goes
        known(have, a.term, sides[0], test[0])
        known(want, b.term, sides[1], tested[0])
        if not all(match(want.get(r), have.get(r), given) for r in sorted(reads)
                   if r in want.held or r not in given):
            continue
        reads = live[code.past(bl[inner.test].rows[0])]
        needs = {r: given.get(r, have.get(r)) for r in sorted(reads) if r != "ctr"
                 and given.get(r, have.get(r)) != held.get(r)}
        add = moves(needs, held, set(reads))
        if add is None:
            continue
        return Entry(header, outer, inner, test[1], add, early)
    return None


def made_before(bl: dict, rows: list, before: dict, body: set, outer: Way, last: int) -> bool:
    """Whether the test the loop would end with is made before the loop
    too, right before the one that goes into it - or was, and is known to
    hold: it compares with a constant."""
    b = before.get(outer.test, ())
    way = way_to(bl, before, b[0]) if len(b) == 1 else None
    out = next(s for s in bl[last].succ if s not in body)
    if way is not None and bl[way.test].term[0] in TESTS and any(
            ending(bl, rows, s) == ending(bl, rows, out) for s in bl[way.test].succ):
        return True
    field = bl[last].term[-3]
    for k in reversed(bl[last].rows[:-1]):
        row = Row(rows[k][1])
        if field in row.writes:
            return row.mn in ("cmpwi", "cmplwi", "cmpdi", "cmpldi") and row.shape[-1] != "0"
    return False


def enter(bl: dict, rows: list, address: int, start: int, make) -> bool:
    """Send the code before a loop into it at the test it has a copy of,
    in `bl` and in `rows` (`make` makes a block); whether it did."""
    changed = False
    for _ in range(MAX_ENTRIES):
        entry = find(bl, rows, address, start)
        if entry is None:
            break
        changed = True
        outer, at = entry.outer, entry.inner.test
        if entry.early is not None:         # the compare goes with its test
            block = bl[at]
            rows.append(rows[entry.early])
            bl[at] = make(block.start, block.end, [len(rows) - 1] + block.rows, block.term,
                          block.succ)
        block = bl[outer.test]
        to = (outer.rest + [at])[0]
        line = [outer.test] + outer.rest
        keep = block.rows[:-1]
        bl[outer.test] = make(block.start, block.end, keep, ("fall",), [to])
        # the rows the test took, unless something else reads what they give
        code_rows = set(entry.drop)
        end = bl[line[-1]]
        kept = list(end.rows)
        tail = [kept.pop()] if end.term[0] == "goto" else []
        for row in entry.add:
            rows.append(row)
            kept.append(len(rows) - 1)
        term = ("goto", at) if end.term[0] == "goto" else end.term
        bl[line[-1]] = make(end.start, end.end, kept + tail, term, [at])
        take_out(bl, rows, address, start, code_rows, make)
        for b in line:
            if not bl[b].rows:
                rows.append(NOP)
                bl[b] = make(bl[b].start, bl[b].end, [len(rows) - 1], bl[b].term, bl[b].succ)
    return changed


def take_out(bl: dict, rows: list, address: int, start: int, among: set, make) -> None:
    """Take out the rows, among those given, whose registers nothing reads."""
    while among:
        seen = [b for b in reached(bl, start)]
        for b in seen:
            if not bl[b].rows:
                rows.append(NOP)
                bl[b] = make(bl[b].start, bl[b].end, [len(rows) - 1], bl[b].term, bl[b].succ)
        code = Code(bl, seen, rows, address)
        live = code.live()
        dead = {k for k in among if k in code.row and not any(
            r in live[s] for s in code.after[k] for r in code.written(k))}
        if not dead:
            return
        among = among - dead
        for b in seen:
            if any(k in dead for k in bl[b].rows):
                bl[b] = make(bl[b].start, bl[b].end, [k for k in bl[b].rows if k not in dead],
                             bl[b].term, bl[b].succ)
