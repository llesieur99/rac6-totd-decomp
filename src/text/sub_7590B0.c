/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter: it writes three fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007590B0
 * Extent   : 0x007590B0 .. 0x007590CC (28 bytes, 7 instructions)
 * Package  : NPUA80965 v01.00, at 0x007844EC .. 0x00784508
 *            (the second build; the same source matches there too)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on both builds**.  The 28 bytes at 0x007590B0
 *            on the disc and at 0x007844EC in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of each build:
 *
 *     python tools/verify_bodies.py --tsv gate.tsv sub_7590B0.c
 *     disc: match: 28 bytes at 0x7590B0
 *     package: match: 28 bytes at 0x7844EC
 *
 * What the code does
 * ------------------
 * It copies the float field at 0x0 of its second argument to the float
 * field at 0x30 of the object its first argument points to; it copies the
 * float field at 0x4 of its second argument to the float field at 0x34 of
 * the object its first argument points to; it copies the float field at
 * 0x8 of its second argument to the float field at 0x38 of the object its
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
 * * The name.  `sub_7590B0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

void sub_7590B0(char *p0, char *p1)
{
    *(float *)(p0 + 0x30) = *(const float *)p1;
    *(float *)(p0 + 0x34) = *(const float *)(p1 + 0x4);
    *(float *)(p0 + 0x38) = *(const float *)(p1 + 0x8);
}
