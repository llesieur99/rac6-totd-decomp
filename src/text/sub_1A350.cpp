/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1A350`
 * Address  : 0x0001A350
 * Extent   : 0x0001A350 .. 0x0001A400 (176 bytes, 44 instructions)
 * Callee   : `sub_D1D80`, at 0x000D1D80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00888190, 0x00888194 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_1A350.cpp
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

struct Sub {
    char pad_0[0x214];
    float f_214;
    float f_218;
};
struct Owner {
    char pad_0[0x620];
    struct Sub f_620;
    char pad_83c[0x864 - 0x83c];
    unsigned char f_864;
};
struct Object {
    char pad_0[0x10];
    struct Owner *f_10;
    char pad_14[4];
    float f_18;
};

extern "C" unsigned char sub_D1D80(struct Sub *);

extern "C" unsigned int sub_1A350(struct Object *p0)
{
    struct Owner *o = p0->f_10;
    unsigned int r = 0;

    if (o->f_864 == 110 || !sub_D1D80(&o->f_620)) {
        struct Sub *s = &p0->f_10->f_620;
        s->f_214 = 0.0f;
        s->f_218 = 0.0f;
        r = 110;
    } else {
        float v = p0->f_18;
        struct Sub *s = &p0->f_10->f_620;
        s->f_214 = v * -25.0f;
        s->f_218 = v * -50.0f;
    }
    return r;
}
