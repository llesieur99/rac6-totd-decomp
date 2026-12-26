/*
 * Target   : EU (BCES00052)
 * Address  : 0x0012F770 (disc)
 * Extent   : 0x0012F770 .. 0x0012FAB8 (840 bytes, 210 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891F54, 0x00891F58, 0x00891F5C, 0x00891F60 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "clip_break.h"

typedef struct {
    char pad_0[0x10];
    Unit *unit;
    char pad_14[0xAC];
    Word f_c0;
    Word f_c4;
} Action;

extern void sub_11230(Entry *, Clip *, float, float, float);

void sub_12F770(Action *a)
{
    Unit *u;
    Word index;
    a->f_c4 = 0;
    u = a->unit;
    index = pick_clip(u, 11, u->f5b4);
    if (index != -1)
        sub_11230(u->entry, &u->entry->model->clips[index], 0.0f, 1.0f, 0.5f);
    a->f_c0 = index;
}
