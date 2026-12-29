/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An initialiser: it writes six fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_2187B0`
 * Address  : 0x002187B0
 * Extent   : 0x002187B0 .. 0x002187D0 (32 bytes, 8 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            places it at 0x23176C by its order, and the same source
 *            differs there (at +4 bytes): a match in the package is not
 *            claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 32 bytes at
 *            0x002187B0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_2187B0.cpp
 *     disc: match: 32 bytes at 0x2187B0
 *
 * What the code does
 * ------------------
 * It writes six fields, at offsets from 0x48 to 0x5C of the object its
 * first argument points to.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no link step either.  The start is in
 * the module descriptor; the extent ends at the return, and every byte of
 * it is compared.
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
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_2187B0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" void sub_2187B0(char *p0,
                           unsigned int p1,
                           unsigned int p2,
                           float f0,
                           float f1,
                           float f2)
{
    *(unsigned int *)(p0 + 0x48) = p2;
    *(unsigned int *)(p0 + 0x5C) = 1;
    *(unsigned int *)(p0 + 0x4C) = p1;
    *(float *)(p0 + 0x54) = f1;
    *(float *)(p0 + 0x58) = f2;
    *(float *)(p0 + 0x50) = f0;
}
