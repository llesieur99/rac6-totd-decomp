/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An accessor: it returns a value it reads or computes.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007ABC40
 * Extent   : 0x007ABC40 .. 0x007ABC50 (16 bytes, 4 instructions)
 * Package  : NPUA80965 v01.00, at 0x007D707C .. 0x007D708C
 *            (the second build; the same source matches there too)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on both builds**.  The 16 bytes at 0x007ABC40
 *            on the disc and at 0x007D707C in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of each build:
 *
 *     python tools/verify_bodies.py --tsv gate.tsv sub_7ABC40.c
 *     disc: match: 16 bytes at 0x7ABC40
 *     package: match: 16 bytes at 0x7D707C
 *
 * What the code does
 * ------------------
 * It returns the pointer at 0x4 of its first argument, advanced by 0x10.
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
 * * The name.  `sub_7ABC40` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

char *sub_7ABC40(char *p0)
{
    char *v0 = *(char *const *)(p0 + 0x4);
    char *q0 = v0 + 0x10;
    return q0;
}
