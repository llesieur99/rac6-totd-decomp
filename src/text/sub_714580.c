/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An initialiser: it writes six fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00714580
 * Extent   : 0x00714580 .. 0x007145A4 (36 bytes, 9 instructions)
 * Package  : NPUA80965 v01.00, at 0x0073FBF0 .. 0x0073FC14
 *            (the second build; the same source matches there too)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on both builds**.  The 36 bytes at 0x00714580
 *            on the disc and at 0x0073FBF0 in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of each build:
 *
 *     python tools/verify_bodies.py --tsv gate.tsv sub_714580.c
 *     disc: match: 36 bytes at 0x714580
 *     package: match: 36 bytes at 0x73FBF0
 *
 * What the code does
 * ------------------
 * It writes six fields, at offsets from 0x10 to 0x29 of the object its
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
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_714580` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

void sub_714580(char *p0)
{
    *(unsigned char *)(p0 + 0x29) = 1;
    *(unsigned int *)(p0 + 0x10) = 0;
    *(unsigned int *)(p0 + 0x14) = 0;
    *(unsigned int *)(p0 + 0x18) = 0;
    *(unsigned int *)(p0 + 0x1C) = 0;
    *(unsigned char *)(p0 + 0x20) = 0;
}
