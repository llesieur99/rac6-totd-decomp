/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter: it writes three fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006C7770
 * Extent   : 0x006C7770 .. 0x006C7794 (36 bytes, 9 instructions)
 * Package  : NPUA80965 v01.00, at 0x006ECA48 .. 0x006ECA6C
 *            (the second build; the same source matches there too)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on both builds**.  The 36 bytes at 0x006C7770
 *            on the disc and at 0x006ECA48 in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of each build:
 *
 *     python tools/verify_bodies.py --tsv gate.tsv sub_6C7770.c
 *     disc: match: 36 bytes at 0x6C7770
 *     package: match: 36 bytes at 0x6ECA48
 *
 * What the code does
 * ------------------
 * It writes -4 into the 32-bit field at 0x0 of the object its first
 * argument points to; it copies the 32-bit field at 0x4 of its second
 * argument to the 32-bit field at 0xFC of the object pointed to by the
 * pointer at 0x0 of the object pointed to by the pointer at 0x10 of its
 * first argument; it writes 1 into the 32-bit field at 0x100 of the
 * object pointed to by the pointer at 0x0 of the object pointed to by the
 * pointer at 0x10 of its first argument.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no link step either.  The start is in
 * the module descriptor; the extent ends at the return, and every byte of
 * it is compared.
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
 * * The name.  `sub_6C7770` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

void sub_6C7770(char *p0, char *p1)
{
    char *v0 = *(char *const *)(p0 + 0x10);
    char *v1 = *(char *const *)v0;
    *(unsigned int *)(v1 + 0xFC) = *(const unsigned int *)(p1 + 0x4);
    *(unsigned int *)(v1 + 0x100) = 1;
    *(unsigned int *)p0 = -4;
}
