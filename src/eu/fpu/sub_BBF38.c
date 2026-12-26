/*
 * Target   : EU (BCES00052)
 * Address  : 0x000BBF38 (disc)
 * Extent   : 0x000BBF38 .. 0x000BC170 (568 bytes, 142 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008900F0, 0x008900F8, 0x00890100, 0x00890104 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *
 * Not pure C evidence: uses `ppu_sqrt`, `ppu_fsub`, `ppu_fsel`, `ppu_fabs`
 * from `FPU.h`.
 */
#include "FPU.h"

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec;

struct Request {
    char pad_0[0x60];
    Vec f_60;
    Vec f_70;
};

static inline float fmax_sel(float a, float b)
{
    return ppu_fsel(ppu_fsub(a, b), a, b);
}

static inline Vec vec_sub(const Vec *a, const Vec *b)
{
    Vec r;
    r.x = a->x - b->x;
    r.y = a->y - b->y;
    r.z = a->z - b->z;
    r.w = a->w - b->w;
    return r;
}

static inline Vec normalize_xyz(Vec v)
{
    float square = v.x * v.x + v.y * v.y + v.z * v.z;
    float scale = 1.0f / ppu_sqrt(square);
    float valid = ppu_fsub(square, 1.0e-30f);
    Vec r;
    r.x = ppu_fsel(valid, v.x * scale, 1.0f);
    r.y = ppu_fsel(valid, v.y * scale, 0.0f);
    r.z = ppu_fsel(valid, v.z * scale, 0.0f);
    r.w = v.w;
    return r;
}

void sub_BBF38(struct Request *p, Vec *out, const Vec *pos)
{
    Vec *imp = &p->f_70;
    float dx = ppu_fabs(0.0f - imp->x);
    float dy = ppu_fabs(0.0f - imp->y);
    float dz = ppu_fabs(0.0f - imp->z);
    if (fmax_sel(fmax_sel(dx, dy), dz) < 0.0002f) {
        Vec d = vec_sub(pos, &p->f_60);
        *out = normalize_xyz(d);
    } else {
        *out = normalize_xyz(*imp);
    }
}
