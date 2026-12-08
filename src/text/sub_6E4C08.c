/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006E4C08
 * Extent   : 0x006E4C08 .. 0x006E4C5C (84 bytes, 21 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            places it at 0x710278 by its unique bytes, but not every
 *            callee, so the package is not run, and a match there is not
 *            claimed
 * Callee   : `sub_6E08BC`, at 0x006E08BC (disc)
 * Callee   : `sub_70BF74`, at 0x006E0904 (disc)
 * Callee   : `sub_6E0A54`, at 0x006E0A54 (disc)
 * Callee   : `sub_6E0B64`, at 0x006E0B64 (disc)
 * Callee   : `sub_6E1740`, at 0x006E1740 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 84 bytes at
 *            0x006E4C08 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6E4C08.c
 *     disc: match: 84 bytes at 0x6E4C08
 *
 * What the code does
 * ------------------
 * It calls `sub_6E08BC` and passes it two arguments: 1 and 0x12345678. It
 * then calls `sub_6E0B64` and passes it nothing. It then calls
 * `sub_6E1740` and passes it nothing. It then calls `sub_6E0A54` and
 * passes it nothing. It then calls `sub_70BF74` and passes it nothing. It
 * returns 0.
 *
 * The extent
 * ----------
 * A frame and five calls.  The start is in the module descriptor; the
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
 * * The name.  `sub_6E4C08` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_6E08BC(int, int);
extern void sub_70BF74(void);
extern void sub_6E0A54(void);
extern void sub_6E0B64(void);
extern void sub_6E1740(void);

int sub_6E4C08(void)
{
    sub_6E08BC(1, 0x12345678);
    sub_6E0B64();
    sub_6E1740();
    sub_6E0A54();
    sub_70BF74();
    return 0;
}
