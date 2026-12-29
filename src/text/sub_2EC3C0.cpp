/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with one test: it writes two fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_2EC3C0`
 * Address  : 0x002EC3C0
 * Extent   : 0x002EC3C0 .. 0x002EC420 (96 bytes, 24 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 96 bytes at
 *            0x002EC3C0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_2EC3C0.cpp
 *     disc: match: 96 bytes at 0x2EC3C0
 *
 * What the code does
 * ------------------
 * It tests `p0->f_20 != 0`: when it holds, it writes one field; otherwise
 * it writes one field.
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
 * * The flag.  `-frename-registers` is the file's: the leaf's values sit
 *   in the registers the renaming pass gives them, and the same source
 *   without the flag fails (docs/COMPILER.md, the link register).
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
 *   `struct sub_2EC3C0_s0`, `struct sub_2EC3C0_s1`,
 *   `struct sub_2EC3C0_s2`, `struct sub_2EC3C0_s3`,
 *   `struct sub_2EC3C0_s4`, `struct sub_2EC3C0_s5`,
 *   `struct sub_2EC3C0_s6` stand for what a pointer points to: only the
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
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_2EC3C0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_2EC3C0_s0;
struct sub_2EC3C0_s1;
struct sub_2EC3C0_s2;
struct sub_2EC3C0_s3;
struct sub_2EC3C0_s4;
struct sub_2EC3C0_s5;
struct sub_2EC3C0_s6;
struct sub_2EC3C0_s0 {
    unsigned char f_0;
};
struct sub_2EC3C0_s1 {
    unsigned char f_0;
};
struct sub_2EC3C0_s2 {
    char pad_0[0x6C];
    struct sub_2EC3C0_s0 *f_6c;
};
struct sub_2EC3C0_s3 {
    char pad_0[0x6C];
    struct sub_2EC3C0_s1 *f_6c;
};
struct sub_2EC3C0_s4 {
    char pad_0[0x54];
    struct sub_2EC3C0_s2 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_2EC3C0_s5 {
    char pad_0[0x54];
    struct sub_2EC3C0_s3 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_2EC3C0_s6 {
    char pad_0[0x14];
    struct sub_2EC3C0_s5 *f_14;
    char pad_18[0x8];
    unsigned int f_20;
};

extern "C" void sub_2EC3C0(struct sub_2EC3C0_s6 *p0)
{
    if (p0->f_20 != 0) {
        struct sub_2EC3C0_s4 *v0 = (struct sub_2EC3C0_s4 *)p0->f_14;
        struct sub_2EC3C0_s2 *v1 = v0->f_54;
        struct sub_2EC3C0_s0 *v2 = v1->f_6c;
        v0->f_118 = (v0->f_118 | ((unsigned long long)1 << v2->f_0));
    } else {
        struct sub_2EC3C0_s5 *v3 = p0->f_14;
        struct sub_2EC3C0_s3 *v4 = v3->f_54;
        struct sub_2EC3C0_s1 *v5 = v4->f_6c;
        v3->f_118 = (v3->f_118 & (~((unsigned long long)1 << v5->f_0)));
    }
}
