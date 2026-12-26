/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_78A68`
 * Address  : 0x00078A68 (disc)
 * Extent   : 0x00078A68 .. 0x00078B30 (200 bytes, 50 instructions)
 * Callee   : `sub_12830`, at 0x00012830 (disc)
 * Global   : `g_10723AC4`, at 0x10723AC4 (disc)
 * Global   : `g_10723AC8`, at 0x10723AC8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088AF74, 0x0088AF78 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */

struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Basis {
    vector float r0, r1, r2;
};

struct Entry {
    char pad_00[16];
};

struct Data {
    char pad_00[0x5c];
    int f_5c;
    float f_60;
};

struct Found {
    char pad_00[0x40];
    Data *f_40;
};

struct Object {
    char pad_00[0x10];
    Basis basis;
    Vec4 pos;
    char pad_50[0x1c];
    unsigned int f_6c;
    char pad_70[4];
    float f_74;
    char pad_78[8];
    Entry *f_80;
};

struct Source {
    char pad_0000[0x20d0];
    Basis basis;
    Vec4 pos;
};

extern "C" Found *sub_12830(unsigned int);
struct GroupCount { int count; };
extern GroupCount g_10723AC4;
extern Entry *g_10723AC8;

static inline Entry *entry_at(int i)
{
    if (i >= 0 && i < g_10723AC4.count)
        return &g_10723AC8[i];
    return 0;
}

extern "C" void sub_78A68(Object *p0, Source *p1);

void sub_78A68(Object *p0, Source *p1)
{
    Data *d = sub_12830(p0->f_6c)->f_40;
    p0->f_80 = entry_at(d->f_5c);
    p0->f_74 = d->f_60;
    p0->basis = p1->basis;
    p0->pos = p1->pos;
}
