/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter: it writes four fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006F492C
 * Extent   : 0x006F492C .. 0x006F494C (32 bytes, 8 instructions)
 * Package  : NPUA80965 v01.00, at 0x0071FF9C .. 0x0071FFBC
 *            (the second build; the same source matches there too)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on both builds**.  The 32 bytes at 0x006F492C
 *            on the disc and at 0x0071FF9C in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of each build:
 *
 *     python tools/verify_bodies.py --tsv gate.tsv sub_6F492C.c
 *     disc: match: 32 bytes at 0x6F492C
 *     package: match: 32 bytes at 0x71FF9C
 *
 * What the code does
 * ------------------
 * It writes its first floating point argument into the float field at 0x0
 * of an object; it writes its third floating point argument into the
 * float field at 0x4 of an object; it writes its second floating point
 * argument into the float field at 0x8 of an object; it writes its sixth
 * argument into the 32-bit field at 0xC of an object.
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
 * * The name.  `sub_6F492C` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

void sub_6F492C(int p0, int p1, float f0, float f1, float f2, unsigned int p5)
{
    *(float *)(((p1 << 4) + p0)) = f0;
    *(float *)(((p1 << 4) + p0) + 0x8) = f1;
    *(float *)(((p1 << 4) + p0) + 0x4) = f2;
    *(unsigned int *)(((p1 << 4) + p0) + 0xC) = p5;
}
