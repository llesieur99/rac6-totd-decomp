/*
 * Target   : EU (BCES00052)
 * Address  : 0x0006C118 (disc)
 * Extent   : 0x0006C118 .. 0x0006C15C (68 bytes, 17 instructions)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Basis {
    vector float r0;
    vector float r1;
    vector float r2;
};

struct Body {
    char pad[16];
    struct Basis basis;
    struct Vec4 pos;
};

void sub_6C118(struct Body *self, const struct Vec4 *pos, const struct Basis *basis)
{
    self->pos = *pos;
    self->basis = *basis;
}
