/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_184E80`
 * Address  : 0x00184E80 (disc)
 * Extent   : 0x00184E80 .. 0x00185198 (792 bytes, 198 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_11180`, at 0x00011180 (disc)
 * Callee   : `sub_11430`, at 0x00011430 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089359C, 0x008935AC, 0x008935D0, 0x008935DC, 0x008935E0, 0x00893624, 0x00893628, 0x0089362C, 0x00893630 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -ffunction-sections
 */

#include "FPU.h"

typedef struct __attribute__((aligned(16))) {
    float x, y, z, w;
} Vec;

typedef struct {
    char pad0[0x10];
    Vec up;
    Vec forward;
    Vec position;
} Node;

typedef struct {
    char pad0[0xA4];
    float f_a4;
} Clock;

typedef struct {
    char pad0[0x14];
    Node *node;
    char pad18[0x240];
    char reference[0x368];
    float angle[2];
    char pad5c8[0x38];
    float f_600, f_604, f_608;
    char pad60c[0x25D];
    _Bool f_869;
} Actor;

extern Clock g_10731D00;
extern unsigned char sub_11190(void *);
extern Vec sub_11AC0(const Vec *, const Vec *);
extern Vec sub_13310(void *);
extern float sub_11180(float);
extern void sub_11430(float *, Node *, float, float, float, float);

static inline void normalize(Vec *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale = 1.0f / ppu_sqrt(square);
    float valid = ppu_fsub(square, 1.0e-30f);
    float x = v->x, y = v->y, z = v->z;
    v->x = ppu_fsel(valid, x * scale, 1.0f);
    v->y = ppu_fsel(valid, y * scale, 0.0f);
    v->z = ppu_fsel(valid, z * scale, 0.0f);
}

static inline float dot(const Vec *a, const Vec *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline Vec subtract(const Vec *a, const Vec *b)
{
    Vec r;
    r.x = a->x - b->x;
    r.y = a->y - b->y;
    r.z = a->z - b->z;
    r.w = a->w - b->w;
    return r;
}

static inline Vec cross(const Vec *a, const Vec *b)
{
    Vec r;
    r.x = a->y * b->z - a->z * b->y;
    r.y = a->z * b->x - a->x * b->z;
    r.z = a->x * b->y - a->y * b->x;
    return r;
}

static inline float signed_angle(Vec e, Vec d, const Vec *up)
{
    float angle = sub_11180(dot(&e, &d));
    Vec c = cross(&d, &e);
    return angle * ppu_fsel(ppu_fneg(dot(&c, up)), -1.0f, 1.0f);
}

static inline void turn(Actor *a)
{
    Vec up;
    Vec d;
    Vec to;
    Vec e;
    up = a->node->up;
    d = a->node->forward;
    d = sub_11AC0(&d, &up);
    normalize(&d);
    to = sub_13310(a->reference);
    e = subtract(&to, &a->node->position);
    e = sub_11AC0(&e, &up);
    normalize(&e);
    float result = signed_angle(e, d, &up);
    result = ppu_fsel(ppu_fsub(result, -0.87266463f), result, -0.87266463f);
    result = ppu_fsel(ppu_fsub(result, 0.87266463f), 0.87266463f, result);
    a->angle[1] = result;
}

void sub_184E80(Actor *a)
{
    void *reference = a->reference;
    if (reference && sub_11190(reference))
        turn(a);
    sub_11430(a->angle, a->node, 18.849556f, 18.849556f, 6.2831855f, g_10731D00.f_a4);
}
