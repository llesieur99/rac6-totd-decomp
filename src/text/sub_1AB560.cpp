/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine that calls nothing.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1AB560`
 * Address  : 0x001AB560 (disc)
 * Extent   : 0x001AB560 .. 0x001AB660 (256 bytes, 64 instructions)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * BSS      : `g_101D4630`, at 0x101D4630 (disc), 280 bytes
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00894324, 0x0089432C, 0x00894334, 0x00894344, 0x00894348, 0x00894370, 0x00894374, 0x00894378, 0x0089437C, 0x00894380, 0x00894384, 0x00894388 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-rtti -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */
#include "Emission_1A9180.h"
/* The first 232 bytes hold the records of the two routines before this one. */
struct LaterEmission {
    char pad_0[232];
    unsigned long long ready;
    Emission record;
};
LaterEmission g_101D4630;

extern "C"
Emission *sub_1AB560(void)
{
    if (!*(bool *)&g_101D4630.ready) {
        set(g_101D4630.record, 11, 6.0f, 12.0f, 90.0f, 0.0f, 0.0f, -20.0f);
        *(bool *)&g_101D4630.ready = 1;
    }
    g_101D4630.record.f_18 = random_between(0.8f, 1.2f) * 6.0f;
    g_101D4630.record.f_1c = random_between(0.9f, 1.2f) * 1.25f;
    return &g_101D4630.record;
}
