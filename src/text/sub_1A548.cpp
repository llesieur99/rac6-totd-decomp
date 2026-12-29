/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls and seven branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1A548`
 * Address  : 0x0001A548
 * Extent   : 0x0001A548 .. 0x0001A680 (312 bytes, 78 instructions)
 * Callee   : `sub_1DED8`, at 0x0001DED8 (disc)
 * Callee   : `sub_10B60`, at 0x00010B60 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_1A548.cpp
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

struct Actor {
    char pad_0[0x30];
    char pos[16];
};
struct Owner {
    char pad_0[0x14];
    struct Actor *f_14;
    char pad_18[0x5be - 0x18];
    unsigned short f_5be;
    char pad_5c0[8];
    void *f_5c8;
    char pad_5cc[0x864 - 0x5cc];
    unsigned char f_864;
};
struct Object {
    char pad_0[0x10];
    struct Owner *f_10;
};

extern "C" unsigned char sub_1DED8(struct Owner *);
extern "C" int sub_10B60(char *, void *);
extern "C" unsigned char sub_BEE48(struct Owner *, int, int);
extern "C" void sub_103E0(unsigned short *, int);

extern "C" int sub_1A548(struct Object *p0)
{
    struct Owner *o = p0->f_10;

    if (sub_1DED8(o)) {
        sub_103E0(&o->f_5be, 0);
        return 1;
    }
    o = p0->f_10;
    if (o->f_5c8 != 0) {
        if (!sub_10B60(o->f_14->pos, o->f_5c8)) {
            if (sub_BEE48(p0->f_10, 1176, 1))
                return 1;
        }
    }
    {
        struct Owner *o2 = p0->f_10;
        int s = o2->f_864;
        if (s != 107 && s != 108 && s != 110) {
            o2->f_864 = 0;
            if (sub_BEE48(p0->f_10, 1176, 1)) {
                sub_103E0(&o2->f_5be, 0);
                return 1;
            }
        }
    }
    return 0;
}
