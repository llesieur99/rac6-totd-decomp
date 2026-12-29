/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Places the object at the source's position and basis, reads a float from
 * a virtual of the provider and sets up the embedded record at 0x74. The
 * flags are those of sub_6AA98, whose inline setters it repeats.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_6B0D8`
 * Address  : 0x0006B0D8 (disc)
 * Extent   : 0x0006B0D8 .. 0x0006B1E8 (272 bytes, 68 instructions)
 * Callee   : `sub_11D50`, at 0x00011D50 (disc)
 * Callee   : `sub_68428`, at 0x00068428 (disc)
 * Callee   : `sub_11600`, at 0x00011600 (disc)
 * Global   : `g_10060318`, at 0x10060318 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088AB10, 0x0088AB14 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_6B0D8.cpp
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

struct Probe;

struct Provider {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual float value();
};

struct Source {
    char pad_00[0xA0];
    Vec4 f_a0;
    char pad_b0[0x2020];
    Basis basis;
    Vec4 pos;
};

struct Shape {
    char pad_00[0x50];
    int f_50;
};

struct Emitter {
    const void *f_00;
    int f_04;
    char pad_08[0x3C];
    int f_44;
    float f_48;
    inline void init(const void *name, int id) { f_48 = 10.0f; f_00 = name; f_04 = id; f_44 = -1; }
};

struct Object {
    void **vtable;
    char pad_04[0xC];
    Basis basis;
    Vec4 pos;
    char pad_50[0x10];
    float f_60;
    char pad_64[0x10];
    Emitter emitter;
    Vec4 f_c0;
    float f_d0;
    inline void setPosition(const Vec4 &v) { pos = v; }
    inline void setBasis(const Basis &b) { basis = b; }
};

extern "C" Provider *sub_11D50(void);
extern "C" Shape *sub_68428(Source *);
extern "C" void sub_11600(Emitter *);
extern char g_10060318[];
extern "C" void sub_6B0D8(Object *p0, Source *p1);

extern "C" void sub_6B0D8(Object *p0, Source *p1)
{
    p0->setPosition(p1->pos);
    p0->setBasis(p1->basis);
    Provider *c = sub_11D50();
    p0->f_60 = c->value();
    p0->f_c0 = p1->f_a0;
    p0->f_d0 = 10.0f;
    Shape *s = sub_68428(p1);
    p0->emitter.init(g_10060318, s->f_50);
    sub_11600(&p0->emitter);
}
