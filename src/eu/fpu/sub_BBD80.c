/*
 * Target   : EU (BCES00052)
 * Address  : 0x000BBD80 (disc)
 * Extent   : 0x000BBD80 .. 0x000BBE70 (240 bytes, 60 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008900F8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *
 * Not pure C evidence: the branchless max uses `ppu_fsub` and `ppu_fsel`
 * from `FPU.h`.
 */
#include "FPU.h"

typedef struct {
    int id;
    float val;
    float timer;
    int src;
} Entry;

typedef struct {
    char pad_00[0x98];
    Entry entries[2];
} Obj;

void sub_BBD80(Obj *p0, int p1, float p2, int p3, float p4)
{
    int slot = -1;
    int i;

    if (p1 == 0 || p2 <= 0.0f || p3 == 0 || p4 <= 0.0f)
        return;

    for (i = 0; i < 2; i++) {
        if (p0->entries[i].id == p3 && p0->entries[i].src == p1) {
            float cur = p0->entries[i].timer;
            p0->entries[i].val = p2 + p0->entries[i].val;
            p0->entries[i].timer = ppu_fsel(ppu_fsub(cur, p4), cur, p4);
            return;
        }
        if (slot < 0 && p0->entries[i].id == 0) {
            slot = i;
        }
    }

    if (slot >= 0) {
        p0->entries[slot].id = p3;
        p0->entries[slot].timer = p4;
        p0->entries[slot].val = p2;
        p0->entries[slot].src = p1;
    }
}
