/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1111D8`
 * Address  : 0x001111D8 (disc)
 * Extent   : 0x001111D8 .. 0x001112A0 (200 bytes, 50 instructions)
 * Callee   : `sub_190ED8`, at 0x00190ED8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_1111D8.cpp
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

#include "actor_bounds.h"

struct sub_1111D8_s0 {
    char pad_0[0x10];
    Body *body;

};

extern "C" void sub_190ED8(Body *, int);
extern "C" void sub_1111D8(struct sub_1111D8_s0 *p0)
{
    Body *body = p0->body;
    aim(body, &body->f_598, 1);
    sub_190ED8(p0->body, 0);
}
