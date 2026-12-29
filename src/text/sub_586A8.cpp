/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls and seven branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_586A8`
 * Address  : 0x000586A8 (disc)
 * Extent   : 0x000586A8 .. 0x00058828 (384 bytes, 96 instructions)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A35C, 0x0088A360, 0x0088A364, 0x0088A368,
 *            0x0088A36C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_586A8.cpp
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

struct Clock {
    char pad_0[0xb4];
    float f_b4;
};

struct Timer {
    unsigned int state;
    float time;
    unsigned char flag;
};

struct Inner {
    char pad_0[0x14];
    void *f_14;
};

struct Object {
    char pad_0[4];
    void *f_4;
    char pad_8[8];
    struct Inner *f_10;
    struct Timer timer;
    char pad_20[0x68];
    float delay;
    char pad_8c[6];
    unsigned char f_92;
};

extern struct Clock g_10731D00;
extern char g_10731DA0[];

extern "C" unsigned char sub_11330(void *);
extern "C" float sub_12B60(void *);
extern "C" unsigned char sub_14000(char *, float *, float);

static inline void change(struct Timer *t, int state)
{
    t->state = state;
    t->flag = 1;
    t->time = g_10731D00.f_b4;
}

extern "C" void sub_586A8(struct Object *p0)
{
    struct Timer *t = &p0->timer;

    switch (t->state) {
    case 0:
        if (sub_11330(p0->f_10->f_14))
            change(t, 6);
        break;
    case 1:
        if (sub_11330(p0->f_10->f_14))
            change(t, 2);
        break;
    case 2:
        if (sub_14000(g_10731DA0, &p0->delay, 1.0f))
            change(t, 3);
        break;
    case 3:
        if (sub_12B60(p0->f_4) >= 26.0f)
            change(t, 4);
        break;
    case 4:
        if (sub_11330(p0->f_10->f_14))
            change(t, p0->f_92 > 2 ? 5 : 4);
        break;
    case 5:
        if (sub_11330(p0->f_10->f_14))
            change(t, 6);
        break;
    }
}
