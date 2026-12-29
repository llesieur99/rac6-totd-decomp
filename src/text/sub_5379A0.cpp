/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with no tests: it writes 35 fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5379A0`
 * Address  : 0x005379A0
 * Extent   : 0x005379A0 .. 0x00537BA4 (516 bytes, 129 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 516 bytes at
 *            0x005379A0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5379A0.cpp
 *     disc: match: 516 bytes at 0x5379A0
 *
 * What the code does
 * ------------------
 * It writes 35 fields.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends with the last of
 * its blocks, after the code of every test, and every byte of it is
 * compared.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The language.  The file is C++, as the game's own files are where
 *   this function lies: classes and their destructors are found all
 *   around it, and the source names the executable keeps end in `.cpp`.
 *   The code does not show it: the same statements in C give the same
 *   bytes (docs/COMPILER.md, the language of the game's files).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime, and `-ffunction-sections` places the function; neither is
 *   measured on the code.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_5379A0_s0`, `struct sub_5379A0_s1`,
 *   `struct sub_5379A0_s10`, `struct sub_5379A0_s11`,
 *   `struct sub_5379A0_s12`, `struct sub_5379A0_s13`,
 *   `struct sub_5379A0_s14`, `struct sub_5379A0_s15`,
 *   `struct sub_5379A0_s16`, `struct sub_5379A0_s17`,
 *   `struct sub_5379A0_s18`, `struct sub_5379A0_s19`,
 *   `struct sub_5379A0_s2`, `struct sub_5379A0_s20`,
 *   `struct sub_5379A0_s21`, `struct sub_5379A0_s22`,
 *   `struct sub_5379A0_s23`, `struct sub_5379A0_s24`,
 *   `struct sub_5379A0_s3`, `struct sub_5379A0_s4`,
 *   `struct sub_5379A0_s5`, `struct sub_5379A0_s6`,
 *   `struct sub_5379A0_s7`, `struct sub_5379A0_s8`,
 *   `struct sub_5379A0_s9` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_5379A0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_5379A0_s0;
struct sub_5379A0_s1;
struct sub_5379A0_s10;
struct sub_5379A0_s11;
struct sub_5379A0_s12;
struct sub_5379A0_s13;
struct sub_5379A0_s14;
struct sub_5379A0_s15;
struct sub_5379A0_s16;
struct sub_5379A0_s17;
struct sub_5379A0_s18;
struct sub_5379A0_s19;
struct sub_5379A0_s2;
struct sub_5379A0_s20;
struct sub_5379A0_s21;
struct sub_5379A0_s22;
struct sub_5379A0_s23;
struct sub_5379A0_s24;
struct sub_5379A0_s3;
struct sub_5379A0_s4;
struct sub_5379A0_s5;
struct sub_5379A0_s6;
struct sub_5379A0_s7;
struct sub_5379A0_s8;
struct sub_5379A0_s9;
struct sub_5379A0_s0 {
    unsigned int f_0;
};
struct sub_5379A0_s1 {
    unsigned int f_0;
};
struct sub_5379A0_s10 {
    unsigned int f_0;
};
struct sub_5379A0_s11 {
    char pad_0[0x4];
    unsigned int f_4;
};
struct sub_5379A0_s12 {
    char pad_0[0x4];
    unsigned int f_4;
};
struct sub_5379A0_s13 {
    char pad_0[0x4];
    unsigned int f_4;
};
struct sub_5379A0_s14 {
    char pad_0[0x4];
    unsigned int f_4;
};
struct sub_5379A0_s15 {
    char pad_0[0x4];
    unsigned int f_4;
};
struct sub_5379A0_s16 {
    char pad_0[0x4];
    unsigned int f_4;
};
struct sub_5379A0_s17 {
    char pad_0[0x8];
    unsigned int f_8;
};
struct sub_5379A0_s18 {
    char pad_0[0xC];
    unsigned int f_c;
};
struct sub_5379A0_s19 {
    char pad_0[0x4];
    unsigned int f_4;
};
struct sub_5379A0_s2 {
    unsigned int f_0;
};
struct sub_5379A0_s20 {
    char pad_0[0x4];
    unsigned int f_4;
};
struct sub_5379A0_s21 {
    char pad_0[0x4];
    unsigned int f_4;
};
struct sub_5379A0_s22 {
    char pad_0[0x4];
    unsigned int f_4;
};
struct sub_5379A0_s23 {
    char pad_0[0x4];
    unsigned int f_4;
};
struct sub_5379A0_s24 {
    char pad_0[0x8];
    char *f_8;
};
struct sub_5379A0_s3 {
    unsigned int f_0;
};
struct sub_5379A0_s4 {
    unsigned int f_0;
};
struct sub_5379A0_s5 {
    unsigned int f_0;
};
struct sub_5379A0_s6 {
    unsigned int f_0;
};
struct sub_5379A0_s7 {
    unsigned int f_0;
};
struct sub_5379A0_s8 {
    unsigned int f_0;
};
struct sub_5379A0_s9 {
    unsigned int f_0;
};

