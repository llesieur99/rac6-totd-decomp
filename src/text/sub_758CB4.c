/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An initialiser: it writes 16 fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00758CB4
 * Extent   : 0x00758CB4 .. 0x00758CFC (72 bytes, 18 instructions)
 * Package  : NPUA80965 v01.00, at 0x007840F0 .. 0x00784138
 *            (the second build; the same source matches there too)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on both builds**.  The 72 bytes at 0x00758CB4
 *            on the disc and at 0x007840F0 in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of each build:
 *
 *     python tools/verify_bodies.py --tsv gate.tsv sub_758CB4.c
 *     disc: match: 72 bytes at 0x758CB4
 *     package: match: 72 bytes at 0x7840F0
 *
 * What the code does
 * ------------------
 * It writes 16 fields, at offsets from 0x0 to 0x3C of the object its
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
 * * The name.  `sub_758CB4` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

void sub_758CB4(char *p0)
{
    *(unsigned int *)p0 = 0;
    *(unsigned int *)(p0 + 0x4) = 0;
    *(unsigned int *)(p0 + 0x8) = 0;
    *(unsigned int *)(p0 + 0xC) = 0;
    *(unsigned int *)(p0 + 0x10) = 0;
    *(unsigned int *)(p0 + 0x14) = 0;
    *(unsigned int *)(p0 + 0x18) = 0;
    *(unsigned int *)(p0 + 0x1C) = 0;
    *(unsigned int *)(p0 + 0x20) = 0;
    *(unsigned int *)(p0 + 0x24) = 0;
    *(unsigned int *)(p0 + 0x28) = 0;
    *(unsigned int *)(p0 + 0x2C) = 0;
    *(unsigned int *)(p0 + 0x30) = 0;
    *(unsigned int *)(p0 + 0x34) = 0;
    *(unsigned int *)(p0 + 0x38) = 0;
    *(unsigned int *)(p0 + 0x3C) = 0;
}
