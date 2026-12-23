/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with two loops and one test: it writes six fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006DE514
 * Extent   : 0x006DE514 .. 0x006DE584 (112 bytes, 28 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 112 bytes at
 *            0x006DE514 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6DE514.c
 *     disc: match: 112 bytes at 0x6DE514
 *
 * What the code does
 * ------------------
 * It tests `p1 > 0`: when it holds, it loops and returns `x2`; otherwise
 * it returns `p0`. It returns a `char *`.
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
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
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
 * * The loops.  The form of each - `for` when it counts down the count
 *   register, `while` when its test comes first, `do` ... `while` when
 *   the first round runs at once - and the width and signedness of each
 *   test are the code's, and give the disc's layout of the blocks.  The
 *   loops' variables are the values a round hands to the next, named by
 *   their order (`x`); the authors may have walked the same values
 *   another way - an index rather than a pointer, a count kept apart -
 *   that gives the same bytes.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_6DE514` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

char *sub_6DE514(char *p0, int p1, unsigned long long p2, int p3)
{
    if (p1 > 0) {
        char *x2 = p0;
        int x5 = 0;
        do {
            *(unsigned int *)(x2 + 0x4) = 0;
            *(unsigned int *)(x2 + 0x8) = 0;
            *(unsigned char *)(x2 + 0x22) = 0;
            *(unsigned char *)(x2 + 0x23) = 0;
            *(unsigned int *)x2 =
                (((x5 << 0x10)
                        | (((unsigned long long)p2 << 24) & 0xFF000000ULL))
                                | 1);
            char *x8 = (x2 + 0x24);
            int i1;
            for (i1 = 0; i1 < 6; i1++) {
                *(unsigned int *)x8 = 0;
                x8 += 4;
            }
            x2 = (x2 + p3);
            x5 = (int)(x5 + 1);
        } while (p1 != x5);
        return x2;
    } else {
        return p0;
    }
}
