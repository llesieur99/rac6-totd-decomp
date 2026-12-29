/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_C9FA8`
 * Address  : 0x000C9FA8
 * Extent   : 0x000C9FA8 .. 0x000C9FF4 (76 bytes, 19 instructions)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008903B4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_C9FA8.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "places.h"
extern "C" unsigned g_106755B0;
static inline unsigned random_below(unsigned n)
{
    g_106755B0 = (g_106755B0 * 0x343FD + 0x269EC3) >> 1;
    return g_106755B0 % n;
}
extern "C" Place *sub_C9FA8(Places *p);
extern "C" Place *sub_C9FA8(Places *p)
{
    u8 i = random_below(p->count - 1);
    return &p->places[i];
}
