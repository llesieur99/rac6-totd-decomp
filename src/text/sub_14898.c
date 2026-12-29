/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Address  : 0x00014898
 * Extent   : 0x00014898 .. 0x000148DC (68 bytes, 17 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing
 *
 *     python tools/verify_bodies.py --disc-only sub_14898.c
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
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
    struct Basis basis;
    struct Vec4 pos;
};

struct Owner {
    char pad[0x14];
    struct Body *body;
};

void sub_14898(struct Owner *p0, const struct Vec4 *p1, const struct Basis *p2)
{
    p0->body->pos = *p1;
    p0->body->basis = *p2;
}
