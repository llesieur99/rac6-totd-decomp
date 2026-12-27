/*
 * Target   : EU (BCES00052)
 * Address  : 0x00172830 (disc)
 * Extent   : 0x00172830 .. 0x001728E0 (176 bytes, 44 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892E84, 0x00892E88, 0x00892E8C, 0x00892E90 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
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
void sub_172830(Action *a)
{
    Phase *p = &a->phase;
    unsigned char fresh = p->fresh;
    p->fresh = 0;
    if (fresh) {
        Entry *e = a->unit->entry;
        sub_11230(e, e->model->clips+11, 0, 1.6f, 0.5f);
    }
    if (sub_11330(a->entry)) change(p,1);
}
