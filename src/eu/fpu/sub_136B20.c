/*
 * Target   : EU (BCES00052)
 * Address  : 0x00136B20 (disc)
 * Extent   : 0x00136B20 .. 0x00136C60 (320 bytes, 80 instructions)
 * Callee   : `sub_119A0`, at 0x000119A0 (disc)
 * Callee   : `sub_123A0`, at 0x000123A0 (disc)
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Callee   : `sub_12C40`, at 0x00012C40 (disc)
 * Callee   : `sub_117C0`, at 0x000117C0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008920FC (disc)
 * Uses the scalar square root in FPU.h.
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "FPU.h"

typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { char pad_0[0x30]; Vec pos; } Node;
typedef struct {
    char pad_0[4];
    Node *node;
    char pad_8[0x40 - 8];
    Vec f_40;
    Vec f_50;
} Owner;

extern int sub_119A0(Node *);
extern void *sub_123A0(Node *);
extern unsigned int sub_10DC0(Node *);
extern float sub_12C40(Node *, unsigned int);
extern void sub_117C0(void *, float);

static inline float dist(const Vec *from, const Vec *to)
{
    float dx = to->x - from->x;
    float dy = to->y - from->y;
    float dz = to->z - from->z;
    return ppu_sqrt(dx * dx + dy * dy + dz * dz);
}

void sub_136B20(Owner *o)
{
    if (sub_119A0(o->node) == 28) {
        Node *n = o->node;
        float d1 = dist(&o->f_50, &o->f_40);
        float d2 = dist(&o->f_50, &n->pos);
        void *obj = sub_123A0(n);
        float t = 1.0f - d2 / d1;
        n = o->node;
        sub_117C0(obj, t * sub_12C40(n, sub_10DC0(n)));
    }
}
