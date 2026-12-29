/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_17B70`
 * Address  : 0x00017B70
 * Extent   : 0x00017B70 .. 0x00017C80 (272 bytes, 68 instructions)
 * Callee   : `sub_C6DE0`, at 0x000C6DE0 (disc)
 * Callee   : `sub_15EF8`, at 0x00015EF8 (disc)
 * Callee   : `sub_14C48`, at 0x00014C48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_17B70.cpp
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

struct sub_17B70_vtable {
    char pad_0[0x24];
    char *f_24;
    char pad_28[0x24];
    char *f_4c;
};

struct sub_17B70_owner {
    struct sub_17B70_vtable *f_0;
};

struct sub_17B70_self {
    char pad_0[0x10];
    struct sub_17B70_owner *f_10;
};

extern "C" unsigned char sub_C6DE0(void *, int);
extern "C" unsigned char sub_15EF8(char *);
extern "C" unsigned char sub_14C48(struct sub_17B70_owner *, int, int);

extern "C" int sub_17B70(struct sub_17B70_self *p0)
{
    void *r0 = ((void *(*)(struct sub_17B70_owner *, int))p0->f_10->f_0->f_24)(
        p0->f_10, 0xE3);
    if ((bool)(r0 == 0 || sub_C6DE0(r0, 1) != 0)) {
        unsigned char b = sub_15EF8((char *)p0->f_10 + 0x70);
        int r1 = ((int (*)(struct sub_17B70_owner *, unsigned int))p0->f_10->f_0->f_4c)(
            p0->f_10, b != 0 ? 6u : 1u);
        return sub_14C48(p0->f_10, r1, 1);
    } else {
        return 0;
    }
}
