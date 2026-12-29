/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with no tests: it writes two fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_626388`
 * Address  : 0x00626388
 * Extent   : 0x00626388 .. 0x006263AC (36 bytes, 9 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 36 bytes at
 *            0x00626388 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_626388.cpp
 *     disc: match: 36 bytes at 0x626388
 *
 * What the code does
 * ------------------
 * It writes two fields.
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
 * * The level.  Only `-O1` gives these bytes: the same source at `-O2`
 *   fails (docs/COMPILER.md, the optimisation level is a property of the
 *   file).
 * * The record.  `struct sub_626388_ivec4` is 16 bytes aligned on 16 that
 *   the code copies whole: the compiler moves such a record in two
 *   registers that follow each other, two `ld` and then two `std`, as the
 *   disc does, where two doublewords copied apart take any two registers
 *   (docs/COMPILER.md, a record copied whole).  Its fields are not known:
 *   four `unsigned int` are written, and fields of four bytes or fewer
 *   give the same bytes.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_626388_s0`, `struct sub_626388_s1` stand for what a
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
 * * The name.  `sub_626388` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_626388_ivec4 {
    unsigned int x;
    unsigned int y;
    unsigned int z;
    unsigned int w;
} __attribute__((aligned(16)));

struct sub_626388_s0;
struct sub_626388_s1;
struct sub_626388_s0 {
    char pad_0[0x10];
    struct sub_626388_ivec4 f_10;
    struct sub_626388_ivec4 f_20;
};
struct sub_626388_s1 {
    char pad_0[0x10];
    struct sub_626388_ivec4 f_10;
    struct sub_626388_ivec4 f_20;
};

extern "C" void sub_626388(struct sub_626388_s0 *p0, struct sub_626388_s1 *p1)
{
    struct sub_626388_ivec4 v0 = p1->f_20;
    struct sub_626388_ivec4 v1 = p1->f_10;
    p0->f_20 = v0;
    p0->f_10 = v1;
}
