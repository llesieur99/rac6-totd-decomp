/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_18EB0`
 * Address  : 0x00018EB0
 * Extent   : 0x00018EB0 .. 0x00018F68 (184 bytes, 46 instructions)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_15EF8`, at 0x00015EF8 (disc)
 * Callee   : `sub_14C48`, at 0x00014C48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_18EB0.cpp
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
struct Owner {
    struct Vtable *f_0;
    char pad_4[0x6c];
    char f_70[1];
};
struct Object {
    char pad_0[4];
    char *f_4;
    char pad_8[8];
    struct Owner *f_10;
};

extern "C" unsigned char sub_11330(char *);
extern "C" unsigned char sub_15EF8(char *);
extern "C" unsigned char sub_14C48(struct Owner *, int, int);

extern "C" int sub_18EB0(struct Object *p0)
{
    unsigned char r = 0;

    if (sub_11330(p0->f_4)) {
        unsigned char v = sub_15EF8(p0->f_10->f_70);
        int a = ((int (*)(struct Owner *, unsigned int))p0->f_10->f_0->f_4c)(
            p0->f_10, v ? 6 : 1);
        r = sub_14C48(p0->f_10, a, 1);
    }
    return r;
}
