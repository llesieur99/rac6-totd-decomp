/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_176F38`
 * Address  : 0x00176F38 (disc)
 * Extent   : 0x00176F38 .. 0x0017713C (516 bytes, 129 instructions)
 * Callee   : `sub_176910`, at 0x00176910 (disc)
 * Callee   : `sub_176908`, at 0x00176908 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Global   : `g_847710`, at 0x00847710 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892FCC, 0x00892FD0, 0x00892FD8, 0x00892FDC (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */
#include "../text/shot.h"
#include "FPU.h"

typedef void (Shot::*Step)(int);

extern "C" {
void sub_176910(Shot *) LOCAL;
/* A getter of the same file, `return s->owner;`, which the compiler sees is pure. */
Owner *sub_176908(Shot *) __attribute__((visibility("hidden"), pure));
Vec sub_11AC0(const Vec *, const Vec *);
/* The step of each phase. */
extern const Step g_847710[];
void sub_176F38(Shot *);
}

static inline void normalize(Vec *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale = 1.0f / ppu_sqrt(square);
    float valid = ppu_fsub(square, 1.0e-30f);
    float x = v->x, y = v->y, z = v->z;
    v->x = ppu_fsel(valid, x * scale, 1.0f);
    v->y = ppu_fsel(valid, y * scale, 0.0f);
    v->z = ppu_fsel(valid, z * scale, 0.0f);
}

void sub_176F38(Shot *s)
{
    sub_176910(s);
    Vec up2;
    Vec up;
    Vec d;
    d = s->node->forward;
    up = s->node->up;
    d = sub_11AC0(&d, &up);
    normalize(&d);
    Owner *o = sub_176908(s);
    o->look = d;
    up2 = o->node->up;
    o->look = sub_11AC0(&o->look, &up2);
    normalize(&o->look);
    Step step = g_847710[s->phase.state];
    (s->*step)(0);
}
