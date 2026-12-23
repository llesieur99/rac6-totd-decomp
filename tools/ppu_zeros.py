#!/usr/bin/env python3
"""The zeros the code stores as floats.

GCC holds one register for each constant and type: the integers a function
sets to 0 share a register, and a `float` set to 0.0f, which it writes with
the same `stw`, takes another.  Where two registers hold 0 at once, one of
them is a float's: the code says which fields are floats though it reads
none of them.

`float_zeros` gives the ways to read the function's zeros: for each group of
registers that hold 0 together, one that is only stored as a word is a
float's.  The one next to other floats comes first.  A store of a float's
zero is written `stwf`, which the lifter reads as `*(float *)p = 0.0f`.
"""

from __future__ import annotations

import re

import ppu_copies
import ppu_signed

STORE = re.compile(r"(\w+) (r\d+), ?(-?\w+)\((r\d+)\)")
FLOATS = ("stfs", "lfs", "stfsu", "lfsu")
MOST = 3                # the ways to read one function


def float_zeros(rows: list, address: int = 0) -> list[list]:
    """The rows with the zeros of floats marked, one list a way; none when
    no two registers hold 0 at once."""
    texts = [t.split("#")[0].strip() for _w, t in rows]
    zeros = [k for k, t in enumerate(texts) if re.fullmatch(r"li r\d+, ?0", t)]
    if len(zeros) < 2 or not any(t.startswith("stw") for t in texts):
        return []
    after = ppu_signed.follow(rows, address)
    row = [ppu_copies.Row(t) for t in texts]
    call = [w >> 26 == 18 and w & 1 or w >> 26 == 19 and w & 1 for w, _t in rows]

    def life(at: int) -> tuple[set, set]:
        """The rows the value of the row `at` reaches in its register, and
        those that read it."""
        name = row[at].writes[0]
        seen, reads, todo = set(), set(), list(after[at])
        while todo:
            k = todo.pop()
            if k in seen:
                continue
            seen.add(k)
            if name in row[k].reads:
                reads.add(k)
            if name not in row[k].writes and not (call[k] and name in ppu_copies.VOLATILE):
                todo += after[k]
        return seen, reads
    lives = {k: life(k) for k in zeros}

    def useful(k: int, at: int) -> bool:
        """Whether the zero of the row `k` is still to be read at `at`."""
        name, seen, todo = row[k].writes[0], set(), [at]
        while todo:
            j = todo.pop()
            if j in seen or j not in lives[k][0]:
                continue
            seen.add(j)
            if j in lives[k][1]:
                return True
            if name not in row[j].writes:
                todo += after[j]
        return False
    groups = {k: {k} for k in zeros}
    for a in zeros:
        for b in zeros:
            if a != b and row[a].writes != row[b].writes and b in lives[a][0] and useful(a, b) \
                    and groups[a] is not groups[b]:
                whole = groups[a] | groups[b]
                for k in whole:
                    groups[k] = whole
    words = {}                              # zero -> (the stores, how many next to a float)
    near = {(m[2], int(m[1], 0)) for t in texts if t.split(" ")[0] in FLOATS
            and (m := re.search(r", ?(-?\w+)\((r\d+)\)", t))}
    for k in zeros:
        reads = lives[k][1]
        stores = [STORE.fullmatch(texts[j]) for j in reads]
        if reads and all(m and m[1] == "stw" and m[2] == row[k].writes[0] != m[4] and m[4] != "r1"
                         for m in stores):
            words[k] = reads, sum((m[4], int(m[3], 0) + d) in near for m in stores for d in (4, -4))
    choices = []
    for group in {id(g): g for g in groups.values()}.values():
        some = sorted((k for k in group if k in words), key=lambda k: (-words[k][1], k))
        if len(group) > 1 and some:
            choices.append(some)
    out = []
    for i in range(min(MOST, max(map(len, choices), default=0))):
        chosen = {some[min(i, len(some) - 1)] for some in choices}
        others = {j for k in zeros if k not in chosen for j in lives[k][1]}
        marked = {j for k in chosen for j in words[k][0]} - others
        if marked:
            out.append([(w, re.sub(r"^stw", "stwf", texts[j]) if j in marked else t)
                        for j, (w, t) in enumerate(rows)])
    return out
