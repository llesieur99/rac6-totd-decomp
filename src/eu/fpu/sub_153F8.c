/*
 * Target   : EU (BCES00052)
 * Address  : 0x000153F8 (disc)
 * Extent   : 0x000153F8 .. 0x00015610 (536 bytes, 134 instructions)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_11180`, at 0x00011180 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00887F8C, 0x00887FA0, 0x00887FB0, 0x00887FB4 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "../text/vec4.h"
#include "FPU.h"
typedef struct { char pad[16]; Vec4 turn, axis; } Node;
typedef struct { char pad[0x14]; Node *node; char pad18[12]; float angle; } Object;
extern Vec4 sub_11AC0(const Vec4 *, const Vec4 *);
extern float sub_11180(float);

static inline float pick(float keep, float v, float s, float other)
{
    return ppu_fsel(keep, v * s, other);
}

static inline void normalize(Vec4 *d)
{
    float square = d->x*d->x + d->y*d->y + d->z*d->z;
    float inverse = 1.0f / ppu_sqrt(square);
    float keep = ppu_fsub(square, 1e-30f);
    d->x = pick(keep, d->x, inverse, 1.0f);
    d->y = pick(keep, d->y, inverse, 0.0f);
    d->z = pick(keep, d->z, inverse, 0.0f);
}

static inline float dot(const Vec4 *a, const Vec4 *b)
{
    return a->x*b->x + a->y*b->y + a->z*b->z;
}

static inline float sign(float x)
{
    return ppu_fsel(ppu_fneg(x), -1.0f, 1.0f);
}

static inline const Vec4 *turn_of(const Object *o)
{
    return &o->node->turn;
}

void sub_153F8(Object *self, const Vec4 *direction)
{
    Vec4 turn2, turn, up, forward, c;
    up = self->node->axis;
    turn = *turn_of(self);
    up = sub_11AC0(&up, &turn);
    normalize(&up);
    turn2 = *turn_of(self);
    forward = sub_11AC0(direction, &turn2);
    normalize(&forward);
    float x = up.x, y = up.y, z = up.z;
    float angle = sub_11180(forward.x*x + forward.y*y + forward.z*z);
    c = (Vec4){y*forward.z - z*forward.y, z*forward.x - x*forward.z, x*forward.y - y*forward.x, up.w};
    Vec4 side = *turn_of(self);
    self->angle = angle * sign(dot(&c, &side));
}
