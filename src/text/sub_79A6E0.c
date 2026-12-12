/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls `sub_782CC0`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0079A6E0
 * Extent   : 0x0079A6E0 .. 0x0079A710 (48 bytes, 12 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_782CC0`, at 0x00782CC0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 48 bytes at
 *            0x0079A6E0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_79A6E0.c
 *     disc: match: 48 bytes at 0x79A6E0
 *
 * What the code does
 * ------------------
 * It calls `sub_782CC0` and passes it three arguments: its first
 * argument; 13; and the address of its second argument.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callee is placed at the address the disc's own `bl` names, and the link
 * step applies the SDK's call rule.
 *
 * The frame
 * ---------
 * The code takes the address of its second argument: the compiler stores
 * it in its home, the doubleword of the caller's parameter area at 48
 * bytes plus eight for each argument before it, above the stack pointer
 * the function finds, and hands over that address.
 *
 * What is still a hypothesis
 * --------------------------
 * * The frame.  `-mminimal-toc` is the file's: the compiler keeps room in
 *   every frame for r30, the pointer to the file's own TOC, and r31,
 *   whether the function saves them or not, and this function's frame is
 *   16 bytes bigger than its saves need; the same source without it fails
 *   (docs/COMPILER.md, the minimal TOC).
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
 * * The name.  `sub_79A6E0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_782CC0(int, int, unsigned char *);

void sub_79A6E0(int p0, unsigned char p1)
{
    sub_782CC0(p0, 0xD, &p1);
}
