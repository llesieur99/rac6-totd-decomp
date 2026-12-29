/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_C6E38`
 * Address  : 0x000C6E38
 * Extent   : 0x000C6E38 .. 0x000C6F00 (200 bytes, 50 instructions)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008902B4, 0x008902B8, 0x008902BC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_C6E38.cpp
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

#include "c_channels.h"

extern "C" unsigned char sub_14000(char *, float *, float);
extern char g_10731DA0[];

extern "C" void sub_C6E38(Channels *channels)
{
    unsigned i;
    for (i = 0; i < 5; i++) {
        if (channels->values[i] > 0.0f) {
            if (sub_14000(g_10731DA0, &channels->values[i], 1.0f))
                channels->pending |= 1u << i;
        }
    }
}
