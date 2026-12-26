/*
 * Target   : EU (BCES00052)
 * Address  : 0x000BE140 (disc)
 * Extent   : 0x000BE140 .. 0x000BE228 (232 bytes, 58 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890144, 0x00890148 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *
 * Not pure C evidence: uses `ppu_fneg` and `ppu_fsel` from `FPU.h`.
 */
#include "FPU.h"

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec;

struct Sub {
    char pad_0[0x10];
    Vec vel;
    char pad_20[0x28];
    float dt;
};

struct Mover {
    char pad_0[0x120];
    struct Sub sub;
};

struct Unit {
    char pad_0[0x550];
    struct Mover *mover;
};

static inline Vec vec_zero(void)
{
    Vec v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 0.0f;
    return v;
}

static inline Vec vec_scale(float s, const Vec *v)
{
    Vec r;
    r.x = s * v->x;
    r.y = s * v->y;
    r.z = s * v->z;
    r.w = s * v->w;
    return r;
}

static inline Vec sub_vel(const struct Sub *s)
{
    float dt = s->dt;
    float inv = ppu_fsel(ppu_fneg(dt), 0.0f, 1.0f / dt);
    return vec_scale(inv, &s->vel);
}

Vec sub_BE140(const struct Unit *u)
{
    struct Mover *m = u->mover;
    if (m)
        return sub_vel(&m->sub);
    return vec_zero();
}
