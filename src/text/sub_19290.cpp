/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_19290`
 * Address  : 0x00019290
 * Extent   : 0x00019290 .. 0x00019330 (160 bytes, 40 instructions)
 * Callee   : `sub_14C48`, at 0x00014C48 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00888140 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_19290.cpp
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

struct Vtable {
    char pad_0[0x4c];
    char *f_4c;
};
struct Body {
    char pad_0[0x164];
    float f_164;
};
struct Owner {
    struct Vtable *f_0;
    char pad_4[0x384];
    struct Body *f_388;
};
struct Object {
    char pad_0[0x10];
    struct Owner *f_10;
    int f_14;
};

extern "C" unsigned char sub_14C48(struct Owner *, int, int);

extern "C" int sub_19290(struct Object *p0)
{
    unsigned char r = 0;
    struct Owner *o = p0->f_10;
    struct Body *b = o->f_388;
    bool c = (p0->f_14 == 1 && b->f_164 < 0.0002f);

    if (c) {
        int a = ((int (*)(struct Owner *, int))o->f_0->f_4c)(o, 1);
        r = sub_14C48(p0->f_10, a, 1);
    }
    return r;
}
