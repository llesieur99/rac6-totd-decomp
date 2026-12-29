/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_1B3F8`: a routine of three calls and one branch.
 * * `sub_1B6E8`: a routine of one call.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1B3F8`
 * Address  : 0x0001B3F8
 * Extent   : 0x0001B3F8 .. 0x0001B550 (344 bytes, 86 instructions)
 * Symbol   : `sub_1B6E8`
 * Address  : 0x0001B6E8
 * Extent   : 0x0001B6E8 .. 0x0001B764 (124 bytes, 31 instructions)
 * Callee   : `sub_D11C8`, at 0x000D11C8 (disc)
 * Callee   : `sub_D0B58`, at 0x000D0B58 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00888208, 0x00888210, 0x00888214, 0x00888218, 0x00888220,
 *            0x00888224, 0x00888228, 0x0088822C, 0x00888230 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_1B3F8.cpp
 *
 * The source of `sub_1B3F8` and `sub_1B6E8` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file.
 * The names, the types and the layouts are inferences; a type or a global
 * that two functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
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

struct sub_1B6E8_s0;

struct sub_1B6E8_s1;

struct sub_1B6E8_s0 {
    char pad_0[0x550];
    char *f_550;
};

struct sub_1B6E8_s1 {
    char pad_0[0x10];
    struct sub_1B6E8_s0 *f_10;
    char pad_14[0xB0 - 0x14];
    float f_b0;
};

struct sub_1B6E8_s2 {
    float f_0;
    float f_4;
    float f_8;
};

extern "C" void sub_D0B58(char *, char *, float, float, float);

extern "C" void sub_1B6E8(struct sub_1B6E8_s1 *p0)
{
    p0->f_b0 = 2.0f;
    struct sub_1B6E8_s2 *q0 = (struct sub_1B6E8_s2 *)((p0->f_10)->f_550 + 0x1C4);
    q0->f_0 = 7.0f;
    q0->f_4 = 7.0f;
    q0->f_8 = 3.5f;
    sub_D0B58((char *)p0 + 0x60, (p0->f_10)->f_550, 0.0f, 1.0f, 0.05f);
    sub_1B3F8((struct sub_1B3F8_s0 *)p0);
}
