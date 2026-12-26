/*
 * Target   : EU (BCES00052)
 * Address  : 0x00011E6B8 (disc)
 * Extent   : 0x0011E6B8 .. 0x0011E860 (424 bytes, 106 instructions)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_D2C10`, at 0x000D2C10 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891A08, 0x00891A0C, 0x00891A10 (disc)
 * Uses the scalar square root, subtraction and selects in FPU.h.
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

#include "FPU.h"
#include "../text/move.h"

typedef struct { unsigned long long v; } Reference;
typedef struct {
    char head[20];
    void *node;
    char pad0[576];
    Reference target;
    char pad260[752];
    void *mover;
} Unit;
typedef struct {
    char pad0[16];
    Vec turn;
    Vec forward;
    Vec position;
} Node;
typedef struct {
    void *table;
    Node *node;
    char pad8[8];
    Unit *unit;
    int state, id;
    char gap[120];
    unsigned char enabled;
} Actor;


extern Vec sub_13310(unsigned long long);

extern Vec sub_11AC0(const Vec *, const Vec *);
extern void sub_D2C10(unsigned long long, const Vec *);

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

static inline void head(Unit *u, const Vec *v)
{
    if (u->mover)
        sub_D2C10((unsigned)u->mover, v);
}

void sub_11E6B8(Actor *a)
{
    Vec at = sub_13310((unsigned)&a->unit->target);
    Vec turn, d = vec_sub(&at, &a->node->position);
    turn = a->node->turn;
    d = sub_11AC0(&d, &turn);
    normalize(&d);
    head(a->unit, &d);
}
