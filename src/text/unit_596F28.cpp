/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_596F28`
 * Address  : 0x00596F28
 * Extent   : 0x00596F28 .. 0x00596FDC (180 bytes, 45 instructions)
 * Global   : `g_100AFD18`, at 0x100AFD18 (disc)
 * Global   : `g_1064F648`, at 0x1064F648 (disc)
 * TOC      : 0x0089FF20 (disc)
 * Slots    : 0x008A7DD0, 0x008A7DD4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_596F28.cpp
 *
 * The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct sub_596F28_s0;

struct sub_596F28_s1;

struct sub_596F28_s10;

struct sub_596F28_s11;

struct sub_596F28_s12;

struct sub_596F28_s13;

struct sub_596F28_s14;

struct sub_596F28_s15;

struct sub_596F28_s16;

struct sub_596F28_s17;

struct sub_596F28_s2;

struct sub_596F28_s3;

struct sub_596F28_s4;

struct sub_596F28_s5;

struct sub_596F28_s6;

struct sub_596F28_s7;

struct sub_596F28_s8;

struct sub_596F28_s9;

struct sub_596F28_s0 {
    char pad_0[0xc0];
    unsigned int f_c0;
};

struct sub_596F28_s1 {
    struct sub_596F28_s9 *f_0;
};

struct sub_596F28_s10 {
    unsigned int f_0;
};

struct sub_596F28_s11 {
    char pad_0[0xc];
    unsigned int f_c;
};

struct sub_596F28_s12 {
    char pad_0[0x4];
    unsigned int f_4;
};

struct sub_596F28_s13 {
    char pad_0[0x8];
    unsigned int f_8;
};

struct sub_596F28_s14 {
    char pad_0[0xc];
    unsigned int f_c;
};

struct sub_596F28_s15 {
    char pad_0[0x10];
    unsigned int f_10;
};

struct sub_596F28_s16 {
    char pad_0[0x14];
    unsigned int f_14;
};

struct sub_596F28_s17 {
    char pad_0[0x18];
    unsigned int f_18;
};

struct sub_596F28_s2 {
    char pad_0[0x8];
    struct sub_596F28_s10 *f_8;
    char pad_c[0x54];
    struct sub_596F28_s11 *f_60;
};

struct sub_596F28_s3 {
    char pad_0[0x8];
    struct sub_596F28_s12 *f_8;
};

struct sub_596F28_s4 {
    char pad_0[0x8];
    struct sub_596F28_s13 *f_8;
};

struct sub_596F28_s5 {
    char pad_0[0x8];
    struct sub_596F28_s14 *f_8;
};

struct sub_596F28_s6 {
    char pad_0[0x8];
    struct sub_596F28_s15 *f_8;
};

struct sub_596F28_s7 {
    char pad_0[0x8];
    struct sub_596F28_s16 *f_8;
};

struct sub_596F28_s8 {
    char pad_0[0x8];
    struct sub_596F28_s17 *f_8;
};

struct sub_596F28_s9 {
    char pad_0[0x8];
    char *f_8;
};

extern struct sub_596F28_s0 g_100AFD18[];

extern struct sub_596F28_s1 g_1064F648[];

extern "C" void sub_596F28(int p0)
{
    unsigned int v0 = g_100AFD18->f_c0;
    struct sub_596F28_s2 *v1 = (struct sub_596F28_s2 *)g_1064F648->f_0;
    struct sub_596F28_s11 *v2 = v1->f_60;
    if (v0 != p0) {
        struct sub_596F28_s10 *v3 = v1->f_8;
        unsigned int v4 = v2->f_c;
        unsigned int v5 = *(unsigned int const *)(((p0 << 5) + v4) + 0x0);
        v3->f_0 = v5;
        struct sub_596F28_s3 *v6 = (struct sub_596F28_s3 *)g_1064F648->f_0;
        unsigned int v7 = *(unsigned int const *)(((p0 << 5) + v4) + 0x4);
        struct sub_596F28_s12 *v8 = v6->f_8;
        v8->f_4 = v7;
        struct sub_596F28_s4 *v9 = (struct sub_596F28_s4 *)g_1064F648->f_0;
        unsigned int v10 = *(unsigned int const *)(((p0 << 5) + v4) + 0x8);
        struct sub_596F28_s13 *v11 = v9->f_8;
        v11->f_8 = v10;
        struct sub_596F28_s5 *v12 = (struct sub_596F28_s5 *)g_1064F648->f_0;
        unsigned int v13 = *(unsigned int const *)(((p0 << 5) + v4) + 0xc);
        struct sub_596F28_s14 *v14 = v12->f_8;
        v14->f_c = v13;
        struct sub_596F28_s6 *v15 = (struct sub_596F28_s6 *)g_1064F648->f_0;
        unsigned int v16 = *(unsigned int const *)(((p0 << 5) + v4) + 0x10);
        struct sub_596F28_s15 *v17 = v15->f_8;
        v17->f_10 = v16;
        struct sub_596F28_s7 *v18 = (struct sub_596F28_s7 *)g_1064F648->f_0;
        unsigned int v19 = *(unsigned int const *)(((p0 << 5) + v4) + 0x14);
        struct sub_596F28_s16 *v20 = v18->f_8;
        v20->f_14 = v19;
        struct sub_596F28_s8 *v21 = (struct sub_596F28_s8 *)g_1064F648->f_0;
        unsigned int v22 = *(unsigned int const *)(((p0 << 5) + v4) + 0x18);
        struct sub_596F28_s17 *v23 = v21->f_8;
        v23->f_18 = v22;
        struct sub_596F28_s9 *v24 = g_1064F648->f_0;
        char *v25 = v24->f_8;
        v24->f_8 = (v25 + 0x1c);
        g_100AFD18->f_c0 = p0;
    }
}
