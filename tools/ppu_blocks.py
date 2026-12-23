#!/usr/bin/env python3
"""The structures the code copies whole.

GCC 4.1.1 copies a structure of 12 to 64 bytes with loads and stores of its
words (of its doublewords, when it is aligned on 8 bytes): four loads, their
four stores, and so on, each group in registers of its own.  The same words
assigned one member at a time are scheduled otherwise.  A larger structure is
copied by a call of `memcpy`.

`block_copies` reads a lifted code and writes each run of three words or more
that go from one object to another, in the order they have there, as the
assignment of one structure.  The members a run covers become one member of
that structure type in both objects; where the code also uses one of them on
its own, the assignment goes through the member's address.
"""

from __future__ import annotations

import collections
import re

SHORTEST = 3            # words; two are moved in one register
LARGEST = 64            # bytes the compiler copies without a call
UNITS = {"unsigned int": 4, "int": 4, "float": 4, "unsigned long long": 8,
         "long long": 8}
WORD = {4: ("w", "unsigned int"), 8: ("d", "unsigned long long")}

MEMBER = re.compile(r"(\w+)->f_([0-9a-f]+)")
CAST = re.compile(r"\*\(((?:unsigned )?(?:int|long long)|float)(?: const)? \*\)\((.+) \+ 0x([0-9a-f]+)\)")
STRUCT = re.compile(r"^struct (\S+) \{\n((?:    .*\n)+)\};\n", re.M)
FIELD = re.compile(r"^    (.*?)(\*?)f_([0-9a-f]+)(\[.*\])?;$")
TYPED = re.compile(r"struct (\S+) \*(\w+)")
ASSIGN = re.compile(r"^( +)((?:[\w{}]+ )+\*?)?(\w+) = (.+);$")
STORE = re.compile(r"^( +)(.+?) = (.+);$")
DECLARED = re.compile(r" +(?:[\w{}]+ )+\*?(\w+);")

Place = collections.namedtuple("Place", "base offset unit struct")


def balanced(text: str) -> bool:
    depth = 0
    for c in text:
        depth += (c == "(") - (c == ")")
        if depth < 0:
            return False
    return depth == 0


class Code:
    """A lifted code: its structures, what its variables point to, its lines."""

    def __init__(self, code: str):
        self.head, _, body = code.rpartition("\n\n")
        self.lines = body.split("\n")
        self.fields = {}
        for name, inside in STRUCT.findall(code):
            rows = [FIELD.match(line) for line in inside.rstrip("\n").split("\n")]
            self.fields[name] = {
                int(m[3], 16): (m[1].strip() + (" *" if m[2] else ""), m[4])
                for m in rows if m}
        self.points = {v: s for s, v in TYPED.findall(code)}

    def place(self, text: str) -> Place | None:
        """The word of memory a text names, or None."""
        m = MEMBER.fullmatch(text)
        if m:
            struct, offset = self.points.get(m[1]), int(m[2], 16)
            kind, array = self.fields.get(struct, {}).get(offset, (None, None))
            unit = None if array or kind is None else 4 if kind.endswith("*") else UNITS.get(kind)
            return Place(m[1], offset, unit, struct) if unit else None
        m = CAST.fullmatch(text)
        if m and balanced(m[2]):
            return Place(m[2], int(m[3], 16), UNITS[m[1]], None)
        return None


def runs(code: Code) -> list[tuple]:
    """[([(the target's offset, its line, the other lines it takes)], the
    target, the source)] of the words copied in order."""
    names = collections.Counter(re.findall(r"\b\w+\b", "\n".join(code.lines)))
    declared = collections.defaultdict(list)    # {a variable: the lines of its declaration}
    for k, line in enumerate(code.lines):
        m = DECLARED.fullmatch(line)
        if m:
            declared[m[1]].append(k)
    out, block, loads = [], collections.OrderedDict(), {}

    def close():
        for (to, base, delta, unit, into, outof), moves in block.items():
            moves = sorted(set(moves))
            run = moves[:1]
            for move in moves[1:] + [None]:
                if move and move[0] == run[-1][0] + unit:
                    run.append(move)
                    continue
                if len(run) >= SHORTEST:
                    out.append((run, Place(to, run[0][0], unit, into),
                                Place(base, run[0][0] - delta, unit, outof)))
                run = [move]
        block.clear()
        loads.clear()

    for k, line in enumerate(code.lines):
        m = ASSIGN.match(line)
        if m and "->" not in m[3]:
            alone = declared.get(m[3], ())
            source = code.place(m[4]) if names[m[3]] == 2 + len(alone) \
                and len(alone) == (not m[2]) else None
            if source:
                loads[m[3]] = (source, (k, *alone))
                continue
        m = STORE.match(line)
        if not m or re.match(r" +(if|for|while|return|else|do)\b", line) or "{callee" in line:
            close()
            continue
        target = code.place(m[2])
        source, more = loads.get(m[3], (code.place(m[3]), ()))
        if target and source and target.unit == source.unit:
            block.setdefault((target.base, source.base, target.offset - source.offset,
                              target.unit, target.struct, source.struct), []).append(
                                  (target.offset, k, more))
    close()
    return out


