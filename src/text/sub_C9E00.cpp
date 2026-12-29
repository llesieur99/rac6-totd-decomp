/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_C9E00`
 * Address  : 0x000C9E00
 * Extent   : 0x000C9E00 .. 0x000C9E80 (128 bytes, 32 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_C9E00.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "places.h"
extern "C" Place *sub_C9E00(Places *p);
/* The first place that still has room. */
extern "C" Place *sub_C9E00(Places *p)
{
    unsigned count = p->count;
    for (u8 i = 0; i != count; i++)
        if (p->places[i].used < p->places[i].room)
            return &p->places[i];
    return 0;
}
