/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006BF2B0
 * Extent   : 0x006BF2B0 .. 0x006BF350 (160 bytes, 40 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_6BF350`, at 0x006BF350 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 160 bytes at
 *            0x006BF2B0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6BF2B0.c
 *     disc: match: 160 bytes at 0x6BF2B0
 *
 * What the code does
 * ------------------
 * It calls `sub_6BF350` and passes it two arguments: its first argument
 * and -1. It writes 0 into the 32-bit field at 0x4 of the object its
 * first argument points to; it writes 0 into the 32-bit field at 0x8 of
 * the object its first argument points to. It then calls `sub_6BF350` and
 * passes it two arguments: the address 0x1 bytes into its first argument
 * and -1. It writes 0 into the 32-bit field at 0x414 of the object its
 * first argument points to; it writes 0 into the 32-bit field at 0x418 of
 * the object its first argument points to. It then calls `sub_6BF350` and
 * passes it two arguments: the address 0x2 bytes into its first argument
 * and -1. It writes 0 into the 32-bit field at 0x824 of the object its
 * first argument points to; it writes 0 into the 32-bit field at 0x828 of
 * the object its first argument points to. It then calls `sub_6BF350` and
 * passes it two arguments: the address 0x3 bytes into its first argument
 * and -1. It writes 0 into the 32-bit field at 0xC34 of the object its
 * first argument points to; it writes 0 into the 32-bit field at 0xC38 of
 * the object its first argument points to.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callee is placed at the address the disc's own `bl` names, and the link
 * step applies the SDK's call rule.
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
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_6BF2B0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_6BF350(char *, int);

void sub_6BF2B0(char *p0)
{
    sub_6BF350(p0, -1);
    char *q0 = p0 + 0x1;
    *(unsigned int *)(p0 + 0x4) = 0;
    *(unsigned int *)(p0 + 0x8) = 0;
    sub_6BF350(q0, -1);
    char *q1 = p0 + 0x2;
    *(unsigned int *)(p0 + 0x414) = 0;
    *(unsigned int *)(p0 + 0x418) = 0;
    sub_6BF350(q1, -1);
    char *q2 = p0 + 0x3;
    *(unsigned int *)(p0 + 0x824) = 0;
    *(unsigned int *)(p0 + 0x828) = 0;
    sub_6BF350(q2, -1);
    *(unsigned int *)(p0 + 0xC34) = 0;
    *(unsigned int *)(p0 + 0xC38) = 0;
}
