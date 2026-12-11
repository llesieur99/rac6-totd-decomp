/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0066E6A0
 * Extent   : 0x0066E6A0 .. 0x0066E768 (200 bytes, 50 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_668750`, at 0x00668750 (disc)
 * Callee   : `sub_6687C0`, at 0x006687C0 (disc)
 * Callee   : `sub_6687D0`, at 0x006687D0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 200 bytes at
 *            0x0066E6A0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_66E6A0.c
 *     disc: match: 200 bytes at 0x66E6A0
 *
 * What the code does
 * ------------------
 * It calls `sub_6687D0` and passes it its first argument. It then calls
 * `sub_668750` and passes it two arguments: its first argument and a
 * value computed from the result of the first call. It then calls
 * `sub_6687C0` and passes it its first argument. It then calls
 * `sub_668750` and passes it two arguments: its first argument and a
 * value computed from the result of the third call. It returns 2.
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
 * * The name.  `sub_66E6A0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_668750(int, float);
extern int sub_6687C0(int);
extern int sub_6687D0(int);

int sub_66E6A0(int p0)
{
    int r0 = sub_6687D0(p0);
    sub_668750(p0, (float)(int)r0);
    int r2 = sub_6687C0(p0);
    sub_668750(p0, (float)(int)r2);
    return 2;
}
