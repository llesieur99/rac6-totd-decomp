/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_EDBD0`
 * Address  : 0x000EDBD0 (disc)
 * Extent   : 0x000EDBD0 .. 0x000EDCA4 (212 bytes, 53 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_EDBD0.cpp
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

struct sub_EDBD0_s0 {
    char pad_0[0x10];
    Body *body;
    char pad_14[0xAC - 0x14];
    AimTarget *target;
};

extern "C" void sub_EDBD0(struct sub_EDBD0_s0 *p0)
{
    p0->body->target = p0->target;
    Body *body = p0->body;
    aim(body, &body->f_598, 1);
    p0->body->f_80f = 1;
}
