/*
 * Target   : EU (BCES00052)
 * Address  : 0x00108C18 (disc)
 * Extent   : 0x00108C18 .. 0x00108EE8 (720 bytes, 180 instructions)
 * Callee   : `sub_133A0`, at 0x000133A0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089131C, 0x00891324, 0x00891328, 0x0089132C, 0x00891330 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

#include "FPU.h"

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec;

typedef struct {
    unsigned int index;
    float start;
    unsigned char fresh;
} Phase;

struct Node {
    char pad_0[0x20];
    Vec forward;
    Vec pos;
};

struct Clock {
    char pad_0[0xb4];
    float now;
};

struct Action {
    char pad_0[4];
    struct Node *node;
    char pad_8[12];
    Phase phase;
    Vec target;
};

extern struct Clock g_10731D00[];
extern void sub_133A0(Vec *, Vec *, Vec *);

static inline Vec vec_sub(const Vec *a, const Vec *b)
{
    Vec r = { a->x - b->x, a->y - b->y, a->z - b->z, a->w - b->w };
    return r;
}

static inline Vec make_vec(float x, float y, float z, float w)
{
    Vec v = { x, y, z, w };
    return v;
}

static inline void normalize(Vec *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale = 1.0f / ppu_sqrt(square);
    float valid = ppu_fsub(square, 1.0e-30f);
    v->x = ppu_fsel(valid, v->x * scale, 1.0f);
    v->y = ppu_fsel(valid, v->y * scale, 0.0f);
    v->z = ppu_fsel(valid, v->z * scale, 0.0f);
}

static inline float dot(const Vec *a, const Vec *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void sub_108C18(struct Action *a)
{
    Phase *p = &a->phase;
    if (p->index == 0) {
        Vec axis2;
        Vec axis1;
        Vec d;
        Vec fwd;
        d = vec_sub(&a->target, &a->node->pos);
        axis1 = make_vec(0.0f, 1.0f, 0.0f, 0.0f);
        sub_133A0(&d, &d, &axis1);
        normalize(&d);
        fwd = a->node->forward;
        axis2 = make_vec(0.0f, 1.0f, 0.0f, 0.0f);
        sub_133A0(&fwd, &fwd, &axis2);
        normalize(&fwd);
        if (dot(&fwd, &d) > 0.8f) {
            p->index = 1;
            p->fresh = 1;
            p->start = g_10731D00->now;
        }
    }
}
