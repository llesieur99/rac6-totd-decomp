/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An initialiser: it writes eight fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007E53C0
 * Extent   : 0x007E53C0 .. 0x007E53F0 (48 bytes, 12 instructions)
 * Package  : NPUA80965 v01.00, at 0x008107F8 .. 0x00810828
 *            (the second build; the same source matches there too)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on both builds**.  The 48 bytes at 0x007E53C0
 *            on the disc and at 0x008107F8 in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of each build:
 *
 *     python tools/verify_bodies.py --tsv gate.tsv sub_7E53C0.c
 *     disc: match: 48 bytes at 0x7E53C0
 *     package: match: 48 bytes at 0x8107F8
 *
 * What the code does
 * ------------------
 * It writes eight fields, at offsets from 0x10 to 0x1E of the object
 * pointed to by the pointer at 0x4 of its first argument.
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
 * * The name.  `sub_7E53C0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

void sub_7E53C0(char *p0)
{
    char *v0 = *(char *const *)(p0 + 0x4);
    *(unsigned short *)(v0 + 0x10) = *(const unsigned int *)(p0 + 0x24);
    *(unsigned short *)(v0 + 0x14) = -1;
    *(unsigned short *)(v0 + 0x16) = -1;
    *(unsigned short *)(v0 + 0x18) = -1;
    *(unsigned short *)(v0 + 0x1A) = -1;
    *(unsigned short *)(v0 + 0x1C) = -1;
    *(unsigned short *)(v0 + 0x1E) = -1;
    *(unsigned short *)(v0 + 0x12) = *(const unsigned int *)(p0 + 0x24);
}
