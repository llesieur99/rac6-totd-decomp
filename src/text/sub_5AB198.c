/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Reserve an instance for a raw SPU image and copy its name. The
 * signed count selects the instance. The call can change the count,
 * so the increment reads it again while the return keeps the old index.
 * The frame ends at the second return, just before the next descriptor.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Address  : 0x005AB198
 * Extent   : 0x005AB198 .. 0x005AB278 (224 bytes, 56 instructions)
 * TOC      : 0x008AFE5C (disc)
 * Slot     : 0x008A8050 (disc)
 * Global   : `g_106766E8`, at 0x106766E8 (disc)
 * Callee   : `sub_81EDE8`, at 0x0081EDE8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing
 *
 * Compare the linked body and its TOC entry at their disc addresses.
 *     python tools/verify_bodies.py --disc-only sub_5AB198.c
 *
 * The names are aliases. The layout in raw_spu.h models the measured
 * accesses and stride. Unused ranges and original types remain unknown.
 * The flags describe this source. Removing each optional flag changes
 * the result, as do moving the TOC slot and changing the table stride.
 */

#include "raw_spu.h"

extern void sub_81EDE8(char *, const char *, unsigned int);

int sub_5AB198(struct RawImage *image, unsigned int size, const char *name)
{
    int n = g_106766E8.count;
    if (n > 15)
        return -1;

    unsigned long long base = (unsigned int)&g_106766E8;
    struct Instance *slot = (struct Instance *)(unsigned int)
        (base + (unsigned int)n * sizeof(struct Instance));
    slot->size = size;
    slot->field_84 = 0;
    slot->image = image;
    slot->entry = image->entry;
    sub_81EDE8(slot->name, name, sizeof(slot->name));
    slot->name[127] = 0;
    slot->field_ac = -1;
    g_106766E8.count++;
    return n;
}
