/*
 * Target   : EU (BCES00052)
 * Address  : 0x0012E598 (disc)
 * Extent   : 0x0012E598 .. 0x0012E7B0 (536 bytes, 134 instructions)
 * Callee   : `sub_1A24B8`, at 0x001A24B8 (disc)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_DA988`, at 0x000DA988 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_D2C10`, at 0x000D2C10 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891EE8, 0x00891EEC, 0x00891EF4 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Includes the alignment nop at 0x0012E7AC. Uses FPU.h for scalar operations.
 */
#include "FPU.h"
#include "../text/move.h"

typedef struct { unsigned long long v; } Reference;
typedef struct {
    char pad0[600];
    Reference target;
    char pad260[752];
    void *mover;
} Unit;
typedef struct {
    char pad0[16];
    Vec turn;
    char pad20[16];
    Vec position;
} Node;
typedef struct {
    void *table;
    Node *node;
    char pad8[8];
    Unit *unit;
} Actor;

extern unsigned char sub_11190(unsigned long long);
extern Vec sub_13310(unsigned long long);
extern Vec sub_11AC0(const Vec *, const Vec *);
extern void sub_D2C10(unsigned long long, const Vec *);

static inline _Bool names(const Reference *r)
{
    return r && sub_11190((unsigned)r);
}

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

extern unsigned char sub_1A24B8(Unit *);
extern void sub_DA988(Actor *);
void sub_12E598(Actor *a)
{
    if (sub_1A24B8(a->unit) && names(&a->unit->target)) {
        Vec at = sub_13310((unsigned)&a->unit->target);
        Vec turn, d = vec_sub(&at, &a->node->position);
        turn = a->node->turn;
        d = sub_11AC0(&d, &turn);
        normalize(&d);
        head(a->unit, &d);
    } else {
        sub_DA988(a);
    }
}

