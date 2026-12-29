/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_78A98`
 * Address  : 0x00078A98 (disc)
 * Extent   : 0x00078A98 .. 0x00078B60 (200 bytes, 50 instructions)
 * Callee   : `sub_12830`, at 0x00012830 (disc)
 * Global   : `g_10723AC4`, at 0x10723AC4 (disc)
 * Global   : `g_10723AC8`, at 0x10723AC8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088AF74, 0x0088AF78 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_78A98.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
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

extern "C" void sub_78A98(Object *p0, Source *p1);

extern "C" void sub_78A98(Object *p0, Source *p1)
{
    Data *d = sub_12830(p0->f_6c)->f_40;
    p0->f_80 = entry_at(d->f_5c);
    p0->f_74 = d->f_60;
    p0->basis = p1->basis;
    p0->pos = p1->pos;
}
