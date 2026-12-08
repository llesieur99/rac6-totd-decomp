/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00666EB8
 * Extent   : 0x00666EB8 .. 0x00666F20 (104 bytes, 26 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_667370`, at 0x00667370 (disc)
 * Callee   : `sub_667F38`, at 0x00667F38 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 104 bytes at
 *            0x00666EB8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_666EB8.c
 *     disc: match: 104 bytes at 0x666EB8
 *
 * What the code does
 * ------------------
 * It calls `sub_667370` and passes it the address 0x8 bytes into its
 * first argument. It then calls `sub_667F38` and passes it three
 * arguments: the 32-bit field at 0x4 of its first argument; its second
 * argument; and its third argument. It returns the result of the second
 * call.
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
 * * The name.  `sub_666EB8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_667370(char *);
extern unsigned char sub_667F38(unsigned int, char *, char *);

unsigned char sub_666EB8(char *p0, int p1, int p2)
{
    char *q0 = p0 + 0x8;
    sub_667370(q0);
    unsigned char r1 = sub_667F38(*(const unsigned int *)(p0 + 0x4), p1, p2);
    return r1;
}
