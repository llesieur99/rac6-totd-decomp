/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x001B28A8
 * Extent   : 0x001B28A8 .. 0x001B2924 (124 bytes, 31 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Callee   : `sub_BE290`, at 0x000BE290 (disc)
 * Callee   : `sub_C04D0`, at 0x000C04D0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 124 bytes at
 *            0x001B28A8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_1B28A8.c
 *     disc: match: 124 bytes at 0x1B28A8
 *
 * What the code does
 * ------------------
 * It calls `sub_103E0` and passes it two arguments: the address 0x810
 * bytes into its first argument and 0. It then calls `sub_103E0` and
 * passes it two arguments: the address 0x814 bytes into its first
 * argument and 0. It then calls `sub_C04D0` and passes it three
 * arguments: its first argument; 0; and 3. It then calls `sub_BE290` and
 * passes it its first argument.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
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
 * * The name.  `sub_1B28A8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_103E0(char *, int);
extern void sub_BE290(char *);
extern void sub_C04D0(char *, int, int);

void sub_1B28A8(char *p0)
{
    char *q0 = p0 + 0x810;
    sub_103E0(q0, 0);
    char *q1 = p0 + 0x814;
    sub_103E0(q1, 0);
    sub_C04D0(p0, 0, 3);
    sub_BE290(p0);
}
