/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_179B8`
 * Address  : 0x000179B8
 * Extent   : 0x000179B8 .. 0x00017A70 (184 bytes, 46 instructions)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_15EF8`, at 0x00015EF8 (disc)
 * Callee   : `sub_14C48`, at 0x00014C48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_179B8.cpp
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

struct sub_179B8_vtable {
    char pad_0[0x4C];
    char *f_4c;
};

struct sub_179B8_owner {
    struct sub_179B8_vtable *f_0;
};

struct sub_179B8_self {
    char pad_0[0x4];
    unsigned int f_4;
    char pad_8[0x8];
    struct sub_179B8_owner *f_10;
};

extern "C" unsigned char sub_11330(unsigned int);
extern "C" unsigned char sub_15EF8(char *);
extern "C" unsigned char sub_14C48(struct sub_179B8_owner *, int, int);

extern "C" int sub_179B8(struct sub_179B8_self *p0)
{
    if (sub_11330(p0->f_4) == 0) {
        return 0;
    }
    unsigned char b = sub_15EF8((char *)p0->f_10 + 0x70);
    int r1 = ((int (*)(struct sub_179B8_owner *, unsigned int))p0->f_10->f_0->f_4c)(
        p0->f_10, b != 0 ? 6u : 1u);
    return sub_14C48(p0->f_10, r1, 1);
}
