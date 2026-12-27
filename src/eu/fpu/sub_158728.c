/*
 * Target   : EU (BCES00052)
 * Address  : 0x00158728 (disc)
 * Extent   : 0x00158728 .. 0x001589DC (692 bytes, 173 instructions)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Callee   : `sub_1581B8`, at 0x001581B8 (disc)
 * Callee   : `sub_1C04E8`, at 0x001C04E8 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008928E0, 0x008928E4, 0x008928F0, 0x008928F4, 0x008928F8,
 *            0x008928FC, 0x00892900, 0x00892904, 0x00892908 (disc)
 * Uses the scalar square root, subtraction and selects in FPU.h.
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

#include "FPU.h"
#include "../text/move.h"

typedef struct { char gap[4]; void *node; } Owner;

extern unsigned int g_106755B0;
extern Vec sub_11AC0(const Vec *, const Vec *);
extern int sub_10DC0(void *);
extern LOCAL unsigned long long sub_1581B8(unsigned long long);
extern void sub_1C04E8(unsigned long long, const Vec *, unsigned long long, float, float);

static inline float rand_unit(void)
{
    unsigned int r = g_106755B0 * 214013u + 2531011u;
    g_106755B0 = r >> 1;
    return (float)(r >> 8) * 5.9604645e-08f;
}

/* Normalize xyz only. */
static inline void normalize(Vec *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale = 1.0f / ppu_sqrt(square);
    float valid = ppu_fsub(square, 1.0e-30f);
    v->x = ppu_fsel(valid, v->x * scale, 1.0f);
    v->y = ppu_fsel(valid, v->y * scale, 0.0f);
    v->z = ppu_fsel(valid, v->z * scale, 0.0f);
}

static inline Vec vec_make(float x, float y, float z, float w)
{
    Vec r;
    r.x = x;
    r.y = y;
    r.z = z;
    r.w = w;
    return r;
}

static inline Vec along(const Vec *from, const Vec *d, float t)
{
    Vec r;
    r.x = d->x * t + from->x;
    r.y = d->y * t + from->y;
    r.z = d->z * t + from->z;
    r.w = d->w * t + from->w;
    return r;
}

void sub_158728(Owner *a, unsigned int n, const Vec *from)
{
    Vec up, r, point;
    r.x = 2.0f * rand_unit() - 1.0f;
    r.y = 2.0f * rand_unit() - 1.0f;
    r.z = 2.0f * rand_unit() - 1.0f;
    up = vec_make(0.0f, 1.0f, 0.0f, 0.0f);
    r = sub_11AC0(&r, &up);
    normalize(&r);
    point = along(from, &r, rand_unit() * 1.3f + 0.2f);
    if (sub_10DC0(a->node) == 10)
        n++;
    sub_1C04E8(sub_1581B8((unsigned)a), &point, n, 1.5f, 10.0f);
}
