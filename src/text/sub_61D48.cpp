/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls and five branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `_ZN5Actor12method_61D48Ev`
 * Address  : 0x00061D78 (disc)
 * Extent   : 0x00061D78 .. 0x00061F60 (488 bytes, 122 instructions)
 * Callee   : `sub_13910`, at 0x00013910 (disc)
 * Callee   : `sub_BBD10`, at 0x000BBD40 (disc)
 * Callee   : `sub_10350`, at 0x00010350 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088A690 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_61D48.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

struct Vec {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Health {
    char pad_0[0x2C];
    int f_2c;
};

struct Part {
    char pad_0[0x79];
    unsigned char f_79;
};

struct MobyInfo {
    char pad_0[0x68];
    int f_68;
};

struct Entry {
    char pad_0[0x50];
    unsigned short f_50;
    char pad_52[2];
    MobyInfo *f_54;
    char pad_58[8];
    float f_60;
    char pad_64[0x1C];
    Part *f_80;
    char pad_84[4];
    Part *f_88;
    char pad_8c[0x8C];
    unsigned long long f_118;
};

struct Effect {
    Entry *moby;
    char pad_4[12];
    Vec position, x, y, z;
    char pad_50[4];
    unsigned char has_source;
    char pad_55[3];
    Entry *source;
    char pad_5c[8];
    int f_64;
    char pad_68[16];
    unsigned short f_78;
    char pad_7a[2];
    unsigned char f_7c, f_7d;
    bool f_7e;
    unsigned char f_7f;
};

struct EffectKey {
    unsigned short a, b;
};

struct Owner {
    char *vtable;
    char pad_4[16];
    Entry *moby;
};

struct Actor : Owner {
    char pad_18[6];
    EffectKey f_1e;
    char pad_22[0x3E];
    Health health;
    char pad_90[0x94];
    int f_124;
    float f_128;
    int f_12c;
    char pad_130[9];
    signed char f_139;
    bool f_13a;
    bool f_13b;

    void method_61D48();
};

extern "C" {
extern void sub_13910(Owner *);
extern void sub_BBD10(Health *, float, int);
extern void sub_10350(Part *, Part *);
extern void sub_137E0(Effect *, int);
extern void sub_11070(EffectKey *, Effect *);
}

void Actor::method_61D48()
{
    Owner *owner = this;
    sub_13910(owner);
    Health *h = (Health *)((char *)this + 0x60);
    sub_BBD10(h, 1.0f, 0);
    f_13b = false;
    if (f_13a)
        h->f_2c = -3;
    else
        h->f_2c = 0x80000;
    f_139 = -1;
    f_12c = 0;
    if (moby->f_60 >= 64.0f)
        moby->f_60 = 80.0f;
    if (moby->f_50 != 0xFFFF) {
        Part *a = moby->f_80;
        Part *b = moby->f_88;
        sub_10350(a, b);
        if (a)
            a->f_79 &= ~8;
        if (b)
            b->f_79 &= ~8;
    }
    f_128 = 4096.0f;
    moby->f_118 &= ~(((1ULL << moby->f_54->f_68) - 1) << 1);
    moby->f_118 |= 1;
    Effect req;
    EffectKey res;
    sub_137E0(&req, 5);
    req.f_7e = true;
    req.moby = owner->moby;
    req.f_64 = 1;
    sub_11070(&res, &req);
    f_1e = res;
    f_124 = -1;
}
