/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf: it writes one field and returns a value.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007EBEE8
 * Extent   : 0x007EBEE8 .. 0x007EBEF4 (12 bytes, 3 instructions)
 * Package  : NPUA80965 v01.00, at 0x00817320 .. 0x0081732C
 *            (the second build; the same source matches there too)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on both builds**.  The 12 bytes at 0x007EBEE8
 *            on the disc and at 0x00817320 in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of each build:
 *
 *     python tools/verify_bodies.py --tsv gate.tsv sub_7EBEE8.c
 *     disc: match: 12 bytes at 0x7EBEE8
 *     package: match: 12 bytes at 0x817320
 *
 * What the code does
 * ------------------
 * It writes its second argument into the 32-bit field at 0xB0 of the
 * object its first argument points to. It returns its second argument.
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
 * * The name.  `sub_7EBEE8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

unsigned int sub_7EBEE8(char *p0, unsigned int p1)
{
    *(unsigned int *)(p0 + 0xB0) = p1;
    return p1;
}
