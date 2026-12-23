#!/usr/bin/env python3
"""The routines the compiler finds pure or constant.

With `-funit-at-a-time`, which -O2 turns on, GCC 4 reads the functions of
a file before it compiles them (ipa-pure-const.c).  One without a loop,
that stores nothing outside its frame, and calls only such functions of
its own file, is *pure* - it reads memory at most - or *constant* when it
reads none and takes the address of no object.  A caller in the same file is then compiled
otherwise: the call is one whose result depends on its arguments, its
result is tested as the whole register (`cmpdi r3,0` where another call
gives `cmpwi r3,0`), and what the caller loaded before the call holds
after it.

`found` reads the same from the code of the disc.  The lifter declares the
callee so (`ppu_lift.head_of`), which stands for the routine's body while a
caller is lifted alone; the file that is written holds the routine itself
(`unit_bodies.py`), and the compiler finds it out.
"""

from __future__ import annotations

import re

PURE, CONST = "pure", "const"
# what no pure function has: a system call, a barrier, an atomic access, a
# cache operation, a special register, a trap, a vector store, a call
# through a pointer
NEVER = re.compile(r"(?:sc|sync|lwsync|eieio|isync|l[wd]arx|st[wd]cx|dcb|icb|mftb|mfctr|mfspr|"
                   r"mtspr|mtvrsave|tw|td|stv|bctrl|blrl)")
LOAD = re.compile(r"l(?:[bhwd]|f[sd]|v)[a-z]* ")


def loops(rows: list) -> bool:
    """Whether a path through the function comes back to where it went; a
    branch backwards to a block the paths share does not."""
    after = []
    for i, (word, _text) in enumerate(rows):
        op, to = word >> 26, []
        if op == 16:
            to = [i + (((word & 0xFFFC) ^ 0x8000) - 0x8000) // 4, i + 1]
        elif op == 18 and not word & 1:
            to = [i + (((word & 0x03FFFFFC) ^ 0x02000000) - 0x02000000) // 4]
        elif op != 19 or word >> 1 & 0x3FF not in (16, 528) or word >> 21 & 0x14 != 0x14:
            to = [i + 1]                    # not a return or a jump through ctr
        after.append([k for k in to if 0 <= k < len(rows)])
    done, on_path = set(), set()
    stack = [(0, iter(after[0]))] if rows else []
    on_path.add(0)
    while stack:
        i, left = stack[-1]
        for k in left:
            if k in on_path:
                return True
            if k not in done:
                on_path.add(k)
                stack.append((k, iter(after[k])))
                break
        else:
            stack.pop()
            on_path.discard(i)
            done.add(i)
    return False


def own_state(rows: list, address: int) -> tuple[str | None, list[int]]:
    """(what the function's own instructions make it, or None when it is
    neither, the routines of its own file it calls)."""
    state, called = CONST, []
    for i, (word, text) in enumerate(rows):
        text = text.split("#")[0].strip()
        op = word >> 26
        if op == 18:
            offset = ((word & 0x03FFFFFC) ^ 0x02000000) - 0x02000000
            inside = 0 <= 4 * i + offset < 4 * len(rows)
            if word & 1 or not inside:
                if word & 1 and i + 1 < len(rows) and rows[i + 1][1].split("#")[0].strip() == "nop":
                    return None, []         # a routine of another file
                called.append(address + 4 * i + offset)
        elif op == 16:
            pass
        elif NEVER.match(text) or text.startswith("st") and not text.endswith("(r1)"):
            return None, []
        elif LOAD.match(text) and not text.endswith("(r1)") \
                and not (text.startswith(("lfs", "lfd")) and text.endswith("(r2)")):
            state = PURE                    # a load, or the address of an object
    if loops(rows):
        return None, []
    return state, called


RETURN = re.compile(r"b(?:eq|ne|lt|gt|le|ge|so|ns)?lr")
SETTER = re.compile(r"(\S+) r3,(.*)")


def result(rows: list) -> str | None:
    """The type of the value the routine returns, as its last instructions
    before each return show it: `extsw r3,rN` for an `int`, a word loaded
    or cut to 32 bits for an `unsigned int`; None when they do not say."""
    texts = [t.split("#")[0].strip() for _w, t in rows]
    kinds = set()
    for i, text in enumerate(texts):
        if not RETURN.match(text):
            continue
        for back in reversed(texts[:i]):
            m = SETTER.match(back)
            if back.startswith("b"):
                return None
            if m and not back.startswith(("st", "cmp")):
                kinds.add("int" if m[1] in ("extsw", "lwa") else
                          "unsigned int" if m[1] == "lwz" or m[1] == "clrldi"
                          and m[2].endswith(",32") else None)
                break
        else:
            return None
    return kinds.pop() if len(kinds) == 1 else None


def found(listing: dict) -> dict[int, str]:
    """address -> "pure" or "const" of each such function of the listing."""
    states, calls = {}, {}
    for k, rows in listing.items():
        state, called = own_state(rows, int(k, 16)) if rows else (None, [])
        if state is not None:
            states[int(k, 16)], calls[int(k, 16)] = state, called
    changed = True
    while changed:
        changed = False
        for a in list(states):
            seen = [states.get(c) for c in calls[a]]
            if None in seen:
                del states[a]
                changed = True
            elif PURE in seen and states[a] == CONST:
                states[a] = PURE
                changed = True
    return states
