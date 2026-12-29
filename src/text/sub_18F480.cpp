/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_18F480`
 * Address  : 0x0018F480 (disc)
 * Extent   : 0x0018F480 .. 0x0018F4E8 (104 bytes, 26 instructions)
 * Callee   : `sub_132D0`, at 0x000132D0 (disc)
 * Callee   : `sub_BF178`, at 0x000BF178 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_18F480.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "motion_point.h"
extern "C" void sub_132D0(int),sub_BF178(Object *);
extern "C" void sub_18F480(Object *p)
{
    if (p->flags & 2048) {
        if (p->flags & 4096)
            sub_132D0(7);
        else
            sub_132D0(3);
    }
    sub_BF178(p);
}
