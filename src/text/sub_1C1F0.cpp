/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of eight calls and seven branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1C1F0`
 * Address  : 0x0001C1F0
 * Extent   : 0x0001C1F0 .. 0x0001C2F0 (256 bytes, 64 instructions)
 * Callee   : `sub_10550`, at 0x00010550 (disc)
 * Callee   : `sub_113F0`, at 0x000113F0 (disc)
 * Callee   : `sub_1DB40`, at 0x0001DB40 (disc)
 * Callee   : `sub_1DCC0`, at 0x0001DCC0 (disc)
 * Callee   : `sub_1DED8`, at 0x0001DED8 (disc)
 * Callee   : `sub_1DF28`, at 0x0001DF28 (disc)
 * Callee   : `sub_1E050`, at 0x0001E050 (disc)
 * Callee   : `sub_1E0B8`, at 0x0001E0B8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_1C1F0.cpp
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

#include "actor.h"

extern "C" unsigned char sub_1E0B8(Unit *);
extern "C" unsigned char sub_1E050(Unit *);
extern "C" unsigned char sub_1DB40(Unit *);
extern "C" unsigned char sub_1DF28(Unit *);
extern "C" unsigned char sub_1DCC0(Unit *);
extern "C" void *sub_10550(void *);
extern "C" int sub_113F0(void *);

extern "C" int sub_1C1F0(Actor *a)
{
    if (sub_1DED8(a->unit)) return 1;
    if (sub_1E0B8(a->unit)) return 1;
    if (sub_1E050(a->unit)) return 1;
    if (sub_1DB40(a->unit)) return 1;
    Unit *target = a->unit->target;
    if (target && sub_113F0(sub_10550((char *)target + 0x14b0)) == 1103)
        return 0;
    if (sub_1DF28(a->unit)) return 1;
    return sub_1DCC0(a->unit);
}
