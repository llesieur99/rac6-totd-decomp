/*
 * Target   : EU (BCES00052)
 * Address  : 0x0013F3B8 (disc)
 * Extent   : 0x0013F3B8 .. 0x0013F728 (880 bytes, 220 instructions)
 * Callee   : `sub_DBED0`, at 0x000DBED0 (disc)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_12C40`, at 0x00012C40 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008923A4, 0x008923B8, 0x008923BC, 0x008923C0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "clip_break.h"

typedef struct {
    char pad_0[0x10];
    Unit *unit;
    char pad_14[0x10];
    float f24;
    unsigned char f28;
} Action;

extern void sub_DBED0(unsigned long long);
extern void sub_11230(Entry *, Clip *, float, float, float);
extern float sub_12C40(Entry *, unsigned long long);

void sub_13F3B8(Action *a)
{
    Unit *u;
    Word index;
    sub_DBED0((unsigned int)a);
    a->f24 = 0.0f;
    u = a->unit;
    index = pick_clip(u, 7, u->f5b4);
    if (index != -1) {
        sub_11230(a->unit->entry, &a->unit->entry->model->clips[index], 0.0f, 1.0f, 0.05f);
        a->f24 = sub_12C40(a->unit->entry, index);
    }
    a->f28 = 0;
}
