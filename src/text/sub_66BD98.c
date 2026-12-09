/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls seven functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0066BD98
 * Extent   : 0x0066BD98 .. 0x0066BE84 (236 bytes, 59 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_668698`, at 0x00668698 (disc)
 * Callee   : `sub_6690D0`, at 0x006690D0 (disc)
 * Callee   : `sub_669B08`, at 0x00669B08 (disc)
 * Callee   : `sub_669F58`, at 0x00669F58 (disc)
 * Callee   : `sub_66A160`, at 0x0066A160 (disc)
 * Callee   : `sub_66AB40`, at 0x0066AB40 (disc)
 * Callee   : `sub_66B738`, at 0x0066B738 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 236 bytes at
 *            0x0066BD98 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_66BD98.c
 *     disc: match: 236 bytes at 0x66BD98
 *
 * What the code does
 * ------------------
 * It calls `sub_66B738` and `sub_669F58` and `sub_66AB40`. It tests
 * `r2 == 0`: when it holds, it calls `sub_668698` and `sub_6690D0` and
 * `sub_66B738` and `sub_66A160` and `sub_669B08` and returns `1`;
 * otherwise it returns `0`. It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and seven calls.  The start is in the module descriptor; the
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
 * * The name.  `sub_66BD98` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_668698(int, int);
extern void sub_6690D0(int);
extern void sub_669B08(int, int);
extern void sub_669F58(int, int);
extern void sub_66A160(int, int);
extern int sub_66AB40(int, int);
extern void sub_66B738(int, int);

int sub_66BD98(int p0, int p1)
{
    sub_66B738(p0, p1);
    sub_669F58(p0, -0x2710);
    int r2 = sub_66AB40(p0, -1);
    if (r2 == 0) {
        sub_668698(p0, -2);
        sub_6690D0(p0);
        sub_66B738(p0, p1);
        sub_66A160(p0, -2);
        sub_669B08(p0, -0x2710);
        sub_66A160(p0, -1);
        sub_66B738(p0, p1);
        sub_669B08(p0, -0x2710);
        return 1;
    } else {
        return 0;
    }
}
