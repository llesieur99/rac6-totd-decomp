/*
 * Target   : EU (BCES00052)
 * Address  : 0x00074128
 * Extent   : 0x00074128 .. 0x00074170 (72 bytes, 18 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088AD90 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

#include "layout_0029.h"

static inline void scale_add(Triple *out, const Vec *base, const Vec *dir, float k)
{
    float x = dir->x * k + base->x;
    float y = dir->y * k + base->y;
    float z = dir->z * k + base->z;
    out->x = x;
    out->y = y;
    out->z = z;
}

void sub_74128(Target *self, Triple *out, Source *p)
{
    scale_add(out, &p->f_30, &p->f_a0, 0.4f);
}
