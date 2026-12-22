#!/usr/bin/env python3
"""The inline routine many functions hold, read back as one row.

Some routines of the game exist only inside the functions that use them:
the compiler copied their body, their tests included, into each.  Lifted
as any other code, such a body gives a C with its tests and its
arithmetic written out where the result is used, which the compiler
arranges in another way than the call of an inline routine.  This module
finds the rows of one, wherever the scheduler moved them, and puts a row
in their place that ppu_lift.py reads as a call.

`lookups` - the entry a handle names in a table, or 0::

    index = handle & 0xffff;
    if (index > table->last) return 0;
    entry = table->entries + index;
    return entry & ~(((entry->handle - handle) | (handle - entry->handle)) >> 31);

The mask is all ones when the two handles differ, so the routine returns
0 without a second branch.  The low half of a handle is the index, the
rest tells the entries that have used it apart.

Usage: a module of ppu_lift.py and ppu_branch.py; no command of its own.
"""
from __future__ import annotations

import re

NOP = (0, "nop")
# what a call leaves nothing known in
CALL_CLOBBERS = {"r0"} | {"r%d" % i for i in range(3, 13)}
STORES = ("st",)
NO_DEST = ("st", "cmp", "fcmp", "b", "mt", "dc", "tw", "td", "sync", "lwsync", "eieio", "isync", "?")
FIND = "?find"


def parse(text: str) -> tuple[str, list[str]]:
    parts = text.split("#")[0].strip().split(None, 1)
    return parts[0], [o.strip() for o in parts[1].split(",")] if len(parts) > 1 else []


class Rows:
    """The rows of a function, what each writes and reads, and the rows
    that can follow it."""

    def __init__(self, rows: list):
        self.rows = rows
        self.text = [parse(t) for _w, t in rows]
        self.succ, self.writes, self.reads = [], [], []
        for k, (w, _t) in enumerate(rows):
            mn, ops = self.text[k]
            op, n = w >> 26, k + 1
            call = op == 18 and w & 1 or w == 0x4E800421
            follow = [n]
            if op == 16:
                follow = [n, self.jump(k)]
            elif op == 18 and not w & 1:
                follow = [self.jump(k)]
            elif op == 19 and (w >> 1) & 0x3FF in (16, 528) and not call \
                    and (w >> 21) & 0x14 == 0x14:
                follow = []
            self.succ.append([s for s in follow if 0 <= s < len(rows)])
            names = [re.findall(r"\br\d+\b", o) for o in ops]
            dest = names[0][0] if ops and names[0] and not mn.startswith(NO_DEST) else None
            self.writes.append(CALL_CLOBBERS if call else {dest} if dest else set())
            read = {r for i, o in enumerate(names) for r in o
                    if i or dest is None or mn in ("rldimi", "rlwimi")}
            self.reads.append(read)
        self.pred: list[list[int]] = [[] for _ in rows]
        for k, follow in enumerate(self.succ):
            for s in follow:
                self.pred[s].append(k)

    def jump(self, k: int) -> int:
        """The row a branch goes to."""
        w = self.rows[k][0]
        d = w & (0xFFFC if w >> 26 == 16 else 0x3FFFFFC)
        top = 0x8000 if w >> 26 == 16 else 0x2000000
        return k + ((d ^ top) - top) // 4

    def source(self, r: str, k: int) -> int | None:
        """The one row that gives `r` the value row k reads, or None."""
        found, seen, todo = set(), set(), list(self.pred[k])
        while todo:
            j = todo.pop()
            if j in seen:
                continue
            seen.add(j)
            if r in self.writes[j]:
                found.add(j)
            elif self.pred[j]:
                todo += self.pred[j]
            else:
                found.add(-1)
        return found.pop() if len(found) == 1 and -1 not in found else None

    def of(self, r: str, k: int, *names: str) -> int | None:
        """`source`, when it is one of the instructions named."""
        j = self.source(r, k)
        return j if j is not None and self.text[j][0] in names else None

    def used(self, j: int, gone: set) -> bool:
        """Whether a row not in `gone` reads what row j writes."""
        for r in self.writes[j]:
            seen, todo = set(), list(self.succ[j])
            while todo:
                k = todo.pop()
                if k in seen:
                    continue
                seen.add(k)
                if k not in gone and r in self.reads[k]:
                    return True
                if r not in self.writes[k]:
                    todo += self.succ[k]
        return False

    def straight(self, k: int, want: int) -> bool:
        """Whether row `want` follows row k with no test between."""
        seen = set()
        while k not in seen:
            if k == want:
                return True
            seen.add(k)
            if len(self.succ[k]) != 1:
                return False
            k = self.succ[k][0]
        return False


def place(op: str) -> tuple[int, str]:
    d, _, b = op.rstrip(")").partition("(")
    return int(d), b


