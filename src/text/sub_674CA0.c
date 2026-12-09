/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00674CA0
 * Extent   : 0x00674CA0 .. 0x00674D4C (172 bytes, 43 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_674F30`, at 0x00674F30 (disc)
 * Callee   : `sub_678518`, at 0x00678518 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 172 bytes at
 *            0x00674CA0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_674CA0.c
 *     disc: match: 172 bytes at 0x674CA0
 *
 * What the code does
 * ------------------
 * It calls `sub_678518` and passes it four arguments: its first argument;
 * 0; 0; and 72. It then calls `sub_674F30` and passes it three arguments:
 * its first argument; the result of the first call; and 9. It writes 18
 * fields, at offsets from 0x8 to 0x47 of the object the first call
 * returns. It returns the result of the first call.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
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
 * * The name.  `sub_674CA0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_674F30(int, char *, int);
extern char *sub_678518(int, int, int, int);

char *sub_674CA0(int p0)
{
    char *r0 = sub_678518(p0, 0, 0, 0x48);
    sub_674F30(p0, r0, 9);
    *(unsigned int *)(r0 + 0x8) = 0;
    *(unsigned int *)(r0 + 0x28) = 0;
    *(unsigned int *)(r0 + 0x10) = 0;
    *(unsigned int *)(r0 + 0x34) = 0;
    *(unsigned int *)(r0 + 0xC) = 0;
    *(unsigned int *)(r0 + 0x2C) = 0;
    *(unsigned int *)(r0 + 0x30) = 0;
    *(unsigned int *)(r0 + 0x24) = 0;
    *(unsigned char *)(r0 + 0x44) = 0;
    *(unsigned int *)(r0 + 0x1C) = 0;
    *(unsigned char *)(r0 + 0x45) = 0;
    *(unsigned char *)(r0 + 0x46) = 0;
    *(unsigned char *)(r0 + 0x47) = 0;
    *(unsigned int *)(r0 + 0x14) = 0;
    *(unsigned int *)(r0 + 0x38) = 0;
    *(unsigned int *)(r0 + 0x18) = 0;
    *(unsigned int *)(r0 + 0x3C) = 0;
    *(unsigned int *)(r0 + 0x20) = 0;
    return r0;
}
