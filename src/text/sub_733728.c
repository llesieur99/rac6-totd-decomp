/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00733728
 * Extent   : 0x00733728 .. 0x0073379C (116 bytes, 29 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            places it at 0x75EB64 by its repeated bytes, in address
 *            order; the package is not run for this source, and a match
 *            there is not claimed
 * Callee   : `sub_728EF4`, at 0x00728EF4 (disc)
 * Callee   : `sub_733D0C`, at 0x00733D0C (disc)
 * Callee   : `sub_75FDA4`, at 0x00734968 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O1 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 116 bytes at
 *            0x00733728 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_733728.c
 *     disc: match: 116 bytes at 0x733728
 *
 * What the code does
 * ------------------
 * It calls `sub_75FDA4` and passes it nothing. It then calls `sub_733D0C`
 * and passes it two arguments: the address 0x10 bytes into its first
 * argument and 4. It then calls `sub_728EF4` and passes it three
 * arguments: the address 0x24 bytes into its first argument; 0; and 0. It
 * writes 0 into the 32-bit field at 0x4 of the member 0x40 bytes into its
 * first argument; it writes 0 into the 32-bit field at 0x8 of the member
 * 0x40 bytes into its first argument; it writes 0 into the 32-bit field
 * at 0xC of the member 0x40 bytes into its first argument.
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
 * * The level.  Only `-O1` gives these bytes: the same source at `-O2`
 *   fails (docs/COMPILER.md, the optimisation level is a property of the
 *   file).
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
 * * The name.  `sub_733728` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_728EF4(char *, int, int);
extern void sub_733D0C(char *, int);
extern void sub_75FDA4(void);

void sub_733728(char *p0)
{
    sub_75FDA4();
    char *q0 = p0 + 0x10;
    sub_733D0C(q0, 4);
    char *q1 = p0 + 0x24;
    sub_728EF4(q1, 0, 0);
    char *q2 = p0 + 0x40;
    *(unsigned int *)(q2 + 0x4) = 0;
    *(unsigned int *)(q2 + 0x8) = 0;
    *(unsigned int *)(q2 + 0xC) = 0;
}
