/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls and five branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1F9D8`
 * Address  : 0x0001F9D8
 * Extent   : 0x0001F9D8 .. 0x0001FB18 (320 bytes, 80 instructions)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_CFB48`, at 0x000CFB48 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00888370, 0x00888388, 0x0088838C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_1F9D8.cpp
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
    int state;
    float time;
    unsigned char flag;
};

struct Body {
    char pad_0[0x200];
    float f_200;
};

struct Owner {
    char pad_0[0x388];
    struct Body *f_388;
};

struct Object {
    char pad_0[4];
    void *f_4;
    char pad_8[8];
    struct Owner *f_10;
    char pad_14[0x90];
    struct Timer timer;
};

extern struct Clock g_10731D00;

extern "C" unsigned char sub_11330(void *);
extern "C" unsigned char sub_CFB48(char *);

static inline void change(struct Timer *t, int state)
{
    t->state = state;
    t->flag = 1;
    t->time = g_10731D00.f_b4;
}

extern "C" void sub_1F9D8(struct Object *p0)
{
    struct Timer *t = &p0->timer;

    switch (t->state) {
    case 0:
        change(t, 1);
        break;
    case 1:
        if (sub_11330(p0->f_4))
            change(t, 2);
        break;
    case 2:
        if (sub_CFB48((char *)p0 + 0x20))
            change(t, 3);
        break;
    case 3:
        if (p0->f_10->f_388->f_200 > 0.0f)
            change(t, 4);
        break;
    case 4:
        if (sub_11330(p0->f_4))
            change(t, 5);
        break;
    }
}
