/*
 * Target   : EU (BCES00052)
 * Address  : 0x00141318 (disc)
 * Extent   : 0x00141318 .. 0x00141660 (840 bytes, 210 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089240C, 0x00892410, 0x00892414, 0x00892418, 0x0089241C, 0x00892420 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "clip_break.h"

typedef struct {
    char pad_0[0x10];
    Unit *unit;
    float f14, f18;
} Action;

extern void sub_11230(Entry *, Clip *, float, float, float);

void sub_141318(Action *a)
{
    Unit *u;
    Word index;
    u = a->unit;
    index = pick_clip(u, 1, u->f5b4);
    if (index != -1)
        sub_11230(a->unit->entry, &a->unit->entry->model->clips[index], 0.0f, 1.0f, 0.05f);
    a->f18 = 8.0f;
    a->f14 = 9999999.0f;
}
