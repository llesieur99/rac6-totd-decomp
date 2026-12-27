/*
 * Target   : EU (BCES00052)
 * Address  : 0x00162CB8 (disc)
 * Extent   : 0x00162CB8 .. 0x00162E28 (368 bytes, 92 instructions)
 * Callee   : `sub_1629F8`, at 0x001629F8 (disc)
 * Callee   : `sub_162AE8`, at 0x00162AE8 (disc)
 * Callee   : `sub_D2080`, at 0x000D2080 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892B30, 0x00892B34, 0x00892B38, 0x00892B50, 0x00892B54 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor.h"

typedef struct {
    char gap[16]; Unit *unit; Phase phase;
    int first; float low, high; char pad[8]; int second;
} Action;
extern void sub_1629F8(Action *) __attribute__((visibility("hidden")));
extern void sub_162AE8(Action *) __attribute__((visibility("hidden")));
extern void sub_D2080(Word);
extern void sub_11230(Entry *, Clip *, float, float, float);

static inline int entered(Phase *p)
{
    int flag = p->fresh;
    p->fresh = 0;
    return flag;
}
static inline void play(Unit *u, int idx, float rate)
{
    if (idx != -1) {
        Entry *e = u->entry;
        sub_11230(e, &e->model->clips[idx], 0, rate, 0.1f);
    }
}
void sub_162CB8(Action *a)
{
    sub_1629F8(a);
    Phase *p = &a->phase;
    switch (p->index) {
    case 0:
        if (entered(p)) {
            float low = a->low, high = a->high;
            unsigned next = g_106755B0 * 214013u + 2531011u;
            g_106755B0 = next >> 1;
            play(a->unit, a->first, low + ((next >> 8)*0x1p-24f)*(high-low));
        }
        break;
    case 1:
        if (entered(p))
            play(a->unit, a->second, 1);
    }
    if (a->unit->f550)
        sub_D2080(a->unit->f550);
    sub_162AE8(a);
}
