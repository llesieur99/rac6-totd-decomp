/*
 * Target   : EU (BCES00052)
 * Address  : 0x00160FD8 (disc)
 * Extent   : 0x00160FD8 .. 0x00161228 (592 bytes, 148 instructions)
 * Callee   : `sub_160898`, at 0x00160898 (disc)
 * Callee   : `sub_D2818`, at 0x000D2818 (disc)
 * Callee   : `sub_D09F8`, at 0x000D09F8 (disc)
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_D0400`, at 0x000D0400 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892AA8, 0x00892AC8, 0x00892ACC (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor.h"
typedef struct {
    char head[4]; Entry *node; char gap[8]; Unit *unit;
    char pad[12], action[128]; Phase phase; int first, second, third;
    char tail[8]; Vec point;
} Action;
extern void sub_160898(Action *) __attribute__((visibility("hidden")));
extern void sub_D2818(Word, Vec *, Vec *, int);
extern void sub_D09F8(void *);
extern void sub_D0400(void *);
extern int sub_10DC0(Entry *);
extern void sub_11230(Entry *, Clip *, float, float, float);

static inline void play(Action *a, int *index)
{
    if (sub_10DC0(a->node) != *index && *index != -1) {
        Entry *e = a->unit->entry;
        sub_11230(e, &e->model->clips[*index], 0, 1, 0.25f);
    }
}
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

void sub_160FD8(Action *a)
{
    sub_160898(a);
    Phase *p = &a->phase;
    switch (p->index) {
    case 1:
        if (entered(p))
            play(a, &a->first);
        break;
    case 3: {
        if (entered(p))
            play(a, &a->third);
        Vec *v = &a->point, *b = &a->node->pos;
        Vec d = vec_sub(v,b);
        sub_D2818(a->unit->f550, v, &d, 0);
        break;
    }
    case 4:
        if (entered(p))
            sub_D0400(a->action);
        sub_D09F8(a->action);
        break;
    }
}
