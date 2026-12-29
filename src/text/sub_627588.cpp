/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An initialiser: it writes 16 fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_627588`
 * Address  : 0x00627588
 * Extent   : 0x00627588 .. 0x00627624 (156 bytes, 39 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 156 bytes at
 *            0x00627588 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_627588.cpp
 *     disc: match: 156 bytes at 0x627588
 *
 * What the code does
 * ------------------
 * It writes 16 fields, at offsets from 0x0 to 0x3C of the member 0x480
 * bytes into its first argument.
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
 *   `struct sub_627588_s0`, `struct sub_627588_s1` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_627588` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_627588_s0;
struct sub_627588_s1;
struct sub_627588_s0 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
    float f_10;
    float f_14;
    float f_18;
    float f_1c;
    float f_20;
    float f_24;
    float f_28;
    float f_2c;
    float f_30;
    float f_34;
    float f_38;
    float f_3c;
};
struct sub_627588_s1 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
    float f_10;
    float f_14;
    float f_18;
    float f_1c;
    float f_20;
    float f_24;
    float f_28;
    float f_2c;
    float f_30;
    float f_34;
    float f_38;
    float f_3c;
};

extern "C" void sub_627588(char *p0, struct sub_627588_s1 *p1)
{
    float t1 = p1->f_4;
    float t2 = p1->f_8;
    float t3 = p1->f_c;
    float t4 = p1->f_10;
    float t5 = p1->f_14;
    float t6 = p1->f_18;
    float t7 = p1->f_1c;
    float t8 = p1->f_20;
    float t9 = p1->f_24;
    float t10 = p1->f_28;
    float t11 = p1->f_2c;
    float t12 = p1->f_30;
    float t13 = p1->f_34;
    float t14 = p1->f_38;
    float t15 = p1->f_3c;
    struct sub_627588_s0 *q0 = (struct sub_627588_s0 *)(0x480 + p0);
    q0->f_0 = p1->f_0;
    q0->f_4 = t1;
    q0->f_8 = t2;
    q0->f_c = t3;
    q0->f_10 = t4;
    q0->f_14 = t5;
    q0->f_18 = t6;
    q0->f_1c = t7;
    q0->f_20 = t8;
    q0->f_24 = t9;
    q0->f_28 = t10;
    q0->f_2c = t11;
    q0->f_30 = t12;
    q0->f_34 = t13;
    q0->f_38 = t14;
    q0->f_3c = t15;
}
