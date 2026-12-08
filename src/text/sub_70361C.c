/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0070361C
 * Extent   : 0x0070361C .. 0x00703650 (52 bytes, 13 instructions)
 * Package  : NPUA80965 v01.00, at 0x0072EC8C .. 0x0072ECC0
 *            (the second build; the same source matches there too)
 * Callee   : `sub_703008`, at 0x00703008 (disc) and 0x0072E678 (package)
 * Callee   : `sub_7031CC`, at 0x007031CC (disc) and 0x0072E83C (package)
 * Callee   : `sub_7031FC`, at 0x007031FC (disc) and 0x0072E86C (package)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on both builds**.  The 52 bytes at 0x0070361C
 *            on the disc and at 0x0072EC8C in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of each
 * build:
 *
 *     python tools/verify_bodies.py --tsv gate.tsv sub_70361C.c
 *     disc: match: 52 bytes at 0x70361C
 *     package: match: 52 bytes at 0x72EC8C
 *
 * What the code does
 * ------------------
 * It calls `sub_703008`, `sub_7031CC` and `sub_7031FC` in turn, with no
 * argument.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * What is still a hypothesis
 * --------------------------
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_70361C` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_703008(void);
extern void sub_7031CC(void);
extern void sub_7031FC(void);

void sub_70361C(void)
{
    sub_703008();
    sub_7031CC();
    sub_7031FC();
}
