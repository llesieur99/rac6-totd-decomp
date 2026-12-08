/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls `sub_714580`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00719FB4
 * Extent   : 0x00719FB4 .. 0x0071A000 (76 bytes, 19 instructions)
 * Package  : NPUA80965 v01.00, at 0x00745624 .. 0x00745670
 *            (the second build; the same source matches there too)
 * Callee   : `sub_714580`, at 0x00714580 (disc) and 0x0073FBF0 (package)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on both builds**.  The 76 bytes at 0x00719FB4
 *            on the disc and at 0x00745624 in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of each build:
 *
 *     python tools/verify_bodies.py --tsv gate.tsv sub_719FB4.c
 *     disc: match: 76 bytes at 0x719FB4
 *     package: match: 76 bytes at 0x745624
 *
 * What the code does
 * ------------------
 * It calls `sub_714580` and passes it nothing. It writes 0 into the
 * 32-bit field at 0x84 of the object its first argument points to; it
 * writes 0 into the 32-bit field at 0x88 of the object its first argument
 * points to; it writes 0 into the 32-bit field at 0x8C of the object its
 * first argument points to; it writes -0x17EFEFFFF into the 32-bit field
 * at 0x90 of the object its first argument points to.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callee is placed at the address the disc's own `bl` names, and the link
 * step applies the SDK's call rule.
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_719FB4` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_714580(void);

void sub_719FB4(char *p0)
{
    sub_714580();
    *(unsigned int *)(p0 + 0x90) = -0x17EFEFFFF;
    *(unsigned int *)(p0 + 0x84) = 0;
    *(unsigned int *)(p0 + 0x88) = 0;
    *(unsigned int *)(p0 + 0x8C) = 0;
}
