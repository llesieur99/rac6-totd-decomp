/*
 * Target   : EU (BCES00052)
 * Address  : 0x00159900 (disc)
 * Extent   : 0x00159900 .. 0x00159CA0 (928 bytes, 232 instructions)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_159630`, at 0x00159630 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892938, 0x0089293C, 0x00892940, 0x00892944, 0x00892948, 0x0089294C, 0x00892950, 0x00892954, 0x00892958, 0x0089295C, 0x00892960 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "FPU.h"
#include "../text/move.h"

typedef struct { unsigned state; float start; unsigned char fresh; } Phase;
typedef struct { char gap[16]; Vec turn, forward, position; } Node;
typedef struct {
    char pad_0[4];
    Node *node;
    char pad_8[40];
    char ref[16];
    Phase phase;
    char gap[104];
    float base;
    unsigned short count;
    char gap2[10];
    float timer;
    int unused, flag;
} Owner;

extern struct { char pad[180]; float time; } g_10731D00;
extern char g_10731DA0[];
extern unsigned g_106755B0;
extern Vec sub_13310(void *);
extern Vec sub_11AC0(const Vec *, const Vec *);
extern unsigned char sub_14000(void *, float *, float);
extern float sub_12B60(Node *);
extern void sub_159630(Owner *) LOCAL;

static inline void change(Phase *p, unsigned state)
{
    p->state = state;
    p->fresh = 1;
    p->start = g_10731D00.time;
}

static inline Vec make_vec(float x, float y, float z, float w)
{
    Vec v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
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

static inline float rand_unit(void)
{
    unsigned int r = g_106755B0 * 214013u + 2531011u;
    g_106755B0 = r >> 1;
    return (float)(r >> 8) * 5.9604645e-08f;
}

static inline float jitter(float base)
{
    return base * (rand_unit() * 0.4f - 0.2f) + base;
}

static inline Vec rotate(Vec v, Vec axis)
{
    return sub_11AC0(&v, &axis);
}

void sub_159900(Owner *a)
{
    Phase *p = &a->phase;
    switch (p->state) {
    case 0: {
        Vec at = sub_13310(a->ref);
        Vec axis, d = vec_sub(&at, &a->node->position);
        axis = make_vec(0.0f, 1.0f, 0.0f, 0.0f);
        d = sub_11AC0(&d, &axis);
        normalize(&d);
        Vec f = a->node->forward;
        _Bool ready = d.x*f.x + d.y*f.y + d.z*f.z > 0.95f
            && sub_14000(g_10731DA0, &a->timer, 1.0f);
        if (ready)
            change(p, 1);
        break;
    }
    case 1:
        if (sub_12B60(a->node) > 29.0f)
            change(p, 2);
        break;
    case 2:
        if (sub_14000(g_10731DA0, &a->timer, 1.0f) || a->flag) {
            sub_159630(a);
            if (--a->count != 0) {
                a->timer = jitter(a->base);
                change(p, 0);
            } else
                change(p, 3);
        }
        break;
    }
}
