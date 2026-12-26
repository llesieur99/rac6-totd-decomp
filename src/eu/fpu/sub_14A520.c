/*
 * Target   : EU (BCES00052)
 * Address  : 0x0014A520 (disc)
 * Extent   : 0x0014A520 .. 0x0014A6CC (428 bytes, 107 instructions)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_149B98`, at 0x00149B98 (disc)
 * Callee   : `sub_D2818`, at 0x000D2818 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008925A0, 0x008925AC, 0x008925C0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "FPU.h"
#include "../text/move.h"
extern Vec sub_13310(unsigned long long);
extern Vec sub_11AC0(const Vec *, const Vec *);

typedef struct { char gap[16]; Vec turn, forward, position; } Node;
typedef struct { char pad[1360]; void *mover; } Unit;
typedef struct {
    char pad[4]; Node *node; char gap[8]; Unit *unit;
    char pad14[4]; unsigned long long target; char pad20[16]; Vec position;
} Actor;
extern void sub_149B98(Actor *) LOCAL;
extern void sub_D2818(void *, Vec *, Vec *, int);
/* Normalize xyz only. */
static inline void normalize(Vec *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale = 1.0f / ppu_sqrt(square);
    float valid = ppu_fsub(square, 1.0e-30f);
    v->x = ppu_fsel(valid, v->x * scale, 1.0f);
    v->y = ppu_fsel(valid, v->y * scale, 0.0f);
    v->z = ppu_fsel(valid, v->z * scale, 0.0f);
}


void sub_14A520(Actor *a)
{
    sub_149B98(a);
    Vec at = sub_13310((unsigned)&a->target);
    Vec turn, d = vec_sub(&at, &a->node->position);
    turn = a->node->turn;
    d = sub_11AC0(&d, &turn);
    normalize(&d);
    sub_D2818(a->unit->mover, &a->position, &d, 1);
}
