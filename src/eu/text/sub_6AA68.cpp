/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_6AA68`
 * Address  : 0x0006AA68 (disc)
 * Extent   : 0x0006AA68 .. 0x0006AAFC (148 bytes, 37 instructions)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 *
 * Copies the source's position and basis into the object, then calls the
 * virtual at 0x40. The inline setters give the separate base pointers of
 * the retail; -frename-registers and -fno-strict-aliasing are both needed
 * (without either the words differ).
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

extern "C" void sub_6AA68(Object *p0, Source *p1);

void sub_6AA68(Object *p0, Source *p1)
{
    p0->setPosition(p1->pos);
    p0->setBasis(p1->basis);
    ((void (*)(Object *, Source *))p0->vtable[0x40 / 4])(p0, p1);
}
