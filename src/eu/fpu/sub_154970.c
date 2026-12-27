/*
 * Target   : EU (BCES00052)
 * Address  : 0x00154970 (disc)
 * Extent   : 0x00154970 .. 0x00154B30 (448 bytes, 112 instructions)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008927F4, 0x00892820, 0x00892824 (disc)
 * Uses the scalar square root in FPU.h.
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

#include "FPU.h"
#include "../text/move.h"

typedef struct { unsigned long long v; } Reference;
typedef struct {
    char head[600];
    Reference target;
} Unit;
typedef struct {
    char pad0[16];
    Vec turn;
    Vec forward;
    Vec position;
} Node;
typedef struct { unsigned state; float start; unsigned char fresh; } Phase;
typedef struct {
    void *table;
    Node *node;
    char pad8[8];
    Unit *unit;
    Phase phase;
} Actor;

extern struct { char pad[180]; float time; } g_10731D00;
extern Vec sub_13310(unsigned long long);
extern Vec sub_11AC0(const Vec *, const Vec *);

static inline void change(Phase *p, unsigned state)
{
    p->state = state;
    p->fresh = 1;
    p->start = g_10731D00.time;
}

void sub_154970(Actor *a)
{
    Vec at = sub_13310((unsigned)&a->unit->target);
    Vec turn, d = vec_sub(&at, &a->node->position);
    turn = a->node->turn;
    d = sub_11AC0(&d, &turn);
    float distance = ppu_sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
    Phase *p = &a->phase;
    switch (p->state) {
    case 0:
    case 1:
    case 2:
    case 3:
        if (distance < 6.0f)
            change(p, 4);
        break;
    case 4:
        if (distance > 8.0f)
            change(p, 0);
        break;
    }
}
