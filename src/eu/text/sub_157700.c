/*
 * Target   : EU (BCES00052)
 * Address  : 0x00157700 (disc)
 * Extent   : 0x00157700 .. 0x00157A80 (896 bytes, 224 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892894, 0x00892898, 0x008928A4, 0x008928AC, 0x008928B0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "clip_pick.h"

typedef struct {
    char pad[4];
    Entry *entry;
    char pad8[8];
    Unit *unit;
    Phase phase;
} Action;

extern void sub_11230(Entry *, Clip *, float, float, float);
extern unsigned char sub_11330(Entry *);

void sub_157700(Action *a)
{
    Phase *p = &a->phase;
    unsigned char fresh = p->fresh;
    p->fresh = 0;
    if (fresh) {
        Unit *u = a->unit;
        Word i = pick_clip(u, 32, u->f5b4);
        if (i != -1)
            sub_11230(u->entry, &u->entry->model->clips[i], 0.0f, 1.0f, 0.1f);
    }
    if (sub_11330(a->entry))
        change(p, 2);
}
