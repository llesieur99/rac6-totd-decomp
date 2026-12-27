/*
 * Target   : EU (BCES00052)
 * Address  : 0x0013E858 (disc)
 * Extent   : 0x0013E858 .. 0x0013E9A4 (332 bytes, 83 instructions)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892368, 0x0089236C, 0x00892370, 0x00892374, 0x00892378, 0x0089237C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "FPU.h"
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { char pad[0x570]; Vec position; } Unit;
typedef struct { char pad[16]; Unit *unit; char pad14[12]; Vec point; } Self;
extern unsigned g_106755B0;

static inline float random01(void)
{
    unsigned n = g_106755B0 * 214013u + 2531011u;
    g_106755B0 = n >> 1;
    return (n >> 8) * 0x1p-24f;
}

typedef struct { float x, y, z; } Vec3;

static inline Vec3 normalized(float x, float y, float z)
{
    float square = x * x + y * y + z * z;
    float inverse = 1.0f / ppu_sqrt(square);
    float c = ppu_fsub(square, 1.0e-30f);
    Vec3 r;
    r.x = ppu_fsel(c, x * inverse, 1.0f);
    r.y = ppu_fsel(c, y * inverse, 0.0f);
    r.z = ppu_fsel(c, z * inverse, 0.0f);
    return r;
}

static inline Vec3 twice(Vec3 v)
{
    Vec3 r;
    r.x = v.x + v.x;
    r.y = v.y + v.y;
    r.z = v.z + v.z;
    return r;
}

static inline Vec madd(Vec3 v, float s, Vec b)
{
    Vec r;
    r.x = v.x * s + b.x;
    r.y = v.y * s + b.y;
    r.z = v.z * s + b.z;
    r.w = 0.0f + b.w;
    return r;
}

void sub_13E858(Self *self)
{
    float u = random01();
    float v = random01();
    Vec3 direction = normalized(u + u - 1.0f, 0.0f, v + v - 1.0f);
    self->point = madd(twice(direction), 1.1f, self->unit->position);
}