def lookup(R: Rows, k: int) -> dict | None:
    """The lookup whose last row is row k, an `andc`: the rows it is made
    of and what tells it from another."""
    t = R.text
    if t[k][0] != "andc":
        return None
    mask = R.of(t[k][1][2], k, "srawi")
    if mask is None or t[mask][1][2] != "31":
        return None
    either = R.of(t[mask][1][1], mask, "or")
    if either is None:
        return None
    first, second = (R.of(r, either, "subf") for r in t[either][1][1:])
    if first is None or second is None or t[first][1][1:] != t[second][1][:0:-1]:
        return None
    entry = R.of(t[k][1][1], k, "add")
    if entry is None:
        return None
    # `subf x,a,b` is b - a: the loaded handle first in the first of them
    for loaded, handle, order in ((t[first][1][2], t[first][1][1], 0),
                                  (t[first][1][1], t[first][1][2], 1)):
        load = R.of(loaded, first, "lwz")
        if load is None or R.source(loaded, second) != load:
            continue
        d, b = place(t[load][1][1])
        wide = R.of(b, load, "clrldi")
        if wide is not None and t[wide][1][2] == "32" and R.source(t[wide][1][1], wide) == entry:
            break
    else:
        return None
    for base_reg, scaled in (t[entry][1][1:], t[entry][1][:0:-1]):
        base, times = R.of(base_reg, entry, "lwz"), R.of(scaled, entry, "subf")
        if base is not None and times is not None:
            break
    else:
        return None
    less, more = (R.of(r, times, "rlwinm") for r in t[times][1][1:])
    if less is None or more is None:
        return None
    index = R.of(t[less][1][1], less, "clrlwi")
    if index is None or R.source(t[more][1][1], more) != index or t[index][1][2] != "16" \
            or R.source(t[index][1][1], index) != R.source(handle, min(first, second)):
        return None
    shifts = [int(t[j][1][2]) for j in (more, less)]
    if any(t[j][1][3:] != ["0", str(31 - s)] for j, s in zip((more, less), shifts)):
        return None
    # the test that the index is in the table
    for c, (mn, ops) in enumerate(t):
        if mn != "cmplw":
            continue
        cr = ops[0] if len(ops) == 3 else "cr0"
        for last_reg, index_reg in (ops[-2:], ops[:-3:-1]):
            last = R.of(last_reg, c, "lwz")
            if last is None or R.source(index_reg, c) != index:
                continue
            branch = c + 1
            while branch < len(t) and R.succ[branch] == [branch + 1] and R.rows[branch][0] >> 26 != 19:
                branch += 1
            w = R.rows[branch][0] if branch < len(t) else 0
            if w >> 26 not in (16, 19) or "cr%d" % ((w >> 18) & 7) != cr:
                continue
            side = next((s for s in dict.fromkeys(R.succ[branch]) if R.straight(s, k)), None)
            if side is None:
                continue
            table = place(t[last][1][1])[1]
            if R.source(table, last) != R.source(place(t[base][1][1])[1], base):
                continue
            return {"at": k, "branch": branch, "side": side, "last": last, "table": table,
                    "handle": handle, "first": min(first, second),
                    "rows": [k, mask, either, first, second, load, wide, entry, base, times, less,
                             more, index, c, last, branch],
                    "shape": (place(t[last][1][1])[0], place(t[base][1][1])[0], d,
                              (1 << shifts[0]) - (1 << shifts[1]), order)}
    return None


def lookups(rows: list) -> list:
    """`rows` with each lookup as one row, `?find <register>,<handle>,
    <table>,<the offsets, the size of an entry, the order>`, that the
    code always runs: the test of the index is the routine's own.  The
    rows only it reads do nothing."""
    if not any("andc" in t for _w, t in rows):
        return rows
    R = Rows(rows)
    found = [f for k in range(len(rows)) if (f := lookup(R, k)) is not None]
    if not found:
        return rows
    out = list(rows)
    gone = {j for f in found for j in f["rows"]}
    kept = True
    while kept:
        # a value something else reads too is not the lookup's alone
        kept = {j for j in gone if R.writes[j] and R.used(j, gone)} - {f["at"] for f in found}
        gone -= kept
    for j in gone:
        out[j] = NOP
    for n, f in enumerate(found):
        value, table = "r%d" % (100 + n), "r%d" % (200 + n)
        if not {f["last"], f["first"], f["branch"]} <= gone:
            return rows
        out[f["last"]] = (0, "mr %s,%s" % (table, f["table"]))
        out[f["first"]] = (0, "%s %s,%s,%s,%s" % (FIND, value, f["handle"], table,
                                                  ",".join(map(str, f["shape"]))))
        out[f["at"]] = (0, "mr %s,%s" % (R.text[f["at"]][1][0], value))
        if f["side"] != f["branch"] + 1:
            d = 4 * (f["side"] - f["branch"])
            out[f["branch"]] = (18 << 26 | d & 0x3FFFFFC, "b @")
    return out
