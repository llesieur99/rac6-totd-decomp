/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_160D40`
 * Address  : 0x00160D40 (disc)
 * Extent   : 0x00160D40 .. 0x00160E10 (208 bytes, 52 instructions)
 * Callee   : `sub_CFAA8`, at 0x000CFAA8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_160D40.cpp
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

struct sub_160D40_s0;
struct sub_160D40_s1;
struct sub_160D40_s2;
struct sub_160D40_s0 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_160D40_s1 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_160D40_s2 {
    char pad_0[0x4];
    char *f_4;
    char pad_8[0x98];
    unsigned int f_a0;
};

extern "C" unsigned char sub_CFAA8(char *, double);

extern "C" int sub_160D40(struct sub_160D40_s2 *p0, double f0)
{
    unsigned char z = 0;
    struct sub_160D40_s1 *q0 = (struct sub_160D40_s1 *)((char *)p0 + 0xC0);
    switch (p0->f_a0) {
    case 3: {
        char *v0 = p0->f_4;
        struct sub_160D40_s0 *q2 = (struct sub_160D40_s0 *)(v0 + 0x30);
        z =
            (f0 > __builtin_sqrt((((q0->f_8 - q2->f_8) * (q0->f_8 - q2->f_8))
                    + (((q0->f_0 - q2->f_0) * (q0->f_0 - q2->f_0))
                            + ((q0->f_4 - q2->f_4) * (q0->f_4 - q2->f_4))))));
        break;
    }
    case 4: {
        char *q1 = (char *)p0 + 0x20;
        unsigned char r0 = sub_CFAA8(q1, f0);
        z = (unsigned char)r0;
        break;
    }
    }
    return z;
}
