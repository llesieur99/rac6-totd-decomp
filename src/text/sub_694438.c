/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter: it writes four fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00694438
 * Extent   : 0x00694438 .. 0x0069447C (68 bytes, 17 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 68 bytes at
 *            0x00694438 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_694438.c
 *     disc: match: 68 bytes at 0x694438
 *
 * What the code does
 * ------------------
 * It writes a value computed from its second argument and its fourth
 * argument into the 16-bit field at 0x10 of the object its first argument
 * points to; it writes a value computed from its third argument and its
 * fifth argument into the 16-bit field at 0x12 of the object its first
 * argument points to; it writes a value computed from its fourth argument
 * into the 16-bit field at 0x14 of the object its first argument points
 * to; it writes a value computed from its fifth argument into the 16-bit
 * field at 0x16 of the object its first argument points to.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends at the return,
 * and every byte of it is compared.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the leaf's values sit
 *   in the registers the renaming pass gives them, and the same source
 *   without the flag fails (docs/COMPILER.md, the link register).
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_694438` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

void sub_694438(char *p0, int p1, int p2, int p3, int p4)
{
    *(unsigned short *)(p0 + 0x10) = ((p1 << 2) - ((short)(p3 << 6) / 2));
    *(unsigned short *)(p0 + 0x14) = (p3 << 6);
    *(unsigned short *)(p0 + 0x16) = (p4 << 5);
    *(unsigned short *)(p0 + 0x12) = ((p2 << 2) - ((short)(p4 << 5) / 2));
}
