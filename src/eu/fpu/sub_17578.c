/*
 * Target   : EU (BCES00052)
 * Address  : 0x00017578 (disc)
 * Extent   : 0x00017578 .. 0x000176D4 (348 bytes, 87 instructions)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_D2C10`, at 0x000D2C10 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00888054, 0x00888058, 0x0088805C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "../text/vec4.h"
#include "FPU.h"
typedef struct { char pad[16]; Vec4 turn; char pad20[16]; Vec4 position; } Node;
typedef struct { char pad[0x388]; void *target; } Owner;
typedef struct { void *owner; Node *node; char pad8[8]; Owner *f_10; char pad14[12]; Vec4 field20, position; } Object;
extern Vec4 sub_11AC0(const Vec4 *, const Vec4 *);
extern void sub_D2C10(void *, Vec4 *);

static inline Vec4 subtract(const Vec4 *a, const Vec4 *b)
{
    return (Vec4){a->x-b->x, a->y-b->y, a->z-b->z, a->w-b->w};
}

void sub_17578(Object *self)
{
    Vec4 turn, d;
    d = subtract(&self->field20, &self->node->position);
    turn = self->node->turn;
    d = sub_11AC0(&d, &turn);
    float square = d.x*d.x + d.y*d.y + d.z*d.z;
    float inverse = 1.0f / ppu_sqrt(square);
    float keep = ppu_fsub(square, 1e-30f);
    d.x = ppu_fsel(keep, d.x * inverse, 1.0f);
    d.y = ppu_fsel(keep, d.y * inverse, 0.0f);
    d.z = ppu_fsel(keep, d.z * inverse, 0.0f);
    sub_D2C10(self->f_10->target, &d);
}
