/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with two loops and one test: it writes two fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0081FB18
 * Extent   : 0x0081FB18 .. 0x0081FBC0 (168 bytes, 42 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 168 bytes at
 *            0x0081FB18 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_81FB18.c
 *     disc: match: 168 bytes at 0x81FB18
 *
 * What the code does
 * ------------------
 * It tests `t0`: when it holds, it loops and returns `p0`; otherwise it
 * loops and returns `p0`. It returns a `char *`.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends with the last of
 * its blocks, after the code of every test, and every byte of it is
 * compared.  Its last 4 bytes are a `nop` the assembler writes, and the
 * disc has it before the next function: the compiler aligns on eight
 * bytes the head of a loop and a label only a branch reaches
 * (`.p2align 3`), the function's section takes that alignment, and its
 * size is rounded to it.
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
 * * The name.  `sub_81FB18` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

char *sub_81FB18(char *p0, char *p1, unsigned int p2)
{
    _Bool t0 = p0 > p1 && p0 < (p1 + (p2 << 1));
    if (t0) {
        char *x2 = (p1 + (p2 << 1));
        char *x4 = (p0 + (p2 << 1));
        unsigned int i0;
        for (i0 = 0; i0 < p2; i0++) {
            x4 -= 2;
            x2 -= 2;
            *(unsigned short *)x4 = *(const unsigned short *)x2;
        }
        return p0;
    } else {
        char *x8 = p1;
        char *x10 = p0;
        unsigned int i1;
        for (i1 = 0; i1 < p2; i1++) {
            *(unsigned short *)x10 = *(const unsigned short *)x8;
            x8 += 2;
            x10 += 2;
        }
        return p0;
    }
}
