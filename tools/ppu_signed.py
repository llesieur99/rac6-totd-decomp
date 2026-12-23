#!/usr/bin/env python3
"""The bytes the code reads as signed ones.

The PowerPC has no load that extends a byte's sign: GCC reads a `signed
char` with `lbz` and extends it with `extsb` in another instruction.  Read
one by one they are an unsigned byte converted, `(signed char)*p`; and the
compiler tests `(signed char)*p != 0` on the unsigned byte itself, where the
retail code tests the one it extended.

`signed_bytes` finds the `lbz` whose value the code only extends, on every
way it takes, and writes the pair as one load of a signed byte, `lba`, and a
copy.  A byte read once unextended stays unsigned.
"""

from __future__ import annotations

import re

import ppu_copies

LOADS = {"lbz": "lba", "lbzx": "lbax"}
ENTRY = -1


def follow(rows: list, address: int) -> list[tuple]:
    """For each row, the rows that may follow it; a way out of the function
    is no row."""
    out = []
    for k, (word, _text) in enumerate(rows):
        op, after = word >> 26, [k + 1]
        if op == 18 and not word & 1:
            jump = ((word & 0x03FFFFFC) ^ 0x02000000) - 0x02000000
            after = [k + jump // 4]
        elif op == 16 and not word & 1:
            jump = ((word & 0xFFFC) ^ 0x8000) - 0x8000
            after = [k + 1, k + jump // 4]
        elif op == 19 and word >> 1 & 0x3FF in (16, 528) and not word & 1 \
                and word >> 21 & 0x14 == 0x14:
            after = []
        out.append(tuple(a for a in after if 0 <= a < len(rows)))
    return out


def signed_bytes(rows: list, address: int) -> list:
    """The rows with the signed bytes read as such; the rows themselves
    when there is none."""
    texts = [t.split("#")[0].strip() for _w, t in rows]
    if not any(t.startswith("extsb") for t in texts) \
            or not any(t.split(" ")[0] in LOADS for t in texts):
        return rows
    after = follow(rows, address)
    row = [ppu_copies.Row(t) for t in texts]
    call = [w >> 26 == 18 and w & 1 or w >> 26 == 19 and w & 1 for w, _t in rows]

    def uses(at: int, name: str) -> set:
        """The rows that read the register as the row `at` leaves it."""
        seen, found = set(), set()
        todo = [0] if at == ENTRY else list(after[at])
        while todo:
            k = todo.pop()
            if k in seen:
                continue
            seen.add(k)
            if name in row[k].reads or not after[k] and name == "r3":
                found.add(k)
            if name not in row[k].writes and not (call[k] and name in ppu_copies.VOLATILE):
                todo += after[k]
        return found

    extended = {k for k, r in enumerate(row) if r.mn == "extsb"}
    loads = {}
    for k, r in enumerate(row):
        if r.mn in LOADS:
            found = uses(k, r.writes[0])
            if found and found <= extended:
                loads[k] = found
    names = {row[k].writes[0] for k in loads}
    others = [uses(k, n) for k, r in enumerate(row) for n in r.writes
              if n in names and k not in loads] + [uses(ENTRY, n) for n in names]
    while True:
        # an `extsb` another value reaches too extends that one
        mixed = set().union(*others) if others else set()
        left = [k for k, found in loads.items() if found & mixed]
        if not left:
            break
        others += [loads.pop(k) for k in left]
    if not loads:
        return rows
    out = list(rows)
    for k, found in loads.items():
        out[k] = (rows[k][0], texts[k].replace(row[k].mn, LOADS[row[k].mn], 1))
        for j in found:
            same = row[j].writes == row[j].reads
            out[j] = (rows[j][0], "nop" if same else re.sub(r"^extsb", "mr", texts[j]))
    return out