extern "C" void sub_5379A0(struct sub_5379A0_s24 *p0)
{
    struct sub_5379A0_s10 *v0 = (struct sub_5379A0_s10 *)p0->f_8;
    v0->f_0 = 0x41FCC;
    struct sub_5379A0_s11 *v1 = (struct sub_5379A0_s11 *)p0->f_8;
    v1->f_4 = 0x6F;
    char *v2 = p0->f_8;
    struct sub_5379A0_s0 *q0 = (struct sub_5379A0_s0 *)(v2 + 0x8);
    p0->f_8 = (char *)q0;
    q0->f_0 = 0x41438;
    struct sub_5379A0_s12 *v3 = (struct sub_5379A0_s12 *)p0->f_8;
    v3->f_4 = 3;
    char *v4 = p0->f_8;
    struct sub_5379A0_s1 *q1 = (struct sub_5379A0_s1 *)(v4 + 0x8);
    p0->f_8 = (char *)q1;
    q1->f_0 = 0x401A8;
    struct sub_5379A0_s13 *v5 = (struct sub_5379A0_s13 *)p0->f_8;
    v5->f_4 = -0x112FFFF;
    char *v6 = p0->f_8;
    struct sub_5379A0_s2 *q2 = (struct sub_5379A0_s2 *)(v6 + 0x8);
    p0->f_8 = (char *)q2;
    q2->f_0 = 0x41450;
    struct sub_5379A0_s14 *v7 = (struct sub_5379A0_s14 *)p0->f_8;
    v7->f_4 = 0x80004;
    char *v8 = p0->f_8;
    struct sub_5379A0_s3 *q3 = (struct sub_5379A0_s3 *)(v8 + 0x8);
    p0->f_8 = (char *)q3;
    q3->f_0 = 0x40220;
    struct sub_5379A0_s15 *v9 = (struct sub_5379A0_s15 *)p0->f_8;
    v9->f_4 = 1;
    char *v10 = p0->f_8;
    struct sub_5379A0_s4 *q4 = (struct sub_5379A0_s4 *)(v10 + 0x8);
    p0->f_8 = (char *)q4;
    q4->f_0 = 0x40324;
    struct sub_5379A0_s16 *v11 = (struct sub_5379A0_s16 *)p0->f_8;
    v11->f_4 = 0x1010101;
    struct sub_5379A0_s17 *v12 = (struct sub_5379A0_s17 *)p0->f_8;
    v12->f_8 = 0x40370;
    struct sub_5379A0_s18 *v13 = (struct sub_5379A0_s18 *)p0->f_8;
    v13->f_c = 0xFFF0;
    char *v14 = p0->f_8;
    struct sub_5379A0_s5 *q5 = (struct sub_5379A0_s5 *)(v14 + 0x10);
    p0->f_8 = (char *)q5;
    q5->f_0 = 0x41834;
    struct sub_5379A0_s19 *v15 = (struct sub_5379A0_s19 *)p0->f_8;
    v15->f_4 = 0x901;
    char *v16 = p0->f_8;
    struct sub_5379A0_s6 *q6 = (struct sub_5379A0_s6 *)(v16 + 0x8);
    p0->f_8 = (char *)q6;
    q6->f_0 = 0x417C8;
    struct sub_5379A0_s20 *v17 = (struct sub_5379A0_s20 *)p0->f_8;
    v17->f_4 = 1;
    char *v18 = p0->f_8;
    struct sub_5379A0_s7 *q7 = (struct sub_5379A0_s7 *)(v18 + 0x8);
    p0->f_8 = (char *)q7;
    q7->f_0 = 0x417C8;
    struct sub_5379A0_s21 *v19 = (struct sub_5379A0_s21 *)p0->f_8;
    v19->f_4 = 2;
    char *v20 = p0->f_8;
    struct sub_5379A0_s8 *q8 = (struct sub_5379A0_s8 *)(v20 + 0x8);
    p0->f_8 = (char *)q8;
    q8->f_0 = 0x417CC;
    struct sub_5379A0_s22 *v21 = (struct sub_5379A0_s22 *)p0->f_8;
    v21->f_4 = 1;
    char *v22 = p0->f_8;
    struct sub_5379A0_s9 *q9 = (struct sub_5379A0_s9 *)(v22 + 0x8);
    p0->f_8 = (char *)q9;
    q9->f_0 = 0x41804;
    struct sub_5379A0_s23 *v23 = (struct sub_5379A0_s23 *)p0->f_8;
    v23->f_4 = 1;
    char *v24 = p0->f_8;
    p0->f_8 = (v24 + 0x8);
}
