/*
 * Target   : EU (BCES00052)
 * Symbol   : `_ZN7RequestC2EP3HitPK6Params`
 * Address  : 0x000BB6A8 (disc)
 * Extent   : 0x000BB6A8 .. 0x000BB828 (384 bytes, 96 instructions)
 * Symbol   : `_ZN7RequestC1EP3HitPK6Params`
 * Address  : 0x000BB828 (disc)
 * Extent   : 0x000BB828 .. 0x000BB9A8 (384 bytes, 96 instructions)
 * Callee   : `_ZN6Field8C1Ev`, at 0x00012EF0 (disc)
 * Callee   : `_ZN6ParamsC1Ev`, at 0x000BBAB8 (disc)
 * Callee   : `sub_105B0`, at 0x000105B0 (disc)
 * Callee   : `sub_BAEA8`, at 0x000BAEA8 (disc)
 * Global   : `g_10650288`, at 0x10650288 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008900D0, 0x008900D4, 0x008900DC, 0x008900E0 (disc)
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
};

struct HitTarget {
    char pad_0[0x78];
    unsigned char f_78;
};

struct Hit {
    char pad_0[0x10];
    Vec f_10;
    char pad_20[0x10];
    Vec f_30;
    char pad_40[0x10];
    HitTarget *f_50;
    float f_54;
    char pad_58[4];
    unsigned short f_5c;
};

struct Request {
    Field8 owner;
    unsigned int flags;
    char pad_c[4];
    Params params;
    float f_40;
    unsigned short f_44;
    unsigned short f_46;
    char pad_48[8];
    Vec f_50;
    Vec f_60;
    Vec f_70;

    Request(Hit *hit, const Params *p);
};

extern "C" {
    extern unsigned long long g_10650288;
    extern Entry *sub_105B0(HitTarget *);
    extern void sub_BAEA8(Request *) __attribute__((visibility("hidden")));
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

Request::Request(Hit *hit, const Params *p)
{
    params = *p;
    flags = 0;
    Entry *e = sub_105B0(hit->f_50);
    if (e)
        owner.v = e->id;
    else
        owner.v = g_10650288;
    f_40 = hit->f_54;
    f_50 = hit->f_10;
    f_60 = hit->f_30;
    f_44 = hit->f_5c;
    f_46 = hit->f_50->f_78 & 0xF;
    normalize_xyz(&f_60);
    sub_BAEA8(this);
}
