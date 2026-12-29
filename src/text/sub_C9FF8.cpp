/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine and five branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_C9FF8`
 * Address  : 0x000C9FF8
 * Extent   : 0x000C9FF8 .. 0x000CA0F0 (248 bytes, 62 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_C9FF8.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "places.h"
extern "C" void sub_C9FF8(Places *p);
extern "C" void sub_C9FF8(Places *p)
{
    for (u8 i = 0; i < p->count - 1; i++) {
        for (u8 j = 1; j < p->count; j++) {
            if (p->places[j - 1].rank > p->places[j].rank) {
                Place t = p->places[j];
                p->places[j] = p->places[j - 1];
                p->places[j - 1] = Place(t.node, t.rank, t.room, t.used, t.f_7);
            }
        }
    }
}
