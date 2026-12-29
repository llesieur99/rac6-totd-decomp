/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Restarts the manager's list of started entries from its members.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_7C888`
 * Address  : 0x0007C888 (disc)
 * Extent   : 0x0007C888 .. 0x0007C9C8 (320 bytes, 80 instructions)
 * Callee   : `sub_11650`, at 0x00011650 (disc)
 * Callee   : `sub_10740`, at 0x00010740 (disc)
 * Callee   : `sub_13070`, at 0x00013070 (disc)
 * Global   : `g_10616290`, at 0x10616290 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088B160 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_7C888.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "manager_groups.h"

extern "C" void *sub_11650(int);
extern "C" int sub_10740(unsigned long long, int, int, int, int, int, int, int,
                         long long, long long);
extern "C" void sub_13070(unsigned, int);
extern "C" void sub_7C888(void);

extern "C" void sub_7C888(void)
{
    g_10616290.count = 0;
    if (!g_10616290.members)
        return;
    void *owner = sub_11650(2);
    for (unsigned i = 0; i < g_10616290.list->count; i++) {
        int n = g_10616290.count;
        g_10616290.ids[n] = g_10616290.members[i].flags;
        g_10616290.handles[n] = sub_10740((unsigned)owner, g_10616290.members[i].flags,
                                          0, 0, 0, 0, 0, 0, 0, 255);
        sub_13070(g_10616290.handles[g_10616290.count], 1);
        g_10616290.count++;
    }
}
