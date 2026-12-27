/*
 * Target   : EU (BCES00052)
 * Address  : 0x0017FE80 (disc)
 * Extent   : 0x0017FE80 .. 0x0017FFB0 (304 bytes, 76 instructions)
 * Callee   : `sub_13100`, at 0x00013100 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089337C, 0x00893380 (disc)
 * Uses the scalar square root in FPU.h.
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "FPU.h"
#include "../text/move.h"
typedef struct { __attribute__((altivec(vector__))) float r[3]; } Basis;
typedef struct { float a, b, c; } Limits;

typedef struct {
    union {
        Basis basis;
        struct { Vec right, up, forward; } axes;
    } m;
    char pad_30[0xb0];
    Vec angles;
} Unit;

typedef struct {
    char pad_0[0x14];
    Unit *unit;
    char pad_18[0x5b8];
    Basis basis;
    float yaw;
    float pitch;
    char pad_608[8];
    Vec forward;
    Limits low;
    char pad_62c[4];
    Limits high;
} Camera;

extern float sub_13100(float, float);

static inline Vec zero_vec(void)
{
    Vec v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 0.0f;
    return v;
}

static inline void set_limits(Limits *l, float a, float b, float c)
{
    l->a = a;
    l->b = b;
    l->c = c;
}

static inline float yaw_of(Vec d)
{
    return sub_13100(d.x, d.z);
}

static inline float pitch_of(Vec d)
{
    return sub_13100(d.y, ppu_sqrt(d.x * d.x + d.z * d.z));
}

void sub_17FE80(Camera *c)
{
    Unit *u = c->unit;
    c->basis = u->m.basis;
    c->forward = u->m.axes.forward;
    u->angles = zero_vec();
    c->yaw = yaw_of(c->unit->m.axes.forward);
    c->pitch = pitch_of(c->unit->m.axes.forward);
    set_limits(&c->low, 1.57079637f, 1.57079637f, 0.785398185f);
    set_limits(&c->high, 1.57079637f, 1.57079637f, 0.785398185f);
}
