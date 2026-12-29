/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_6C148`
 * Address  : 0x0006C148 (disc)
 * Extent   : 0x0006C148 .. 0x0006C18C (68 bytes, 17 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_6C148.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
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

extern "C" void sub_6C148(struct Body *self, const struct Vec4 *pos, const struct Basis *basis)
{
    self->pos = *pos;
    self->basis = *basis;
}
