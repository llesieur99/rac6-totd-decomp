/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Copies the source's position and basis into the object, then calls the
 * virtual at 0x40. The inline setters give the separate base pointers of
 * the retail; -frename-registers and -fno-strict-aliasing are both needed
 * (without either the words differ).
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_6AA98`
 * Address  : 0x0006AA98 (disc)
 * Extent   : 0x0006AA98 .. 0x0006AB2C (148 bytes, 37 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_6AA98.cpp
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

struct Source {
    char pad_00[0x20D0];
    Basis basis;
    Vec4 pos;
};

struct Object {
    void **vtable;
    char pad_04[0xC];
    Basis basis;
    Vec4 pos;
    inline void setPosition(const Vec4 &v) { pos = v; }
    inline void setBasis(const Basis &b) { basis = b; }
};

extern "C" void sub_6AA98(Object *p0, Source *p1);

extern "C" void sub_6AA98(Object *p0, Source *p1)
{
    p0->setPosition(p1->pos);
    p0->setBasis(p1->basis);
    ((void (*)(Object *, Source *))p0->vtable[0x40 / 4])(p0, p1);
}
