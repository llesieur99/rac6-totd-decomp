/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls `sub_7ABD08`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00775C08
 * Extent   : 0x00775C08 .. 0x00775C44 (60 bytes, 15 instructions)
 * Package  : NPUA80965 v01.00, at 0x007A1044 .. 0x007A1080
 *            (the second build; the same source matches there too)
 * Callee   : `sub_7ABD08`, at 0x007ABD08 (disc) and 0x007D7144 (package)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on both builds**.  The 60 bytes at 0x00775C08
 *            on the disc and at 0x007A1044 in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of each build:
 *
 *     python tools/verify_bodies.py --tsv gate.tsv sub_775C08.c
 *     disc: match: 60 bytes at 0x775C08
 *     package: match: 60 bytes at 0x7A1044
 *
 * What the code does
 * ------------------
 * It calls `sub_7ABD08` and passes it two arguments: its first argument
 * and the address 0x18 bytes into its second argument. It returns its
 * first argument.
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
 * * The name.  `sub_775C08` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_7ABD08(int, char *);

int sub_775C08(int p0, char *p1)
{
    char *q0 = p1 + 0x18;
    sub_7ABD08(p0, q0);
    return p0;
}
