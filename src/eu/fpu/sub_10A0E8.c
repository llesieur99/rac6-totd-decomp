/*
 * Target   : EU (BCES00052)
 * Address  : 0x0010A0E8 (disc)
 * Extent   : 0x0010A0E8 .. 0x0010A288 (416 bytes, 104 instructions)
 * Callee   : `sub_CC9E0`, at 0x000CC9E0 (disc)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

#include "FPU.h"

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec;

struct Node {
    char pad_0[0x10];
    Vec turn;
    char pad_20[0x10];
    Vec pos;
};

struct Unit {
    char pad_0[0x258];
    char target[8];
};

struct Action {
    char pad_0[4];
    struct Node *node;
    char pad_8[8];
    struct Unit *unit;
    char pad_14[4];
    char f_18[0x48];
    float dist;
};

extern void sub_CC9E0(void *);
extern unsigned char sub_11190(void *);
extern Vec sub_13310(void *);
extern Vec sub_11AC0(const Vec *, const Vec *);

static inline Vec make_vec(float x, float y, float z, float w)
{
    Vec v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

void sub_10A0E8(struct Action *a)
{
    sub_CC9E0(a->f_18);
    void *ref = a->unit->target;
    if (ref && sub_11190(ref)) {
        Vec turn;
        Vec d;
        Vec target = sub_13310(a->unit->target);
        Vec *pos = &a->node->pos;
        d = make_vec(target.x - pos->x, target.y - pos->y,
                     target.z - pos->z, target.w - pos->w);
        turn = a->node->turn;
        d = sub_11AC0(&d, &turn);
        a->dist = ppu_sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
    }
}
