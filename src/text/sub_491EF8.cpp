/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with two tests: it writes 14 fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_491EF8`
 * Address  : 0x00491EF8
 * Extent   : 0x00491EF8 .. 0x00491F98 (160 bytes, 40 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 160 bytes at
 *            0x00491EF8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_491EF8.cpp
 *     disc: match: 160 bytes at 0x491EF8
 *
 * What the code does
 * ------------------
 * It tests `p0->f_80 != 0`: when it holds, it writes six fields, tests
 * again and sets the result to `1`; otherwise it sets the result to `0`.
 * It returns an `unsigned int`.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends with the last of
 * its blocks, after the code of every test, and every byte of it is
 * compared.  Its last 4 bytes are a `nop` the assembler writes, and the
 * disc has it before the next function: the compiler aligns on eight
 * bytes a label only a branch reaches (`.p2align 3`), the function's
 * section takes that alignment, and its size is rounded to it.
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
 *   `struct sub_491EF8_s0`, `struct sub_491EF8_s1`,
 *   `struct sub_491EF8_s2`, `struct sub_491EF8_s3`,
 *   `struct sub_491EF8_s4`, `struct sub_491EF8_s5`,
 *   `struct sub_491EF8_s6` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The result.  A variable holds the value each side gives, and one
 *   `return` hands it on: on the disc, the sides' values meet before the
 *   return.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_491EF8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_491EF8_s0;
struct sub_491EF8_s1;
struct sub_491EF8_s2;
struct sub_491EF8_s3;
struct sub_491EF8_s4;
struct sub_491EF8_s5;
struct sub_491EF8_s6;
struct sub_491EF8_s0 {
    char pad_0[0x8];
    unsigned int f_8;
};
struct sub_491EF8_s1 {
    int f_0;
};
struct sub_491EF8_s2 {
    char pad_0[0x4];
    unsigned int f_4;
};
struct sub_491EF8_s3 {
    char pad_0[0x50];
    int f_50;
};
struct sub_491EF8_s4 {
    char pad_0[0x28];
    unsigned int f_28;
};
struct sub_491EF8_s5 {
    char pad_0[0x80];
    struct sub_491EF8_s2 *f_80;
    struct sub_491EF8_s3 *f_84;
    struct sub_491EF8_s4 *f_88;
    unsigned int f_8c;
    char *f_90;
};
struct sub_491EF8_s6 {
    char pad_0[0x24];
    unsigned int f_24;
    unsigned int f_28;
    unsigned int f_2c;
    char pad_30[0x218];
    unsigned char f_248;
};

extern "C" unsigned int sub_491EF8(struct sub_491EF8_s5 *p0,
                                   struct sub_491EF8_s6 *p1)
{
    unsigned long long rv0;
    if (p0->f_80 != 0) {
        struct sub_491EF8_s4 *v0 = p0->f_88;
        if (0 == v0) {
            p0->f_88 = (struct sub_491EF8_s4 *)p1;
            p0->f_8c = (unsigned int)p1;
            p1->f_28 = (unsigned int)v0;
            p1->f_24 = (unsigned int)v0;
        } else {
            v0->f_28 = (unsigned int)p1;
            p1->f_28 = 0;
            p1->f_24 = (unsigned int)p0->f_88;
            p0->f_88 = (struct sub_491EF8_s4 *)p1;
        }
        struct sub_491EF8_s0 *v1 = (struct sub_491EF8_s0 *)p0->f_80;
        unsigned int t1 = v1->f_8;
        p1->f_2c = (unsigned int)p0;
        p1->f_248 = t1;
        struct sub_491EF8_s1 *v2 = (struct sub_491EF8_s1 *)p0->f_80;
        v2->f_0 = (int)p1;
        unsigned int t0 = ((struct sub_491EF8_s2 *)p0->f_80)->f_4;
        p0->f_90 = (p0->f_90 + 0x1);
        p0->f_80 = (struct sub_491EF8_s2 *)t0;
        struct sub_491EF8_s3 *v4 = p0->f_84;
        v4->f_50 = p0->f_8c;
        rv0 = 1;
    } else {
        rv0 = 0;
    }
    return (rv0 & 1);
}
