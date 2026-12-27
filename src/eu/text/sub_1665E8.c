/*
 * Target   : EU (BCES00052)
 * Address  : 0x001665E8 (disc)
 * Extent   : 0x001665E8 .. 0x001666C0 (216 bytes, 54 instructions)
 * Callee   : `sub_166558`, at 0x00166558 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892BDC, 0x00892BE0, 0x00892BE4 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor.h"
typedef struct {
    char gap[4]; Entry *node; char pad[8]; Unit *unit;
    Phase phase; Word first, second;
} Action;
extern void sub_166558(Action *) __attribute__((visibility("hidden")));
extern void sub_11230(Entry *, Clip *, float, float, float);
static inline int entered(Phase *p)
{
    int flag = p->fresh;
    p->fresh = 0;
    return flag;
}
static inline void play(Unit *u, Word i)
{
    if (i != -1) {
        Entry *e = u->entry;
        sub_11230(e, &e->model->clips[i], 0, 1, 0.1f);
    }
}
void sub_1665E8(Action *a)
{
    sub_166558(a);
    Phase *p = &a->phase;
    switch (p->index) {
    case 0:
        if (entered(p)) play(a->unit, a->first);
        break;
    case 1:
        if (entered(p)) play(a->unit, a->second);
    }
}
