/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine that calls nothing.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1E08A0`
 * Address  : 0x001E08A0 (disc)
 * Extent   : 0x001E08A0 .. 0x001E08D4 (52 bytes, 13 instructions)
 * Global   : `g_101EFB20`, at 0x101EFB20 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00895458 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions -fno-rtti -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

#include "RecordPool_1E0128.h"


extern "C" RecordPool g_101EFB20;

extern "C"
Record *sub_1E08A0(unsigned int index)
{
    if (g_101EFB20.count > index)
        return &g_101EFB20.records[index];
    return 0;
}
