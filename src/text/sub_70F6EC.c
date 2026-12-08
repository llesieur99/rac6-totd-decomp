/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls `sub_6F1634`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006E407C
 * Extent   : 0x006E407C .. 0x006E40A8 (44 bytes, 11 instructions)
 * Package  : NPUA80965 v01.00, at 0x0070F6EC .. 0x0070F718
 *            (the second build; the same source matches there too)
 * Callee   : `sub_6F1634`, at 0x006F1634 (disc) and 0x0071CCA4 (package)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on both builds**.  The 44 bytes at 0x006E407C
 *            on the disc and at 0x0070F6EC in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of each build:
 *
 *     python tools/verify_bodies.py --tsv gate.tsv sub_70F6EC.c
 *     disc: match: 44 bytes at 0x6E407C
 *     package: match: 44 bytes at 0x70F6EC
 *
 * What the code does
 * ------------------
 * It calls `sub_6F1634` and passes it two arguments: 0 and 1.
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_70F6EC` is the alias the function was coined with,
 *   from its address in the package (config/package-to-disc.tsv).
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_6F1634(int, int);

void sub_70F6EC(void)
{
    sub_6F1634(0, 1);
}
