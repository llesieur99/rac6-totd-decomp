#!/usr/bin/env python3
"""The jump tables of a `switch`, read as the tests they stand for.

GCC makes a `switch` of many close values a table: the value is checked
against the last one (`cmplwi`, `bgt` to the default), the table's address is
loaded from the TOC, the entry added to it, and the code jumps there
(`mtctr`, `bctr`).  The table follows the jump, one word a value, each the
distance from the table to the code of its case.

`expanded` writes the same function without its tables: at the place of each
jump, one test and one branch for each piece of code the table reaches, then a
branch to the default.  The branches and the calls around are moved with the
code they reach.  The lifter reads that function as any other, `ppu_switch`
makes the tests a `switch`, and `labelled` gives each case the other values
the table sends to it.
"""

from __future__ import annotations

import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from ppu_lift import Unknown  # noqa: E402

BLR_WORD, BCTR_WORD = 0x4E800020, 0x4E800420
CASE_BRANCH = "beq cr5,0"      # the branch of a case, in the rows `expanded` writes
FAR = 40                # the rows between the check of the value and the jump
SHIFT = re.compile(r"(?:rldic|rlwinm|rldicr|sldi|slwi) r(\d+),r(\d+),2\b")
COMPARE = re.compile(r"cmpl[wd]i (?:cr\d,)?(r\d+),(\w+)")
SWITCH = re.compile(r"( *)switch \((.*)\) \{")
CASE = re.compile(r"( *)(?:case (-?\w+)|default):( \{)?")
BIAS = re.compile(r"(?:\((?:unsigned )?int\))?\((\w[\w>.\-]*|\(.*\)) ([+-]) (-?(?:0x[0-9a-f]+|\d+))\)")


def plain(text: str) -> str:
    return text.split("#")[0].strip()


def moved(word: int, by: int) -> int:
    """The branch word whose target is `by` bytes further."""
    if word >> 26 == 18:
        return (word & 0xFC000003) | ((word + by) & 0x03FFFFFC)
    far = (((word & 0xFFFC) ^ 0x8000) - 0x8000) + by
    if not -0x8000 <= far < 0x8000:
        raise Unknown("a branch too far")
    return (word & 0xFFFF0003) | (far & 0xFFFC)


def target_of(word: int, at: int) -> int | None:
    """Where a relative branch or call goes."""
    if word >> 26 == 18 and not word & 2:
        return at + (((word & 0x03FFFFFC) ^ 0x02000000) - 0x02000000)
    if word >> 26 == 16 and not word & 2:
        return at + (((word & 0xFFFC) ^ 0x8000) - 0x8000)
    return None


def writes(text: str) -> str | None:
    """The general register an instruction writes, when it writes one."""
    m = re.match(r"(?!st|cmp|b|mt|nop)[\w.]+ (r\d+)\b", text)
    return m[1] if m else None


class Table:
    """One jump table: the row of its jump, the rows only it needs, the
    register of its value, the values of each piece of code, by the row it
    starts at, the row of the default (None for a return), the row of the
    check, and where the TOC holds its address, from the TOC's base."""

    def __init__(self, at, size, drop, value, cases, default, check, entry):
        self.at, self.size, self.drop, self.value = at, size, drop, value
        self.cases, self.default, self.check, self.entry = cases, default, check, entry

    def ends(self) -> list[int]:
        """The first and the last value, when the table sends them to the
        default: the source names them beside it."""
        known = {v for vs in self.cases.values() for v in vs}
        return [v for v in (0, self.size - 1) if v not in known]


def before(texts: list, k: int, register: str, what: str) -> int:
    """The row before `k` that writes the register, with that instruction."""
    for i in range(k - 1, max(-1, k - FAR), -1):
        if writes(texts[i]) == register:
            if not re.match(what, texts[i]):
                break
            return i
    raise Unknown("a jump table of another form")


