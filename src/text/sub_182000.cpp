/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_182000`
 * Address  : 0x00182000 (disc)
 * Extent   : 0x00182000 .. 0x001820E8 (232 bytes, 58 instructions)
 * Callee   : `sub_C1158`, at 0x000C1158 (disc)
 * Callee   : `sub_10350`, at 0x00010350 (disc)
 * Callee   : `sub_116A0`, at 0x000116A0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_182000.cpp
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

struct Part {
    char pad_0[0x79];
    unsigned char f_79;
};
struct Moby {
    char pad_0[0x50];
    unsigned short f_50;
    char pad_52[0x2E];
    struct Part *f_80;
    char pad_84[4];
    struct Part *f_88;
};
struct Actor {
    char pad_0[0x14];
    struct Moby *moby;
    char pad_18[0x880 - 0x18];
    bool f_880;
};

extern "C" void sub_C1158(struct Actor *);
extern "C" void sub_10350(struct Part *, struct Part *);
extern "C" void sub_116A0(struct Moby *, int);

extern "C" void sub_182000(struct Actor *a)
{
    sub_C1158(a);
    if (a->f_880) {
        struct Moby *m = a->moby;
        if (m->f_50 != 0xFFFF) {
            struct Part *p = m->f_80;
            struct Part *q = m->f_88;
            sub_10350(p, q);
            if (p != 0) {
                p->f_79 &= 0xF7;
            }
            if (q != 0) {
                q->f_79 &= 0xF7;
            }
        }
        sub_116A0(a->moby, 0);
    }
}
