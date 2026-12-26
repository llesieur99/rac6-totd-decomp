/*
 * Target   : EU (BCES00052)
 * Address  : 0x0010BD50 (disc)
 * Extent   : 0x0010BD50 .. 0x0010BE90 (320 bytes, 80 instructions)
 * Callee   : `sub_D0480`, at 0x000D0480 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891440, 0x00891444, 0x00891448 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 */

#include "actor.h"

typedef struct {
    char pad_0[0x10];
    Unit *unit;
    Phase phase;
    char f_20[0x80];
} Action;

extern void sub_D0480(void *);
extern void sub_11230(Entry *, Clip *, float, float, float);

static inline int entered(Phase *p)
{
    int flag = p->fresh;
    p->fresh = 0;
    return flag;
}

static inline void play(Unit *u, int idx)
{
    Entry *e = u->entry;
    sub_11230(e, &e->model->clips[idx], 0.0f, 1.0f, 0.1f);
}

void sub_10BD50(Action *a)
{
    Phase *p = &a->phase;
    switch (p->index) {
    case 0:
        sub_D0480(a->f_20);
        break;
    case 1:
        if (entered(p))
            play(a->unit, 9);
        break;
    case 2:
        if (entered(p))
            play(a->unit, 10);
        break;
    case 3:
        if (entered(p))
            play(a->unit, 11);
        break;
    }
}
