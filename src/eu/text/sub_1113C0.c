/*
 * Target   : EU (BCES00052)
 * Address  : 0x001113C0 (disc)
 * Extent   : 0x001113C0 .. 0x00111700 (832 bytes, 208 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_18EE00`, at 0x0018EE00 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089160C, 0x00891610, 0x00891614, 0x00891618 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "action_clip.h"
typedef struct { char pad[16]; Unit *unit; unsigned char flag; } Action;
extern void sub_11230(Entry *, Clip *, float, float, float);
extern void sub_18EE00(Unit *);
void sub_1113C0(Action *a)
{
    Unit *u = a->unit;
    Word i = pick_clip(u, 12, u->f5b4);
    if (i != -1)
        sub_11230(u->entry, &u->entry->model->clips[i], 0, 1, 0.2f);
    sub_18EE00(a->unit);
}
