/*
 * Target   : EU (BCES00052)
 * Address  : 0x00108EE8 (disc)
 * Extent   : 0x00108EE8 .. 0x001090C0 (472 bytes, 118 instructions)
 * Callee   : `sub_108C18`, at 0x00108C18 (disc)
 * Callee   : `sub_D2C10`, at 0x000D2C10 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891324, 0x00891330, 0x00891334 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

#include "actor.h"

typedef struct {
    char pad_0[4];
    Entry *node;
    char pad_8[8];
    Unit *unit;
    Phase phase;
    Vec target;
    int first;
    int second;
} Action;

extern void sub_108C18(Action *) __attribute__((visibility("hidden")));
extern void sub_D2C10(Word, const Vec *);
extern void sub_11230(Entry *, Clip *, float, float, float);

static inline int entered(Phase *p)
{
    int flag = p->fresh;
    p->fresh = 0;
    return flag;
}

static inline Vec vec_sub(const Vec *a, const Vec *b)
{
    Vec r;
    r.x = a->x - b->x;
    r.y = a->y - b->y;
    r.z = a->z - b->z;
    r.w = a->w - b->w;
    return r;
}

static inline void play(Unit *u, int idx)
{
    if (idx != -1) {
        Entry *e = u->entry;
        sub_11230(e, &e->model->clips[idx], 0.0f, 1.0f, 0.2f);
    }
}

void sub_108EE8(Action *a)
{
    sub_108C18(a);
    Phase *p = &a->phase;
    switch (p->index) {
    case 0: {
        if (entered(p))
            play(a->unit, a->second);
        Vec d = vec_sub(&a->target, &a->node->pos);
        if (a->unit->f550)
            sub_D2C10(a->unit->f550, &d);
        break;
    }
    case 1:
        if (entered(p))
            play(a->unit, a->first);
        break;
    }
}
