/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with one test: it writes four fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5A1810`
 * Address  : 0x005A1810
 * Extent   : 0x005A1810 .. 0x005A1874 (100 bytes, 25 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A7E64, 0x008A7F34 (disc),
 *            the slots of the two TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 100 bytes at
 *            0x005A1810 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entries
 * at their slots and the TOC base at the disc's; the code is compared
 * with the disc's bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5A1810.cpp
 *     disc: match: 100 bytes at 0x5A1810, and its TOC entries at 0x8A7E64,
 *       0x8A7F34
 *
 * What the code does
 * ------------------
 * It tests a condition: when it holds, it writes four fields.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends with the last of
 * its blocks, after the code of every test, and every byte of it is
 * compared.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, the first time with
 * `lfs f13,-0x7FF8(r2)`; they do not follow each other.  The compiler
 * writes a file's entries in the order of their first use, so other
 * functions of the game's file read the entries between them first.  The
 * base is the module descriptor's for this function - one of the disc's
 * three - and the gate checks it; each slot is the base plus a
 * displacement of the code, the `Slots` line.  The gate compiles the file
 * to the compiler's assembly, gives each entry (`.tc32`) a section of its
 * own, and links each at the slot of the `Slots` line that holds its
 * value on the disc, one slot each; the SDK's linker computes the
 * displacements from the base, which it takes 0x8000 past the start of
 * the output's `.got`.  The bytes of the entries are compared too: an
 * entry that holds a constant is the constant itself, so the literal of
 * the source is checked bit for bit.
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
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_5A1810_s0`, `struct sub_5A1810_s1`,
 *   `struct sub_5A1810_s2` stand for what a pointer points to: only the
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
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_5A1810` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_5A1810_s0;
struct sub_5A1810_s1;
struct sub_5A1810_s2;
struct sub_5A1810_s0 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_5A1810_s1 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_5A1810_s2 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};

extern "C" void sub_5A1810(struct sub_5A1810_s0 *p0,
                           struct sub_5A1810_s1 *p1,
                           struct sub_5A1810_s2 *p2)
{
    if (((p2->f_8 * p1->f_8)
            + ((p2->f_0 * p1->f_0) + (p2->f_4 * p1->f_4))) < 0.0f) {
        p0->f_c =
            (((((p2->f_8 * p1->f_8)
                    + ((p2->f_0 * p1->f_0) + (p2->f_4 * p1->f_4))) * -2.0f)
                            * p2->f_c) + p1->f_c);
        p0->f_0 =
            ((p2->f_0
                    * (((p2->f_8 * p1->f_8)
                            + ((p2->f_0 * p1->f_0) + (p2->f_4 * p1->f_4)))
                                    * -2.0f)) + p1->f_0);
        p0->f_4 =
            ((p2->f_4
                    * (((p2->f_8 * p1->f_8)
                            + ((p2->f_0 * p1->f_0) + (p2->f_4 * p1->f_4)))
                                    * -2.0f)) + p1->f_4);
        p0->f_8 =
            ((p2->f_8
                    * (((p2->f_8 * p1->f_8)
                            + ((p2->f_0 * p1->f_0) + (p2->f_4 * p1->f_4)))
                                    * -2.0f)) + p1->f_8);
    }
}
