/*
 * Target   : EU (BCES00052)
 * Address  : 0x00111868 (disc)
 * Extent   : 0x00111868 .. 0x00111BA8 (832 bytes, 208 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891624, 0x0089162C, 0x00891630, 0x00891634 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "action_clip.h"
typedef struct { char pad[16]; Unit *unit; unsigned char flag, second; } Action;
extern void sub_11230(Entry *, Clip *, float, float, float);
void sub_111868(Action *a)
{
    Unit *u = a->unit;
    Word i = pick_clip(u, 13, u->f5b4);
    if (i != -1)
        sub_11230(u->entry, &u->entry->model->clips[i], 0, 1, 0.2f);
    a->flag = 0;
    a->second = 0;
}
