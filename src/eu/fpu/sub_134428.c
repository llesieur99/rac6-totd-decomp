/*
 * Target   : EU (BCES00052)
 * Address  : 0x00134428 (disc)
 * Extent   : 0x00134428 .. 0x00134738 (784 bytes, 196 instructions)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892040, 0x00892048, 0x00892050, 0x00892054, 0x00892058,
 *            0x0089205C, 0x00892060, 0x00892064, 0x00892068, 0x0089206C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "FPU.h"
#include "../text/move.h"

typedef struct { unsigned state; float start; unsigned char fresh; } Phase;
typedef struct { char gap[16]; Vec turn, forward, position; } Node;
typedef struct {
    char pad_0[4];
    Node *node;
    char pad_8[12];
    Phase phase;
    char ref[8];
    char pad_28[0x24];
    float base;
    unsigned short count;
    char pad_52[6];
    float timer;
} Owner;

extern struct { char pad[180]; float time; } g_10731D00;
extern char g_10731DA0[];
extern unsigned g_106755B0;
extern Vec sub_13310(void *);
extern Vec sub_11AC0(const Vec *, const Vec *);
extern unsigned char sub_14000(void *, float *, float);
extern unsigned char sub_11330(Node *);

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

void sub_134428(Owner *a)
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
        if (sub_11330(a->node)) {
            if (--a->count != 0) {
                a->timer = jitter(a->base);
                change(p, 0);
            } else
                change(p, 2);
        }
        break;
    }
}
