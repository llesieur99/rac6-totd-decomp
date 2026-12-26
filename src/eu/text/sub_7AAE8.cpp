/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_7AAE8`
 * Address  : 0x0007AAE8 (disc)
 * Extent   : 0x0007AAE8 .. 0x0007AC08 (288 bytes, 72 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088B064, 0x0088B068 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 *
 * Takes the source's basis and places the object at the source's point,
 * moved half a unit along the second axis and three units against the third.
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

extern "C" void sub_7AAE8(Object *p0, const Source *p1);

void sub_7AAE8(Object *p0, const Source *p1)
{
    p0->rotation.quad = p1->rotation.quad;
    const Rotation &m = p0->rotation;
    p0->pos = add_scaled(add_scaled(p1->point, m.row[1], 0.5f), m.row[2], -3.0f);
}
