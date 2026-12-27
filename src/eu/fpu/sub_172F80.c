/*
 * Target   : EU (BCES00052)
 * Address  : 0x00172F80 (disc)
 * Extent   : 0x00172F80 .. 0x00173068 (232 bytes, 58 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892E90, 0x00892E98, 0x00892EAC (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_172470`, at 0x00172470 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "FPU.h"
#include "../text/shot.h"
static inline void normalize(Vec *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale = 1.0f / ppu_sqrt(square);
    float x = v->x * scale, y = v->y * scale, z = v->z * scale;
    float valid = ppu_fsub(square, 1.0e-30f);
    v->x = ppu_fsel(valid, x, 1.0f);
    v->y = ppu_fsel(valid, y, 0.0f);
    v->z = ppu_fsel(valid, z, 0.0f);
}

extern Owner *sub_172470(Shot *) __attribute__((visibility("hidden"),pure));
extern Vec sub_11AC0(const Vec *, const Vec *);
void sub_172F80(Shot *s)
{
    Owner *o = sub_172470(s);
    Vec axis;
    o->look = s->node->forward;
    axis = o->node->up;
    o->look = sub_11AC0(&o->look,&axis);
    normalize(&o->look);
}
