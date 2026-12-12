/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006784A0
 * Extent   : 0x006784A0 .. 0x00678514 (116 bytes, 29 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_668750`, at 0x00668750 (disc)
 * Callee   : `sub_66CF68`, at 0x0066CF68 (disc)
 * Callee   : `sub_6CB380`, at 0x006CB380 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 116 bytes at
 *            0x006784A0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6784A0.c
 *     disc: match: 116 bytes at 0x6784A0
 *
 * What the code does
 * ------------------
 * It calls `sub_66CF68` and passes it two arguments: its first argument
 * and 1. It then calls `sub_66CF68` and passes it two arguments: its
 * first argument and 2. It then calls `sub_6CB380` and passes it two
 * arguments: the result of the first call and the result of the second
 * call. It then calls `sub_668750` and passes it two arguments: its first
 * argument and the result of the third call. It returns 1.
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
 * * The name.  `sub_6784A0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_668750(int, float);
extern float sub_66CF68(int, int);
extern double sub_6CB380(float, float);

int sub_6784A0(int p0)
{
    float r0 = sub_66CF68(p0, 1);
    float r1 = sub_66CF68(p0, 2);
    double r2 = sub_6CB380(r0, r1);
    sub_668750(p0, (float)r2);
    return 1;
}
