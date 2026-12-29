/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with three tests: it writes five fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_3A4AB0`
 * Address  : 0x003A4AB0
 * Extent   : 0x003A4AB0 .. 0x003A4BA8 (248 bytes, 62 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 248 bytes at
 *            0x003A4AB0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_3A4AB0.cpp
 *     disc: match: 248 bytes at 0x3A4AB0
 *
 * What the code does
 * ------------------
 * It tests `p1 != 0`: when it holds, it tests again; otherwise it tests
 * again. It returns an `int`.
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
 *   `struct sub_3A4AB0_s0`, `struct sub_3A4AB0_s1`,
 *   `struct sub_3A4AB0_s10`, `struct sub_3A4AB0_s11`,
 *   `struct sub_3A4AB0_s12`, `struct sub_3A4AB0_s13`,
 *   `struct sub_3A4AB0_s14`, `struct sub_3A4AB0_s15`,
 *   `struct sub_3A4AB0_s2`, `struct sub_3A4AB0_s3`,
 *   `struct sub_3A4AB0_s4`, `struct sub_3A4AB0_s5`,
 *   `struct sub_3A4AB0_s6`, `struct sub_3A4AB0_s7`,
 *   `struct sub_3A4AB0_s8`, `struct sub_3A4AB0_s9` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_3A4AB0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_3A4AB0_s0;
struct sub_3A4AB0_s1;
struct sub_3A4AB0_s10;
struct sub_3A4AB0_s11;
struct sub_3A4AB0_s12;
struct sub_3A4AB0_s13;
struct sub_3A4AB0_s14;
struct sub_3A4AB0_s15;
struct sub_3A4AB0_s2;
struct sub_3A4AB0_s3;
struct sub_3A4AB0_s4;
struct sub_3A4AB0_s5;
struct sub_3A4AB0_s6;
struct sub_3A4AB0_s7;
struct sub_3A4AB0_s8;
struct sub_3A4AB0_s9;
struct sub_3A4AB0_s0 {
    char pad_0[0x5];
    unsigned char f_5;
};
struct sub_3A4AB0_s1 {
    char pad_0[0x5];
    unsigned char f_5;
};
struct sub_3A4AB0_s10 {
    char pad_0[0x54];
    struct sub_3A4AB0_s5 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_3A4AB0_s11 {
    char pad_0[0x54];
    struct sub_3A4AB0_s6 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_3A4AB0_s12 {
    char pad_0[0x54];
    struct sub_3A4AB0_s7 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_3A4AB0_s13 {
    char pad_0[0x54];
    struct sub_3A4AB0_s8 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_3A4AB0_s14 {
    char pad_0[0x54];
    struct sub_3A4AB0_s9 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_3A4AB0_s15 {
    char pad_0[0x14];
    struct sub_3A4AB0_s14 *f_14;
};
struct sub_3A4AB0_s2 {
    char pad_0[0x3];
    unsigned char f_3;
};
struct sub_3A4AB0_s3 {
    char pad_0[0x5];
    unsigned char f_5;
};
struct sub_3A4AB0_s4 {
    char pad_0[0x3];
    unsigned char f_3;
};
struct sub_3A4AB0_s5 {
    char pad_0[0x68];
    unsigned int f_68;
    struct sub_3A4AB0_s0 *f_6c;
};
struct sub_3A4AB0_s6 {
    char pad_0[0x6C];
    struct sub_3A4AB0_s1 *f_6c;
};
struct sub_3A4AB0_s7 {
    char pad_0[0x6C];
    struct sub_3A4AB0_s2 *f_6c;
};
struct sub_3A4AB0_s8 {
    char pad_0[0x6C];
    struct sub_3A4AB0_s3 *f_6c;
};
struct sub_3A4AB0_s9 {
    char pad_0[0x6C];
    struct sub_3A4AB0_s4 *f_6c;
};

extern "C" int sub_3A4AB0(struct sub_3A4AB0_s15 *p0, int p1)
{
    if (p1 != 0) {
        struct sub_3A4AB0_s10 *v0 = (struct sub_3A4AB0_s10 *)p0->f_14;
        struct sub_3A4AB0_s5 *v1 = v0->f_54;
        struct sub_3A4AB0_s0 *v2 = v1->f_6c;
        if (((v0->f_118 >> v2->f_5) & 1) == 0) {
            v0->f_118 =
                (v0->f_118
                        & (~((unsigned long long)(((unsigned long long)1
                                << v1->f_68) - 1) << 1)));
            struct sub_3A4AB0_s11 *v3 = (struct sub_3A4AB0_s11 *)p0->f_14;
            struct sub_3A4AB0_s6 *v4 = v3->f_54;
            struct sub_3A4AB0_s1 *v5 = v4->f_6c;
            v3->f_118 = (v3->f_118 | ((unsigned long long)1 << v5->f_5));
            struct sub_3A4AB0_s12 *v6 = (struct sub_3A4AB0_s12 *)p0->f_14;
            struct sub_3A4AB0_s7 *v7 = v6->f_54;
            struct sub_3A4AB0_s2 *v8 = v7->f_6c;
            v6->f_118 = (v6->f_118 | ((unsigned long long)1 << v8->f_3));
            return 1;
        } else {
            return 0;
        }
    } else {
        struct sub_3A4AB0_s13 *v9 = (struct sub_3A4AB0_s13 *)p0->f_14;
        struct sub_3A4AB0_s8 *v10 = v9->f_54;
        struct sub_3A4AB0_s3 *v11 = v10->f_6c;
        if (((v9->f_118 >> v11->f_5) & 1) != 0) {
            v9->f_118 = (v9->f_118 & (~((unsigned long long)1 << v11->f_5)));
            struct sub_3A4AB0_s14 *v12 = p0->f_14;
            struct sub_3A4AB0_s9 *v13 = v12->f_54;
            struct sub_3A4AB0_s4 *v14 = v13->f_6c;
            v12->f_118 = (v12->f_118 & (~((unsigned long long)1 << v14->f_3)));
            return 1;
        } else {
            return 0;
        }
    }
}
