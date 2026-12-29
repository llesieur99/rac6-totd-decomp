/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_18030`
 * Address  : 0x00018030
 * Extent   : 0x00018030 .. 0x00018110 (224 bytes, 56 instructions)
 * Callee   : `sub_D0E68`, at 0x000D0E68 (disc)
 * Callee   : `sub_15EF8`, at 0x00015EF8 (disc)
 * Callee   : `sub_14C48`, at 0x00014C48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_18030.cpp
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

struct sub_18030_vtable {
    char pad_0[0x4C];
    char *f_4c;
};

struct sub_18030_owner {
    struct sub_18030_vtable *f_0;
};

struct sub_18030_self {
    char pad_0[0x10];
    struct sub_18030_owner *f_10;
};

extern "C" unsigned char sub_D0E68(char *);
extern "C" unsigned char sub_15EF8(char *);
extern "C" unsigned char sub_14C48(struct sub_18030_owner *, int, int);

extern "C" int sub_18030(struct sub_18030_self *p0)
{
    if (sub_D0E68((char *)p0 + 0x20) == 0) {
        return 0;
    }
    if (sub_15EF8((char *)p0->f_10 + 0x70) == 0) {
        int r1 = ((int (*)(struct sub_18030_owner *, int))p0->f_10->f_0->f_4c)(
            p0->f_10, 1);
        return sub_14C48(p0->f_10, r1, 1);
    } else {
        int r1 = ((int (*)(struct sub_18030_owner *, int))p0->f_10->f_0->f_4c)(
            p0->f_10, 6);
        return sub_14C48(p0->f_10, r1, 1);
    }
}
