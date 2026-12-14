/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An accessor with five tests: it returns a value it reads or computes.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006CC5C0
 * Extent   : 0x006CC5C0 .. 0x006CC660 (160 bytes, 40 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 160 bytes at
 *            0x006CC5C0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6CC5C0.c
 *     disc: match: 160 bytes at 0x6CC5C0
 *
 * What the code does
 * ------------------
 * It tests a condition: when it holds, it tests again; otherwise it tests
 * again. It returns an `int`.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends with the last of
 * its blocks, after the code of every test, and every byte of it is
 * compared.
 *
 * What is still a hypothesis
 * --------------------------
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
 * * The condition held first.  `t0` holds the tests an `if` joins as one
 *   `_Bool` before the `if` reads it; the compiler then lays out the code
 *   the tests reach as the disc does, and `a && b` written in the `if`
 *   gives other bytes, in C as in C++ (docs/COMPILER.md, a condition held
 *   in a variable).
 * * The name.  `sub_6CC5C0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

int sub_6CC5C0(char *p0)
{
    if ((*(const unsigned short *)p0 & 0x7FF0) == 0x7FF0) {
        _Bool t0 =
            (*(const unsigned short *)p0 & 0xF) == 0
                    && *(const unsigned short *)(p0 + 0x2) == 0
                    && *(const unsigned short *)(p0 + 0x4) == 0;
        if (t0) {
            if (*(const unsigned short *)(p0 + 0x6) != 0) {
                return 2;
            } else {
                return 1;
            }
        } else {
            return 2;
        }
    } else {
        _Bool t1 =
            (*(const unsigned short *)p0 & 0xFFFF7FFF) != 0
                    || *(const unsigned short *)(p0 + 0x2) != 0
                    || *(const unsigned short *)(p0 + 0x4) != 0;
        if (t1) {
            return -1;
        } else {
            if (*(const unsigned short *)(p0 + 0x6) == 0) {
                return 0;
            } else {
                return -1;
            }
        }
    }
}
