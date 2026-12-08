/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x008158E8
 * Extent   : 0x008158E8 .. 0x0081595C (116 bytes, 29 instructions)
 * Package  : NPUA80965 v01.00, at 0x00841010 .. 0x00841084
 *            (the second build; the same source matches there too)
 * Callee   : `sub_820B58`, at 0x00820B58 (disc) and 0x0084C0C8 (package)
 * Callee   : `sub_825D08`, at 0x00825D08 (disc) and 0x00851278 (package)
 * Callee   : `sub_825DC0`, at 0x00825DC0 (disc) and 0x00851330 (package)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on both builds**.  The 116 bytes at 0x008158E8
 *            on the disc and at 0x00841010 in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of each
 * build:
 *
 *     python tools/verify_bodies.py --tsv gate.tsv sub_8158E8.c
 *     disc: match: 116 bytes at 0x8158E8
 *     package: match: 116 bytes at 0x841010
 *
 * What the code does
 * ------------------
 * It calls `sub_825DC0` and passes it its first argument. It then calls
 * `sub_820B58` and passes it four arguments: its first argument; 0; its
 * second argument; and its third argument. It then calls `sub_825D08` and
 * passes it its first argument. It returns the result of the second call.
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
 * * The name.  `sub_8158E8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern int sub_820B58(int, int, int, int);
extern void sub_825D08(int);
extern void sub_825DC0(int);

int sub_8158E8(int p0, int p1, int p2)
{
    sub_825DC0(p0);
    int r1 = sub_820B58(p0, 0, (int)p1, (int)p2);
    sub_825D08(p0);
    return r1;
}
