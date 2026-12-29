/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An initialiser: it writes five fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_199C50`
 * Address  : 0x00199C50
 * Extent   : 0x00199C50 .. 0x00199CFC (172 bytes, 43 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 172 bytes at
 *            0x00199C50 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_199C50.cpp
 *     disc: match: 172 bytes at 0x199C50
 *
 * What the code does
 * ------------------
 * It writes five fields, at offsets from 0x118 to 0x118 of the object
 * pointed to by the pointer at 0x14 of its first argument.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends at the return,
 * and every byte of it is compared.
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
 *   `struct sub_199C50_s0`, `struct sub_199C50_s1`,
 *   `struct sub_199C50_s10`, `struct sub_199C50_s11`,
 *   `struct sub_199C50_s12`, `struct sub_199C50_s13`,
 *   `struct sub_199C50_s14`, `struct sub_199C50_s2`,
 *   `struct sub_199C50_s3`, `struct sub_199C50_s4`,
 *   `struct sub_199C50_s5`, `struct sub_199C50_s6`,
 *   `struct sub_199C50_s7`, `struct sub_199C50_s8`,
 *   `struct sub_199C50_s9` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_199C50` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_199C50_s0;
struct sub_199C50_s1;
struct sub_199C50_s10;
struct sub_199C50_s11;
struct sub_199C50_s12;
struct sub_199C50_s13;
struct sub_199C50_s14;
struct sub_199C50_s2;
struct sub_199C50_s3;
struct sub_199C50_s4;
struct sub_199C50_s5;
struct sub_199C50_s6;
struct sub_199C50_s7;
struct sub_199C50_s8;
struct sub_199C50_s9;
struct sub_199C50_s0 {
    unsigned char f_0;
};
struct sub_199C50_s1 {
    char pad_0[0x1];
    unsigned char f_1;
};
struct sub_199C50_s10 {
    char pad_0[0x54];
    struct sub_199C50_s5 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_199C50_s11 {
    char pad_0[0x54];
    struct sub_199C50_s6 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_199C50_s12 {
    char pad_0[0x54];
    struct sub_199C50_s7 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_199C50_s13 {
    char pad_0[0x54];
    struct sub_199C50_s8 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_199C50_s14 {
    char pad_0[0x14];
    struct sub_199C50_s13 *f_14;
};
struct sub_199C50_s2 {
    char pad_0[0x2];
    unsigned char f_2;
};
struct sub_199C50_s3 {
    char pad_0[0x3];
    unsigned char f_3;
};
struct sub_199C50_s4 {
    char pad_0[0x68];
    unsigned int f_68;
};
struct sub_199C50_s5 {
    char pad_0[0x6C];
    struct sub_199C50_s0 *f_6c;
};
struct sub_199C50_s6 {
    char pad_0[0x6C];
    struct sub_199C50_s1 *f_6c;
};
struct sub_199C50_s7 {
    char pad_0[0x6C];
    struct sub_199C50_s2 *f_6c;
};
struct sub_199C50_s8 {
    char pad_0[0x6C];
    struct sub_199C50_s3 *f_6c;
};
struct sub_199C50_s9 {
    char pad_0[0x54];
    struct sub_199C50_s4 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};

extern "C" void sub_199C50(struct sub_199C50_s14 *p0)
{
    struct sub_199C50_s9 *v0 = (struct sub_199C50_s9 *)p0->f_14;
    struct sub_199C50_s4 *v1 = v0->f_54;
    v0->f_118 =
        (v0->f_118
                & (~((unsigned long long)(((unsigned long long)1 << v1->f_68)
                        - 1) << 1)));
    struct sub_199C50_s10 *v2 = (struct sub_199C50_s10 *)p0->f_14;
    struct sub_199C50_s5 *v3 = v2->f_54;
    struct sub_199C50_s0 *v4 = v3->f_6c;
    v2->f_118 = (v2->f_118 | ((unsigned long long)1 << v4->f_0));
    struct sub_199C50_s11 *v5 = (struct sub_199C50_s11 *)p0->f_14;
    struct sub_199C50_s6 *v6 = v5->f_54;
    struct sub_199C50_s1 *v7 = v6->f_6c;
    v5->f_118 = (v5->f_118 | ((unsigned long long)1 << v7->f_1));
    struct sub_199C50_s12 *v8 = (struct sub_199C50_s12 *)p0->f_14;
    struct sub_199C50_s7 *v9 = v8->f_54;
    struct sub_199C50_s2 *v10 = v9->f_6c;
    v8->f_118 = (v8->f_118 | ((unsigned long long)1 << v10->f_2));
    struct sub_199C50_s13 *v11 = p0->f_14;
    struct sub_199C50_s8 *v12 = v11->f_54;
    struct sub_199C50_s3 *v13 = v12->f_6c;
    v11->f_118 = (v11->f_118 | ((unsigned long long)1 << v13->f_3));
}
