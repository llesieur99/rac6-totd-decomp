/*
 * Target   : EU (BCES00052)
 * Address  : 0x00109D08 (disc)
 * Extent   : 0x00109D08 .. 0x0010A048 (832 bytes, 208 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089137C, 0x00891380, 0x00891384, 0x00891388 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

#include "action_clip.h"

typedef struct {
    char pad_0[0x10];
    Unit *unit;
    unsigned char f_14;
} Action;

extern void sub_11230(Entry *, Clip *, float, float, float);

void sub_109D08(Action *a)
{
    Unit *u = a->unit;
    Word index = pick_clip(u, 7, u->f5b4);
    if (index != -1)
        sub_11230(u->entry, &u->entry->model->clips[index], 0.0f, 1.0f, 0.1f);
    a->f_14 = 1;
}
