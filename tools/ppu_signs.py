#!/usr/bin/env python3
"""A choice between two words made with the sign of their difference.

The game takes the smaller or the larger of two words without a branch:
the difference is made in a doubleword, `(long long)a - b`, and its sign,
spread over a mask by `>> 63`, keeps the difference or drops it.  The
lifter writes the mask as a doubleword; `with_signs` adds the text where
the mask is a word (`|sign`), which the code shows where `andc` clears a
word with it.
"""

from __future__ import annotations

SPREAD = " >> 63)"


def opened(code: str, end: int) -> int:
    """Where the parenthesis closed just before `end` opens."""
    depth = 0
    for i in range(end - 1, -1, -1):
        depth += (code[i] == ")") - (code[i] == "(")
        if depth == 0:
            return i
    raise ValueError("a parenthesis never opened")


def as_words(code: str) -> str:
    """The code with every mask of a sign converted to `int`."""
    at = 0
    while True:
        at = code.find(SPREAD, at)
        if at < 0:
            return code
        at += len(SPREAD)
        start = opened(code, at)
        if not code.endswith("(int)", 0, start):
            code = code[:start] + "(int)" + code[start:]
            at += len("(int)")


def with_signs(found: list) -> list:
    """The variants, and after each its text with the masks as words."""
    out = []
    for label, flags, code in found:
        out.append((label, flags, code))
        if SPREAD in code:
            out.append((label + "|sign", flags, as_words(code)))
    return out
