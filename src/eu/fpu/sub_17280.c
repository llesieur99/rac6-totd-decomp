/*
 * Target   : EU (BCES00052)
 * Address  : 0x00017280 (disc)
 * Extent   : 0x00017280 .. 0x000174A0 (544 bytes, 136 instructions)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00888054, 0x00888058, 0x0088805C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "../text/vec4.h"
#include "FPU.h"
typedef struct { char pad[16]; Vec4 turn, axis, position; } Node;
typedef struct { char pad[4]; Node *node; char pad8[24]; Vec4 point; } Object;
extern Vec4 sub_11AC0(const Vec4 *, const Vec4 *);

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

static inline const Vec4 *turn_of(const Object *o)
{
    return &o->node->turn;
}

static inline Vec4 subtract(const Vec4 *a, const Vec4 *b)
{
    return (Vec4){a->x-b->x, a->y-b->y, a->z-b->z, a->w-b->w};
}

int sub_17280(Object *self, float threshold)
{
    Vec4 turn2, turn, up, d;
    up = self->node->axis;
    turn = *turn_of(self);
    up = sub_11AC0(&up, &turn);
    normalize(&up);
    d = subtract(&self->point, &self->node->position);
    turn2 = *turn_of(self);
    d = sub_11AC0(&d, &turn2);
    normalize(&d);
    return dot(&d, &up) > threshold;
}
