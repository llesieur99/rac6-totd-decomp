/*
 * Target   : EU (BCES00052)
 * Symbol   : `_ZN7RequestC2EP5EntryPK3VecPK6Params`
 * Address  : 0x000BB1C8 (disc)
 * Extent   : 0x000BB1C8 .. 0x000BB438 (624 bytes, 156 instructions)
 * Symbol   : `_ZN7RequestC1EP5EntryPK3VecPK6Params`
 * Address  : 0x000BB438 (disc)
 * Extent   : 0x000BB438 .. 0x000BB6A8 (624 bytes, 156 instructions)
 * Callee   : `_ZN6Field8C1Ev`, at 0x00012EF0 (disc)
 * Callee   : `_ZN6ParamsC1Ev`, at 0x000BBAB8 (disc)
 * Callee   : `sub_BAEA8`, at 0x000BAEA8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008900D0, 0x008900D4, 0x008900DC (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 * Not pure C evidence: the square root, the subtraction and the selects are
 * the inline assembly of `FPU.h`.
 */
#include "FPU.h"

struct Field8 {
    unsigned long long v;
    Field8();
};

struct Params {
    Field8 f_00;
    Field8 f_08;
    Field8 f_10;
    float f_18;
    int f_1c;
    int f_20;
    int f_24;
    float f_28;
    Params();
};

struct Vec {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Entry {
    char pad_0[0x48];
    unsigned long long id;
    char pad_50[0x20];
    Vec f_70;
};

struct Request {
    Field8 owner;
    unsigned int flags;
    char pad_c[4];
    Params params;
    float f_40;
    char pad_44[12];
    Vec f_50;
    Vec f_60;
    Vec f_70;

    Request(Entry *target, const Vec *dir, const Params *p);
};

extern "C" void sub_BAEA8(Request *) __attribute__((visibility("hidden")));

static inline Vec vec_normalized(const Vec *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale = 1.0f / ppu_sqrt(square);
    float valid = ppu_fsub(square, 1.0e-30f);
    Vec r;
    r.x = ppu_fsel(valid, v->x * scale, 1.0f);
    r.y = ppu_fsel(valid, v->y * scale, 0.0f);
    r.z = ppu_fsel(valid, v->z * scale, 0.0f);
    r.w = ppu_fsel(valid, scale * v->w, 0.0f);
    return r;
}

static inline Vec vec_scale(const Vec *v, float s)
{
    Vec r;
    r.x = v->x * s;
    r.y = v->y * s;
    r.z = v->z * s;
    r.w = v->w * s;
    return r;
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

static inline Vec vec_neg(const Vec *v)
{
    Vec r;
    r.x = -v->x;
    r.y = -v->y;
    r.z = -v->z;
    r.w = -v->w;
    return r;
}

static inline void normalize_xyz(Vec *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale = 1.0f / ppu_sqrt(square);
    float x = v->x * scale, y = v->y * scale, z = v->z * scale;
    float valid = ppu_fsub(square, 1.0e-30f);
    v->x = ppu_fsel(valid, x, 1.0f);
    v->y = ppu_fsel(valid, y, 0.0f);
    v->z = ppu_fsel(valid, z, 0.0f);
}

Request::Request(Entry *target, const Vec *dir, const Params *p)
{
    Vec n = vec_normalized(dir);
    owner.v = target->id;
    flags = 0;
    params = *p;
    f_40 = 0.0f;
    Vec offset = vec_scale(&n, target->f_70.w);
    f_50 = vec_sub(&target->f_70, &offset);
    f_60 = vec_neg(&n);
    normalize_xyz(&f_60);
    sub_BAEA8(this);
}
