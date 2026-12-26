/*
 * Target   : EU (BCES00052)
 * Address  : 0x0011F3D8 (disc)
 * Extent   : 0x0011F3D8 .. 0x0011F5E8 (528 bytes, 132 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891A60, 0x00891A64, 0x00891A68, 0x00891A6C (disc)
 * Uses the scalar square root, subtraction and selects in FPU.h.
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

#include "FPU.h"
#include "../text/move.h"

typedef struct { unsigned long long v; } Reference;
typedef struct {
    char pad0[600];
    Reference target;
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
    char gap[76];
    float square, facing;
} Actor;

extern unsigned char sub_11190(unsigned long long);
extern Vec sub_13310(unsigned long long);
extern Vec sub_11AC0(const Vec *, const Vec *);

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

static inline float length2(Vec a)
{
    return a.x * a.x + a.y * a.y + a.z * a.z;
}

static inline float dot(Vec a, Vec b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

void sub_11F3D8(Actor *a)
{
    if (names(&a->unit->target)) {
        Vec at = sub_13310((unsigned)&a->unit->target);
        Vec turn, d = vec_sub(&at, &a->node->position);
        turn = a->node->turn;
        d = sub_11AC0(&d, &turn);
        a->square = length2(d);
        normalize(&d);
        a->facing = dot(d, a->node->forward);
    } else {
        a->square = 9999999.0f;
        a->facing = 0.0f;
    }
}
