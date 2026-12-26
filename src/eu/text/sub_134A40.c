/*
 * Target   : EU (BCES00052)
 * Address  : 0x00134A40 (disc)
 * Extent   : 0x00134A40 .. 0x00134D70 (816 bytes, 204 instructions)
 * Callee   : `sub_134428`, at 0x00134428 (disc)
 * Callee   : `sub_133FF0`, at 0x00133FF0 (disc)
 * Callee   : `sub_1347F8`, at 0x001347F8 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Callee   : `sub_D2C10`, at 0x000D2C10 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892040, 0x00892050, 0x00892074 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "move.h"

typedef struct { char data[32]; } Clip;
typedef struct { char pad_0[0x40]; Clip *clips; } Model;
typedef struct { char pad_0[0x54]; Model *model; } Entry;
typedef struct {
    char pad_0[0x14];
    Entry *entry;
    char pad_18[0x538];
    void *target;
} Unit;
typedef struct { unsigned state; float start; unsigned char fresh; } Phase;
typedef struct {
    char pad_0[4];
    Body *node;
    char pad_8[8];
    Unit *unit;
    Phase phase;
    char ref[0x28];
    int index;
    char pad_4c[8];
    int walk;
    char pad_58[4];
    int attack;
} Action;

extern void sub_134428(Action *) __attribute__((visibility("hidden")));
extern void sub_133FF0(Action *) __attribute__((visibility("hidden")));
extern void sub_1347F8(Action *) __attribute__((visibility("hidden")));
extern Vec sub_13310(void *);
extern int sub_10DC0(Body *);
extern void sub_D2C10(void *, Vec *);
extern void sub_11230(Entry *, Clip *, float, float, float);

static inline void aim(Action *a)
{
    Vec at = sub_13310(a->ref);
    Vec d = vec_sub(&at, &a->node->position);
    if (a->unit->target)
        sub_D2C10(a->unit->target, &d);
}

static inline _Bool take_fresh(Phase *p)
{
    _Bool fresh = p->fresh;
    p->fresh = 0;
    return fresh;
}

static inline void play(Unit *u, int clip)
{
    if (clip != -1)
        sub_11230(u->entry, &u->entry->model->clips[clip], 0.0f, 1.0f, 0.1f);
}

void sub_134A40(Action *a)
{
    Phase *p;
    sub_134428(a);
    sub_133FF0(a);
    p = &a->phase;
    switch (p->state) {
    case 0:
        if (take_fresh(p)) {
            int walk = sub_10DC0(a->node);
            if (walk != a->walk)
                play(a->unit, a->walk);
        }
        sub_1347F8(a);
        aim(a);
        break;
    case 1:
        if (take_fresh(p)) {
            play(a->unit, a->attack);
            a->index = 0;
        }
        sub_1347F8(a);
        aim(a);
        break;
    }
}
