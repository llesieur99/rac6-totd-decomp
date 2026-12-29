/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Answers whether the test holds for every member the list counts.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_7C7D8`
 * Address  : 0x0007C7D8 (disc)
 * Extent   : 0x0007C7D8 .. 0x0007C888 (176 bytes, 44 instructions)
 * Callee   : `sub_13A00`, at 0x00013A00 (disc)
 * Global   : `g_10616290`, at 0x10616290 (disc)
 * Global   : `g_10616C18`, at 0x10616C18 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088B160, 0x0088B16C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_7C7D8.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "manager_groups.h"

extern "C" bool sub_13A00(unsigned);
extern unsigned g_10616C18[];
extern "C" int sub_7C7D8(void);

extern "C" int sub_7C7D8(void)
{
    for (unsigned i = 0; i < g_10616290.list->count; i++) {
        if (!sub_13A00(g_10616C18[i]))
            return 0;
    }
    return 1;
}
