/*
 * Target   : EU (BCES00052)
 * Address  : 0x00140700 (disc)
 * Extent   : 0x00140700 .. 0x00140D08 (1544 bytes, 386 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_12C40`, at 0x00012C40 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008923E8, 0x008923EC, 0x008923F0, 0x008923F4 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "clip_pick.h"

typedef struct {
    char pad_0[4];
    Entry *node;
    char pad_8[4];
    float time;
    Unit *unit;
    float length;
} Action;

extern void sub_11230(Entry *, Clip *, float, float, float);
extern float sub_12C40(Entry *, Word);

void sub_140700(Action *a)
{
    Unit *u = a->unit;
    Word index = pick_clip(u, 13, u->f5b4);
    if (index != -1)
        sub_11230(u->entry, &u->entry->model->clips[index], 0.0f, 1.0f, 0.1f);
    a->length = sub_12C40(a->node, pick_clip(a->unit, 13, a->unit->f5b4));
}
