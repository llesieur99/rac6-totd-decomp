/*
 * Target   : EU (BCES00052)
 * Address  : 0x00153898 (disc)
 * Extent   : 0x00153898 .. 0x00153AD0 (568 bytes, 142 instructions)
 * Callee   : `sub_153680`, at 0x00153680 (disc)
 * Callee   : `sub_D2C10`, at 0x000D2C10 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008927D0, 0x008927DC, 0x008927E0 (disc)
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
    Vec point;
    int clip;
} Action;

extern void sub_153680(Action *) __attribute__((visibility("hidden")));
extern void sub_D2C10(void *, Vec *);
extern void sub_11230(Entry *, Clip *, float, float, float);

static inline void aim(Action *a)
{
    Vec d = vec_sub(&a->point, &a->node->position);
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
        sub_11230(u->entry, &u->entry->model->clips[clip], 0.0f, 1.0f, 0.25f);
}

void sub_153898(Action *a)
{
    Phase *p;
    sub_153680(a);
    p = &a->phase;
    switch (p->state) {
    case 0:
        aim(a);
        break;
    case 1:
        if (take_fresh(p))
            play(a->unit, a->clip);
        aim(a);
        break;
    }
}
