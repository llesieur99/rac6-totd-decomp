/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls `sub_7A1B98`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007A0970
 * Extent   : 0x007A0970 .. 0x007A09B8 (72 bytes, 18 instructions)
 * Package  : NPUA80965 v01.00, at 0x007CBDAC .. 0x007CBDF4
 *            (the second build; the same source matches there too)
 * Callee   : `sub_7A1B98`, at 0x007A1B98 (disc) and 0x007CCFD4 (package)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on both builds**.  The 72 bytes at 0x007A0970
 *            on the disc and at 0x007CBDAC in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of each build:
 *
 *     python tools/verify_bodies.py --tsv gate.tsv sub_7A0970.c
 *     disc: match: 72 bytes at 0x7A0970
 *     package: match: 72 bytes at 0x7CBDAC
 *
 * What the code does
 * ------------------
 * It calls `sub_7A1B98` and passes it nothing. It writes 0 into the
 * 32-bit field at 0x4 of the member 0xC bytes into its first argument; it
 * writes 0 into the 32-bit field at 0x8 of the member 0xC bytes into its
 * first argument; it writes 0 into the 32-bit field at 0xC of the member
 * 0xC bytes into its first argument.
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
 * * The name.  `sub_7A0970` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_7A1B98(void);

void sub_7A0970(char *p0)
{
    sub_7A1B98();
    char *q0 = p0 + 0xC;
    *(unsigned int *)(q0 + 0x4) = 0;
    *(unsigned int *)(q0 + 0x8) = 0;
    *(unsigned int *)(q0 + 0xC) = 0;
}
