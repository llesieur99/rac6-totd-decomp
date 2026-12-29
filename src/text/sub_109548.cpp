/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_109548`
 * Address  : 0x00109548 (disc)
 * Extent   : 0x00109548 .. 0x001095EC (164 bytes, 41 instructions)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_109548.cpp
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
    char pad_0[0x58];
    char *f_58;
};
struct Owner {
    struct Vtable *f_0;
};
struct Object {
    char pad_0[4];
    char *f_4;
    char pad_8[8];
    struct Owner *f_10;
    unsigned char f_14;
};

extern "C" unsigned char sub_11330(char *);
extern "C" unsigned char sub_BEE48(struct Owner *, int, int);

extern "C" int sub_109548(struct Object *p0)
{
    unsigned char r = 0;

    if (sub_11330(p0->f_4)) {
        int a = ((int (*)(struct Owner *, unsigned int))p0->f_10->f_0->f_58)(
            p0->f_10, p0->f_14 ? 19 : 16);
        r = sub_BEE48(p0->f_10, a, 1);
    }
    return r;
}
