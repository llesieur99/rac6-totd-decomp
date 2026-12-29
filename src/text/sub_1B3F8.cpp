/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1B3F8`
 * Address  : 0x0001B3F8
 * Extent   : 0x0001B3F8 .. 0x0001B550 (344 bytes, 86 instructions)
 * Callee   : `sub_D11C8`, at 0x000D11C8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00888210, 0x00888214, 0x00888218 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_1B3F8.cpp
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

struct sub_1B3F8_v {
    float x, y, z, w;
} __attribute__((aligned(16)));
struct sub_1B3F8_s0;
struct sub_1B3F8_vt {
    char pad_0[0x24];
    void (*f_24)(struct sub_1B3F8_s0 *);
};
struct sub_1B3F8_src {
    char pad_0[0x20];
    struct sub_1B3F8_v f_20;
    struct sub_1B3F8_v f_30;
};
struct sub_1B3F8_s3 {
    char pad_0[0x14];
    struct sub_1B3F8_src *f_14;
};
struct sub_1B3F8_s1 {
    char pad_0[0x5C4];
    struct sub_1B3F8_s3 *f_5c4;
    struct sub_1B3F8_src *f_5c8;
};
struct sub_1B3F8_dst {
    char pad_0[0x20];
    struct sub_1B3F8_v f_20;
    struct sub_1B3F8_v f_30;
    float f_40;
    char pad_44[0x8];
    float f_4c;
};
struct sub_1B3F8_q {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_1B3F8_s0 {
    struct sub_1B3F8_vt *f_0;
    char pad_4[0xC];
    struct sub_1B3F8_s1 *f_10;
    char pad_14[0x4C];
    struct sub_1B3F8_dst f_60;
    char pad_b0[0xC];
    struct sub_1B3F8_q f_bc;
};
struct sub_1B3F8_g {
    char pad_0[0xB4];
    float f_b4;
};

extern struct sub_1B3F8_g g_10731D00[];
extern "C" void sub_D11C8(struct sub_1B3F8_dst *);

static inline void change(struct sub_1B3F8_q *q, unsigned int state)
{
    q->f_0 = state;
    q->f_8 = 1;
    q->f_4 = g_10731D00->f_b4;
}

extern "C" void sub_1B3F8(struct sub_1B3F8_s0 *p0)
{
    struct sub_1B3F8_src *s = p0->f_10->f_5c4->f_14;
    p0->f_0->f_24(p0);
    struct sub_1B3F8_src *a = p0->f_10->f_5c8;
    if (a) {
        struct sub_1B3F8_dst *q2 = &p0->f_60;
        q2->f_20 = a->f_30;
        q2->f_30 = a->f_20;
        q2->f_40 = 1.75f;
        q2->f_4c = 0;
        change(&p0->f_bc, 0);
    } else {
        struct sub_1B3F8_dst *q2 = &p0->f_60;
        q2->f_20 = s->f_30;
        q2->f_30 = s->f_20;
        q2->f_40 = 1.75f;
        q2->f_4c = 0.5f;
        change(&p0->f_bc, 1);
    }
    sub_D11C8(&p0->f_60);
}
