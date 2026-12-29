/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Takes the source's basis and places the object at the source's point,
 * moved half a unit along the second axis and three units against the third.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_7AB18`
 * Address  : 0x0007AB18 (disc)
 * Extent   : 0x0007AB18 .. 0x0007AC38 (288 bytes, 72 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088B064, 0x0088B068 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_7AB18.cpp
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

union Rotation {
    Basis quad;
    Vec4 row[3];
};

struct Object {
    char pad_00[0x10];
    Rotation rotation;
    Vec4 pos;
};

struct Source {
    char pad_00[0x30];
    Vec4 point;
    Rotation rotation;
};

static inline Vec4 add_scaled(const Vec4 &a, Vec4 b, float s)
{
    Vec4 r = { s * b.x + a.x, s * b.y + a.y, s * b.z + a.z, s * b.w + a.w };
    return r;
}

extern "C" void sub_7AB18(Object *p0, const Source *p1);

extern "C" void sub_7AB18(Object *p0, const Source *p1)
{
    p0->rotation.quad = p1->rotation.quad;
    const Rotation &m = p0->rotation;
    p0->pos = add_scaled(add_scaled(p1->point, m.row[1], 0.5f), m.row[2], -3.0f);
}
