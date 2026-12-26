/*
 * Target   : EU (BCES00052)
 * Address  : 0x001367F8 (disc)
 * Extent   : 0x001367F8 .. 0x0013699C (420 bytes, 105 instructions)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_D2818`, at 0x000D2818 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008920FC, 0x00892100, 0x00892104 (disc)
 * Uses the scalar square root, subtraction and selects in FPU.h.
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "FPU.h"
#include "../text/move.h"

typedef struct { unsigned int words[3]; } Info12 __attribute__((aligned(8)));
typedef struct {
    char pad0[0x550];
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
    char pad14[4];
    Info12 f_18;
    char pad24[0x50 - 0x24];
    Vec f_50;
} Actor;

extern Vec sub_13310(unsigned long long);
extern Vec sub_11AC0(const Vec *, const Vec *);
extern void sub_D2818(void *, const Vec *, const Vec *, int);

static inline void normalize(Vec *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale = 1.0f / ppu_sqrt(square);
    float valid = ppu_fsub(square, 1.0e-30f);
    v->x = ppu_fsel(valid, v->x * scale, 1.0f);
    v->y = ppu_fsel(valid, v->y * scale, 0.0f);
    v->z = ppu_fsel(valid, v->z * scale, 0.0f);
}

void sub_1367F8(Actor *a)
{
    Vec at = sub_13310((unsigned)&a->f_18);
    Vec turn, d = vec_sub(&at, &a->node->position);
    turn = a->node->turn;
    d = sub_11AC0(&d, &turn);
    normalize(&d);
    sub_D2818(a->unit->mover, &a->f_50, &d, 0);
}