def entries(rows: list, at: int) -> list[int]:
    """The row each entry of the table after the jump goes to."""
    out = []
    for w, text in rows[at + 1:]:
        if not text.startswith(".long"):
            break
        far = (w ^ 0x80000000) - 0x80000000
        if far % 4:
            return []
        out.append(at + 1 + far // 4)
    return out


def reached(rows: list) -> set[int]:
    """The rows the jump tables of the function go to."""
    return {k for i, (w, _t) in enumerate(rows) if w == BCTR_WORD for k in entries(rows, i)
            if 0 <= k < len(rows)}


def count(rows: list) -> int:
    """How many jump tables the function holds."""
    return sum(w == BCTR_WORD and bool(entries(rows, i)) for i, (w, _t) in enumerate(rows))


def table_at(rows: list, texts: list, at: int) -> Table:
    goes = entries(rows, at)
    size = len(goes)
    if not size:
        raise Unknown("indirect branch")
    if any(not 0 <= k < len(rows) or at < k <= at + size for k in goes):
        raise Unknown("a jump table that leaves the function")
    jump = next((i for i in range(at - 1, max(-1, at - 9), -1) if texts[i].startswith("mtctr ")), None)
    if jump is None:
        raise Unknown("indirect branch")
    add = before(texts, jump, texts[jump].split()[1], r"add ")
    names = re.findall(r"r\d+", texts[add])[1:]
    for k in range(2):
        try:
            sign = before(texts, add, names[k], r"extsw ")
        except Unknown:
            continue
        base = names[1 - k]
        break
    else:
        raise Unknown("a jump table of another form")
    load = before(texts, sign, texts[sign].split(",")[1], r"lwzx ")
    index = [r for r in re.findall(r"r\d+", texts[load])[1:] if r != base]
    if len(index) != 1:
        raise Unknown("a jump table of another form")
    shift = before(texts, load, index[0], SHIFT.pattern)
    first = next((i for i in range(load - 1, -1, -1) if writes(texts[i]) == base), None)
    if first is None or not re.match(r"lwz r\d+,-?\w+\(r2\)", texts[first]):
        raise Unknown("a jump table of another form")
    check, default, start = checked(rows, texts, at)
    compare = next((i for i in range(check - 1, max(-1, check - FAR), -1)
                    if texts[i].startswith("cmpl") and field(texts[i]) == field(texts[check])), None)
    parts = compare is not None and COMPARE.fullmatch(texts[compare])
    if not parts or int(parts[2], 0) != size - 1:
        raise Unknown("a jump table whose value is not checked")
    drop = {check, shift, first, load, sign, add, jump, at}
    way = [i for i in [*range(compare, check), *range(start, at)] if i not in drop]
    copied = SHIFT.match(texts[shift])
    value = parts[1]
    if any(writes(texts[i]) == value for i in way):
        # the copy of it the entry's place is made of, when that is all of it
        value = "r" + copied[2]
        made = next((texts[i] for i in range(shift - 1, -1, -1) if writes(texts[i]) == value), "")
        copy = r"(?:mr|extsw|clrldi|clrlwi) %s,%s(?:,\d+)?" % (value, parts[1])
        if value == parts[1] or not re.fullmatch(copy, made) \
                or texts[shift].startswith("rlwinm") and not texts[shift].endswith((",0,29", ",0,31")) \
                or any(writes(texts[i]) == value for i in way if i > shift):
            raise Unknown("a jump table whose value is lost")
    cases: dict[int, list[int]] = {}
    for v, k in enumerate(goes):
        if k != default:
            cases.setdefault(k, []).append(v)
    entry = int(re.search(r",(-?\w+)\(r2\)", texts[first])[1], 0)
    return Table(at, size, drop, value, cases, default, check, entry)


def field(text: str) -> str:
    m = re.search(r"\b(cr\d)\b", text)
    return m[1] if m else "cr0"


def checked(rows: list, texts: list, at: int) -> tuple[int, int | None, int]:
    """The row that sends the other values to the default, the row of the
    default (None for a return), and the row the code goes on from to the
    jump: `bgt` before the jump, or `ble` to the code that jumps."""
    for i in range(at - 1, max(-1, at - FAR), -1):
        name = texts[i].split(" ")[0].rstrip("+-")
        if name == "bgt":
            return i, i + (target_of(rows[i][0], 0) or 0) // 4, i + 1
        if name == "bgtlr":
            return i, None, i + 1
        if name.startswith(("b", ".long")) and name not in ("bl", "bctrl"):
            break
    for i, t in enumerate(texts):
        if t.split(" ")[0].rstrip("+-") == "ble":
            k = i + target_of(rows[i][0], 0) // 4
            if at - FAR < k <= at and not any(x.startswith("b") for x in texts[k:at]):
                return i, i + 1, k
    raise Unknown("a jump table whose value is not checked")


def tables(rows: list) -> list[Table]:
    texts = [plain(t) for _w, t in rows]
    return [table_at(rows, texts, i) for i, (w, _t) in enumerate(rows)
            if w == BCTR_WORD and i + 1 < len(rows) and texts[i + 1].startswith(".long")]


def expanded(rows: list, address: int) -> tuple[list, list[Table]]:
    """The function with a test for each case in place of its jump tables,
    and the tables; the rows as they are when there is none."""
    found = tables(rows)
    if not found:
        return rows, []
    # each new row: (word, text, the old row it goes to or None, the old row
    # it was or None)
    new, place = [], {}
    drop = {k for t in found for k in t.drop} | \
        {k for t in found for k in range(t.at + 1, t.at + 1 + t.size)}
    jumps = {t.at: t for t in found}
    checks = {t.check: t for t in found}
    for k, (w, text) in enumerate(rows):
        place[k] = len(new)
        if k in jumps:
            t = jumps[k]
            for to, values in t.cases.items():
                new.append((0, "cmpwi cr5,%s,%d" % (t.value, values[0]), None, None))
                new.append((0x40000000 | 12 << 21 | 22 << 16, CASE_BRANCH, to, None))
            new.append((BLR_WORD, "blr", None, None) if t.default is None
                       else (0x48000000, "b 0", t.default, None))
        elif k in checks and plain(text).startswith("ble"):
            new.append((0x48000000, "b 0", k + target_of(w, 0) // 4, None))
        elif k not in drop:
            to = target_of(w, 0)
            inside = to is not None and 0 <= k + to // 4 < len(rows)
            new.append((w, text, k + to // 4 if inside else None, k))
    out = []
    for n, (w, text, to, was) in enumerate(new):
        if to is not None:
            here = target_of(w, 0)
            out.append((moved(w, 4 * (place[to] - n) - here), text))
        elif was is not None and target_of(w, 0) is not None:
            out.append((moved(w, 4 * (was - n)), text))       # out of the function
        else:
            out.append((w, text))
    return out, found


def slots(rows: list, base: int, known: list[int], found: list[Table]) -> list[int]:
    """The TOC entries the code reads, with those of its tables, in the
    order it reads them."""
    wanted, out = set(known) | {base + t.entry for t in found}, []
    for _w, text in rows:
        m = re.match(r"l\w+ \w+,(-?\w+)\(r2\)", text)
        if m and base + int(m[1], 0) in wanted and base + int(m[1], 0) not in out:
            out.append(base + int(m[1], 0))
    return out + [s for s in known if s not in out]


# ---------------------------------------------------------------- the text
def shifted(value: str) -> tuple[str, int]:
    """The value a `switch` tests without the constant the compiler takes
    from it, and what to add to its cases."""
    m = BIAS.fullmatch(value) or BIAS.fullmatch("(%s)" % value)
    if not m:
        return value, 0
    c = int(m[3], 0)
    return m[1], c if m[2] == "-" else -c


def labelled(code: str, found: list[Table]) -> str | None:
    """The code with every value of each table beside the first one of its
    case; None when a table is not a `switch` of the code."""
    lines = code.split("\n")
    left = list(found)
    k = 0
    while k < len(lines):
        m = SWITCH.fullmatch(lines[k])
        if not m:
            k += 1
            continue
        end, depth = k, 1       # a case's own braces close where the switch's do
        while depth:
            end += 1
            depth += lines[end].count("{") - lines[end].count("}")
        labels = {i: c for i in range(k + 1, end)
                  if (c := CASE.fullmatch(lines[i])) and c[1] == m[1]}
        seen = {int(c[2], 0) for c in labels.values() if c[2]}
        table = next((t for t in left if seen and seen <= {v[0] for v in t.cases.values()}
                      and len(t.cases) - len(seen) <= 1), None)
        if table is None:
            k += 1
            continue
        left.remove(table)
        value, add = shifted(m[2])
        more = {vs[0]: vs for vs in table.cases.values()}
        out = ["%sswitch (%s) {" % (m[1], value)]
        for i in range(k + 1, end):
            c = labels.get(i)
            if c is None:
                out.append(lines[i])
                continue
            values = more[int(c[2], 0)] if c[2] else \
                table.ends() + [v for f, vs in more.items() if f not in seen for v in vs]
            names = ["case %d" % (v + add) for v in values]
            names += [] if c[2] else ["default"]
            out += ["%s%s:" % (c[1], n) for n in names]
            out[-1] += c[3] or ""
        lines[k:end] = out
        k += 1
    return None if left else "\n".join(lines)
