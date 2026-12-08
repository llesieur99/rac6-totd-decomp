/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf: it writes one field and returns a value.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006AB758
 * Extent   : 0x006AB758 .. 0x006AB76C (20 bytes, 5 instructions)
 * Package  : NPUA80965 v01.00, at 0x006D5110 .. 0x006D5124
 *            (the second build; the same source matches there too)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on both builds**.  The 20 bytes at 0x006AB758
 *            on the disc and at 0x006D5110 in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of each build:
 *
 *     python tools/verify_bodies.py --tsv gate.tsv sub_6AB758.c
 *     disc: match: 20 bytes at 0x6AB758
 *     package: match: 20 bytes at 0x6D5110
 *
 * What the code does
 * ------------------
 * It copies the 64-bit field at 0x0 of its second argument to the 64-bit
 * field at 0x0 of the object its third argument points to. It returns the
 * address 0x8 bytes into its second argument.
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
 * * The name.  `sub_6AB758` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

char *sub_6AB758(int p0, char *p1, char *p2)
{
    char *q0 = p1 + 0x8;
    *(unsigned long long *)p2 = *(const unsigned long long *)p1;
    return q0;
}
