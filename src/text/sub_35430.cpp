/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_35430`
 * Address  : 0x00035430 (disc)
 * Extent   : 0x00035430 .. 0x000354CC (156 bytes, 39 instructions)
 * Callee   : `sub_129C0`, at 0x000129C0 (disc)
 * Callee   : `sub_827F38`, at 0x00827F38 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00889AAC, 0x00889AB0, 0x00889AB4 (disc)
 * Global   : `g_101AFCE0`, at 0x101AFCE0 (disc)
 * Function : `sub_36610`, at 0x00036610 (disc), its descriptor at 0x0085AA68
 * Function : `sub_36958`, at 0x00036958 (disc), its descriptor at 0x0085AA80
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_35430.cpp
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

struct sub_35430_g0 {
    char pad_0[0x40];
    unsigned char f_40;
    unsigned char f_41;
};

struct sub_35430_l0 {
    unsigned int f_0;
    void (*f_4)(void);
    unsigned int f_8;
    void (*f_c)(void);
    char pad_10[16];
    unsigned int f_20;
    unsigned int f_24;
    char pad_28[8];
};

extern struct sub_35430_g0 g_101AFCE0;
extern "C" void sub_36610(void);
extern "C" void sub_36958(void);
extern "C" int sub_129C0(void *);
extern "C" void *sub_827F38(void *, int, int);

extern "C" void sub_35430(unsigned char p0, unsigned char p1)
{
    struct sub_35430_l0 l0;
    sub_827F38(&l0, 0, 0x30);
    l0.f_20 = 6;
    l0.f_24 = 2;
    l0.f_0 = 0;
    l0.f_4 = sub_36958;
    l0.f_8 = 0;
    l0.f_c = sub_36610;
    g_101AFCE0.f_40 = p0;
    g_101AFCE0.f_41 = p1;
    sub_129C0(&l0);
}
