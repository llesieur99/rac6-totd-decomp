/*
 * Target   : EU (BCES00052)
 * Address  : 0x00109788 (disc)
 * Extent   : 0x00109788 .. 0x00109AC8 (832 bytes, 208 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089134C, 0x0089135C, 0x00891360, 0x00891364 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "action_clip.h"
typedef struct { char pad[16]; Unit *unit; unsigned char flag; } Action;
extern void sub_11230(Entry *, Clip *, float, float, float);
void sub_109788(Action *a)
{
    Unit *u = a->unit;
    Word i = pick_clip(u, 8, u->f5b4);
    if (i != -1)
        sub_11230(u->entry, &u->entry->model->clips[i], 0, 1, 0.1f);
    a->flag = 0;
}

