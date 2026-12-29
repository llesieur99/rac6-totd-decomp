/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with no tests: it writes 19 fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5F5A88`
 * Address  : 0x005F5A88
 * Extent   : 0x005F5A88 .. 0x005F5AE4 (92 bytes, 23 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 92 bytes at
 *            0x005F5A88 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5F5A88.cpp
 *     disc: match: 92 bytes at 0x5F5A88
 *
 * What the code does
 * ------------------
 * It writes 19 fields.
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
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_5F5A88_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_5F5A88` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_5F5A88_s0;
struct sub_5F5A88_s0 {
    unsigned int f_0;
    unsigned int f_4;
    unsigned int f_8;
    char pad_c[0x44];
    unsigned int f_50;
    unsigned char f_54;
    char pad_55[0x7];
    unsigned int f_5c;
    unsigned int f_60;
    unsigned int f_64;
    unsigned int f_68;
    unsigned int f_6c;
    unsigned int f_70;
    unsigned int f_74;
    unsigned short f_78;
    unsigned char f_7a;
    unsigned char f_7b;
    unsigned char f_7c;
    unsigned char f_7d;
    unsigned char f_7e;
    unsigned char f_7f;
};

extern "C" void sub_5F5A88(struct sub_5F5A88_s0 *p0, unsigned int p1)
{
    p0->f_0 = 0;
    p0->f_4 = p1;
    p0->f_8 = -1;
    p0->f_50 = -1;
    p0->f_54 = 0;
    p0->f_5c = 0;
    p0->f_60 = 0;
    p0->f_64 = 0;
    p0->f_68 = 0;
    p0->f_6c = -1;
    p0->f_70 = 0;
    p0->f_74 = 0;
    p0->f_78 = -1;
    p0->f_7a = -1;
    p0->f_7b = 0;
    p0->f_7c = 0;
    p0->f_7d = 0;
    p0->f_7e = 0;
    p0->f_7f = 0;
}
