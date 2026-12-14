/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls five functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006A99C0
 * Extent   : 0x006A99C0 .. 0x006A9A90 (208 bytes, 52 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_668698`, at 0x00668698 (disc)
 * Callee   : `sub_668750`, at 0x00668750 (disc)
 * Callee   : `sub_66A058`, at 0x0066A058 (disc)
 * Callee   : `sub_66A6C0`, at 0x0066A6C0 (disc)
 * Callee   : `sub_66AB40`, at 0x0066AB40 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 208 bytes at
 *            0x006A99C0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6A99C0.c
 *     disc: match: 208 bytes at 0x6A99C0
 *
 * What the code does
 * ------------------
 * It calls `sub_668750` and `sub_66A058` and `sub_66AB40`. It tests
 * `r2 != 0`: when it holds, it calls `sub_66A6C0` and sets the result;
 * otherwise it sets the result to `p3`. It calls `sub_668698`. It returns
 * an `unsigned int`.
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
 * * The result.  A variable holds the value each side gives, and one
 *   `return` hands it on: on the disc, the sides' values meet before the
 *   return.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_6A99C0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_668698(int, int);
extern void sub_668750(int, float);
extern void sub_66A058(int, int);
extern char *sub_66A6C0(int, int);
extern int sub_66AB40(int, int);

unsigned int sub_6A99C0(int p0, int p1, long long p2, unsigned int p3)
{
    sub_668750(p0, (float)(long long)p2);
    sub_66A058(p0, (int)p1);
    int r2 = sub_66AB40(p0, -1);
    unsigned int rv0;
    if (r2 != 0) {
        char *r3 = sub_66A6C0(p0, -1);
        rv0 = *(const unsigned int *)r3;
    } else {
        rv0 = p3;
    }
    sub_668698(p0, -2);
    return rv0;
}
