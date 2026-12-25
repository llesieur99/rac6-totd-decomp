/*
 * Target   : EU (BCES00052)
 * Address  : 0x0001CBB8 (disc)
 * Extent   : 0x0001CBB8 .. 0x0001CD18 (352 bytes, 88 instructions)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_11180`, at 0x00011180 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088827C, 0x00888288, 0x0088828C, 0x00888290, 0x00888294 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "../text/vec4.h"
#include "FPU.h"
typedef struct { char pad[32]; Vec4 axis, position; } Node;
typedef struct { char pad[0x14]; Node *node; char pad18[576]; unsigned long long target; } Owner;
typedef struct { int state; float since; _Bool entered; } Phase;
typedef struct { char pad[0xb4]; float now; } Clock;
typedef struct { char pad[16]; Owner *owner; char pad14[16]; float angle; char pad28[4]; Phase phase; } Object;

extern Vec4 sub_13310(unsigned long long);
extern float sub_11180(float);
extern Clock g_10731D00;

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

static inline void set_phase(Phase *p, int state)
{
    p->state = state;
    p->entered = 1;
    p->since = g_10731D00.now;
}

static inline Vec4 subtract(const Vec4 *a, const Vec4 *b)
{
    return (Vec4){a->x-b->x, a->y-b->y, a->z-b->z, a->w-b->w};
}

void sub_1CBB8(Object *self)
{
    Owner *owner = self->owner;
    Vec4 forward = owner->node->axis;
    Vec4 target = sub_13310((unsigned int)&owner->target);
    Vec4 d;
    d = subtract(&target, &self->owner->node->position);
    d.y = forward.y;
    normalize(&forward);
    normalize(&d);
    float angle = sub_11180(forward.x*d.x + forward.z*d.z);
    self->angle = angle;
    if (angle < 0.0174532925f)
        set_phase(&self->phase, 1);
}
