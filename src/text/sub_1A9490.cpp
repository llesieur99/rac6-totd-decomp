/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine that calls nothing.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1A9490`
 * Address  : 0x001A9490 (disc)
 * Extent   : 0x001A9490 .. 0x001A958C (252 bytes, 63 instructions)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * BSS      : `g_101D44A0`, at 0x101D44A0 (disc), 400 bytes
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008941F8, 0x008941FC, 0x00894208, 0x0089420C, 0x00894210, 0x00894214, 0x00894218, 0x0089421C, 0x00894220, 0x00894230, 0x00894244, 0x00894250, 0x00894254 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-rtti -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */
#include "Emission_1A9180.h"
Emissions g_101D44A0;

extern "C"
Emission *sub_1A9490(void)
{
    if (!*(bool *)&g_101D44A0.ready_second) {
        set(g_101D44A0.second, 15, 6.0f, 12.0f, 60.0f, 4.0f, 0.5f, -20.0f);
        *(bool *)&g_101D44A0.ready_second = 1;
    }
    g_101D44A0.second.f_18 = random_between(0.7f, 1.2f) * 7.0f;
    g_101D44A0.second.f_1c = random_between(0.7f, 1.2f) * 0.75f;
    return &g_101D44A0.second;
}
