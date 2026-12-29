/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: one calls the other as a routine of
 * its own file, and the compiler makes the call so only when it has both.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1E0128`
 * Address  : 0x001E0128 (disc)
 * Extent   : 0x001E0128 .. 0x001E0260 (312 bytes, 78 instructions)
 * Symbol   : `sub_1E02F8`
 * Address  : 0x001E02F8 (disc)
 * Extent   : 0x001E02F8 .. 0x001E0330 (56 bytes, 14 instructions)
 * Global   : `g_101EFB20`, at 0x101EFB20 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00895458 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-exceptions -fno-rtti -ffunction-sections
 *
 * The two were matched on the European disc, BCES00052 v01.00, and have
 * the disc's addresses here; the gate has not been run on them on the
 * US disc.
 * The names, the types and the layouts are inferences.
 */

#include "RecordPool_1E0128.h"

extern "C" RecordPool g_101EFB20;

static inline Record *claim_small(int slot, int id)
{
    if (g_101EFB20.small[slot] == 0xffff) {
        g_101EFB20.small[slot] = g_101EFB20.count;
        Record *r = &g_101EFB20.records[g_101EFB20.small[slot]];
        r->f4 = id;
        r->f6 = 0;
        r->f8 = 0;
        r->f0 = 0.0f;
        g_101EFB20.count++;
        return r;
    }
    return &g_101EFB20.records[g_101EFB20.small[slot]];
}

static inline Record *claim_large(int slot, int id)
{
    if (g_101EFB20.large[slot] == 0xffff) {
        g_101EFB20.large[slot] = g_101EFB20.count;
        Record *r = &g_101EFB20.records[g_101EFB20.large[slot]];
        r->f4 = id;
        r->f6 = 0;
        r->f8 = 0;
        r->f0 = 0.0f;
        g_101EFB20.count++;
        return r;
    }
    return &g_101EFB20.records[g_101EFB20.large[slot]];
}

extern "C"
Record *sub_1E0128(int id)
{
    if ((unsigned int)id > 9999)
        return claim_small((unsigned short)(id - 10000), id);
    return claim_large(id, id);
}

extern "C"
void sub_1E02F8(int id)
{
    Record *r = sub_1E0128(id);
    if (r) {
        r->f8 = 0;
        r->f0 = 0.0f;
    }
}