def pieces(run: tuple, size: int) -> list[tuple]:
    """A run in structures of at most `size` bytes."""
    moves, target, source = run
    step = size // target.unit
    out = []
    for k in range(0, len(moves), step):
        if len(moves[k:k + step]) >= SHORTEST:
            out.append((moves[k:k + step],
                        target._replace(offset=target.offset + k * target.unit),
                        source._replace(offset=source.offset + k * target.unit)))
    return out


def written(code: Code, copied: list, size: int) -> str | None:
    """The code with its runs, `copied`, as structures of at most `size` bytes."""
    found = [piece for run in copied for piece in pieces(run, size)]
    if not found:
        return None
    lines, gone, kinds = list(code.lines), set(), set()
    for moves, _to, _from in found:
        gone |= {j for _o, k, more in moves for j in (k, *more)}
    rest = "\n".join(x for j, x in enumerate(lines) if j not in gone)
    used = collections.defaultdict(set)
    for name, offset in MEMBER.findall(rest):
        used[code.points.get(name)].add(int(offset, 16))
    whole = collections.defaultdict(dict)       # {structure: {offset: words}}
    places = [(place, len(moves)) for moves, *both in found for place in both]
    for place, count in places:
        if place.struct is not None:
            whole[place.struct].setdefault(place.offset, set()).add((count, place.unit))
    owned = {}
    for struct, spans in whole.items():
        taken = [(o, o + n * u) for o, each in spans.items() for n, u in each]
        for o, each in spans.items():
            n, u = next(iter(each))
            inside = range(o, o + n * u, u)
            clash = len(each) > 1 or any(o < b and a < o + n * u and (a, b) != (o, o + n * u)
                                         for a, b in taken)
            if not clash and not used[struct] & set(inside) \
                    and all(i in code.fields[struct] for i in inside):
                owned[struct, o] = (n, u)

    def name(count: int, unit: int) -> str:
        kinds.add((count, unit))
        return "struct {fn}_%s%d" % (WORD[unit][0], count)

    def side(place: Place, count: int, const: str) -> str:
        if place.struct is None:
            return "*(%s%s *)(%s + 0x%x)" % (name(count, place.unit), const,
                                             place.base, place.offset)
        if (place.struct, place.offset) in owned:
            name(count, place.unit)
            return "%s->f_%x" % (place.base, place.offset)
        return "*(%s%s *)&%s->f_%x" % (name(count, place.unit), const,
                                       place.base, place.offset)

    for moves, to, source in found:
        first = min(k for _o, k, _m in moves)
        indent = re.match(" *", lines[first])[0]
        lines[first] = "%s%s = %s;" % (indent, side(to, len(moves), ""),
                                       side(source, len(moves), " const"))
        gone.discard(first)
    body = "\n".join(x for j, x in enumerate(lines) if j not in gone)

    def fields(m: re.Match) -> str:
        out = []
        for line in m[2].rstrip("\n").split("\n"):
            f = FIELD.match(line)
            at = int(f[3], 16) if f else None
            span = next(((o, n, u) for (s, o), (n, u) in owned.items()
                         if s == m[1] and at is not None and o <= at < o + n * u), None)
            if span is None:
                out.append(line)
            elif at == span[0]:
                out.append("    %s f_%x;" % (name(*span[1:]), at))
        return "struct %s {\n%s\n};\n" % (m[1], "\n".join(out))

    head = STRUCT.sub(fields, code.head + "\n")
    made = "".join("%s {\n    %s %s[%d];\n};\n" % (name(n, u), WORD[u][1], WORD[u][0], n)
                   for n, u in sorted(kinds))
    at = STRUCT.search(head)
    at = at.start() if at else 0
    return (head[:at] + made + head[at:]).rstrip("\n") + "\n\n" + body


def block_copies(code: str) -> list[str]:
    """The ways to write the code's runs of words as structures: the longest
    the compiler copies in place first, then in smaller ones."""
    out, parsed = [], Code(code)
    copied = runs(parsed)
    for size in (LARGEST, LARGEST // 2, LARGEST // 4) if copied else ():
        text = written(parsed, copied, size)
        if text and text not in out:
            out.append(text)
    return out


def with_blocks(variants: list) -> list:
    """The variants [(key, flags, code)], each after its ways with the
    structures copied whole."""
    out, ways = [], {}
    for key, flags, code in variants:
        if code not in ways:
            ways[code] = block_copies(code)
        out += [("%s|whole%s" % (key, k or ""), flags, text)
                for k, text in enumerate(ways[code])]
        out.append((key, flags, code))
    return out
