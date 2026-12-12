/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls five functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0066E548
 * Extent   : 0x0066E548 .. 0x0066E5F4 (172 bytes, 43 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_668680`, at 0x00668680 (disc)
 * Callee   : `sub_668CA0`, at 0x00668CA0 (disc)
 * Callee   : `sub_669090`, at 0x00669090 (disc)
 * Callee   : `sub_66D810`, at 0x0066D810 (disc)
 * Callee   : `sub_66DCB0`, at 0x0066DCB0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 172 bytes at
 *            0x0066E548 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_66E548.c
 *     disc: match: 172 bytes at 0x66E548
 *
 * What the code does
 * ------------------
 * It calls `sub_66DCB0` and `sub_668680` and `sub_66D810`. It tests
 * `r2 != 0`: when it holds, it calls `sub_668CA0`. It calls `sub_669090`
 * and `sub_668680`. It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and five calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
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
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_66E548` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern int sub_668680(int);
extern void sub_668CA0(int);
extern void sub_669090(int, int, int);
extern int sub_66D810(int, char *);
extern char *sub_66DCB0(int, int, int, int);

int sub_66E548(int p0)
{
    char *r0 = sub_66DCB0(p0, 1, 0, 0);
    int r1 = sub_668680(p0);
    int r2 = sub_66D810(p0, r0);
    if (r2 != 0) {
        sub_668CA0(p0);
    }
    sub_669090(p0, 0, -1);
    int r5 = sub_668680(p0);
    return (r5 - r1);
}
