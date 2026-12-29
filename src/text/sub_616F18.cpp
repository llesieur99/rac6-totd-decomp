/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An initialiser: it writes 32 fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_616F18`
 * Address  : 0x00616F18
 * Extent   : 0x00616F18 .. 0x00616FA0 (136 bytes, 34 instructions)
 * Package  : NPUA80965 v01.00, at 0x0063D040 .. 0x0063D0C8
 *            (the second build; the same source matches there too)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on both builds**.  The 136 bytes at 0x00616F18
 *            on the disc and at 0x0063D040 in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of each build:
 *
 *     python tools/verify_bodies.py --tsv gate.tsv sub_616F18.cpp
 *     disc: match: 136 bytes at 0x616F18
 *     package: match: 136 bytes at 0x63D040
 *
 * What the code does
 * ------------------
 * It writes 32 fields, at offsets from 0x0 to 0x1F of the object its
 * second argument points to.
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
 * * The name.  `sub_616F18` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" void sub_616F18(int p0, char *p1)
{
    *(unsigned char *)p1 = 0;
    *(unsigned char *)(p1 + 0x1) = 0;
    *(unsigned char *)(p1 + 0x2) = 0;
    *(unsigned char *)(p1 + 0x3) = 0;
    *(unsigned char *)(p1 + 0x4) = 0;
    *(unsigned char *)(p1 + 0x5) = 0;
    *(unsigned char *)(p1 + 0x6) = 0;
    *(unsigned char *)(p1 + 0x7) = 0;
    *(unsigned char *)(p1 + 0x8) = 0;
    *(unsigned char *)(p1 + 0x9) = 0;
    *(unsigned char *)(p1 + 0xA) = 0;
    *(unsigned char *)(p1 + 0xB) = 0;
    *(unsigned char *)(p1 + 0xC) = 0;
    *(unsigned char *)(p1 + 0xD) = 0;
    *(unsigned char *)(p1 + 0xE) = 0;
    *(unsigned char *)(p1 + 0xF) = 0;
    *(unsigned char *)(p1 + 0x10) = 0;
    *(unsigned char *)(p1 + 0x11) = 0;
    *(unsigned char *)(p1 + 0x12) = 0;
    *(unsigned char *)(p1 + 0x13) = 0;
    *(unsigned char *)(p1 + 0x14) = 0;
    *(unsigned char *)(p1 + 0x15) = 0;
    *(unsigned char *)(p1 + 0x16) = 0;
    *(unsigned char *)(p1 + 0x17) = 0;
    *(unsigned char *)(p1 + 0x18) = 0;
    *(unsigned char *)(p1 + 0x19) = 0;
    *(unsigned char *)(p1 + 0x1A) = 0;
    *(unsigned char *)(p1 + 0x1B) = 0;
    *(unsigned char *)(p1 + 0x1C) = 0;
    *(unsigned char *)(p1 + 0x1D) = 0;
    *(unsigned char *)(p1 + 0x1E) = 0;
    *(unsigned char *)(p1 + 0x1F) = 0;
}
