/*
 * Target   : EU (BCES00052)
 * Address  : 0x0011EC38 (disc)
 * Extent   : 0x0011EC38 .. 0x0011EDFC (452 bytes, 113 instructions)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_D2C10`, at 0x000D2C10 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891A18, 0x00891A20, 0x00891A34, 0x00891A38 (disc)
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
    char pad14[0x1F];
    unsigned char ready;
} Actor;

extern Vec sub_13310(unsigned long long);
extern void sub_D2C10(unsigned long long, const Vec *);

static inline void normalize(Vec *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale = 1.0f / ppu_sqrt(square);
    float valid = ppu_fsub(square, 1.0e-30f);
    float nx = ppu_fsel(valid, v->x * scale, 1.0f);
    float ny = ppu_fsel(valid, v->y * scale, 0.0f);
    float nz = ppu_fsel(valid, v->z * scale, 0.0f);
    v->x = nx;
    v->y = ny;
    v->z = nz;
}

static inline void head(Unit *u, const Vec *v)
{
    if (u->mover)
        sub_D2C10((unsigned)u->mover, v);
}

void sub_11EC38(Actor *a)
{
    Vec at = sub_13310((unsigned)&a->unit->target);
    Vec d = vec_sub(&at, &a->node->position);
    Vec f;
    normalize(&d);
    head(a->unit, &d);
    f = a->node->forward;
    a->ready = (d.x * f.x + d.y * f.y + d.z * f.z > 0.7f);
}
