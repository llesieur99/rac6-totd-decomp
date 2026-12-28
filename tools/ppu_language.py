#!/usr/bin/env python3
"""The language of the game's files, by address.

The bytes alone rarely say it: the same statements compiled as C and as C++
give the same code for nearly every function.  The disc says it otherwise
(docs/COMPILER.md, the language of the game's files):

* the functions of C++ classes - the destructors its vtables name, the
  constructors of file objects - run from the first to the last address of
  `CPLUSPLUS`, and none lies in the libraries after it;
* the source files the executable names there end in `.cpp`, but for Lua's,
  which end in `.c`.
"""

from __future__ import annotations

# from the first function of a C++ class to the last
CPLUSPLUS = (0x14BF0, 0x692C60)
# inside it, from Lua's first function to the next class: the interpreter, and
# functions no class is found among
C_INSIDE = ((0x667290, 0x690440),)


def is_cplusplus(address: int) -> bool:
    """Whether the function's file was written in C++, as far as the disc
    shows."""
    return CPLUSPLUS[0] <= address < CPLUSPLUS[1] and \
        not any(lo <= address < hi for lo, hi in C_INSIDE)
