/*
 * Target   : EU (BCES00052)
 * Address  : 0x0015CEE0 (disc)
 * Extent   : 0x0015CEE0 .. 0x0015D030 (336 bytes, 84 instructions)
 * Callee   : `sub_15CD10`, at 0x0015CD10 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_15BE50`, at 0x0015BE50 (disc)
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008929C8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor_bounds.h"

typedef unsigned int Word;
typedef struct {
    unsigned int step;
    float time;
    _Bool first;
} State;

typedef struct {
    char pad0[0xB4];
    float f_b4;
} Tuning;

typedef struct {
    char pad_0[4];
    void *node;
    char pad_8[8];
    Body *body;
    char pad_14[4];
    Word f_18[3];
    char pad_24[4];
    State state;
    char pad_34[0x40 - 0x34];
    BodyPosition f_40;
    int f_50;
    char pad_54[2];
    short f_56;
} Owner;

extern Tuning g_10731D00[];
extern void sub_15CD10(unsigned long long) __attribute__((visibility("hidden")));
extern BodyPosition sub_13310(Word *);
extern BodyPosition sub_15BE50(unsigned long long, const BodyPosition *) __attribute__((visibility("hidden")));
extern int sub_10DC0(void *);

static inline void start(State *s, int step)
{
    s->step = step;
    s->first = 1;
    s->time = g_10731D00->f_b4;
}

void sub_15CEE0(Owner *o)
{
    Body *body = o->body;
    aim(body, &body->f_598, 1);
    o->f_56 = 0;
    sub_15CD10((Word)o);
    BodyPosition at = sub_13310(o->f_18);
    o->f_40 = sub_15BE50((Word)o, &at);
    o->f_50 = sub_10DC0(o->node);
    start(&o->state, 0);
}
