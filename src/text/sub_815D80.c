/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An accessor with one test: it returns a value it reads or computes.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00815D80
 * Extent   : 0x00815D80 .. 0x00815DD8 (88 bytes, 22 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 88 bytes at
 *            0x00815D80 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_815D80.c
 *     disc: match: 88 bytes at 0x815D80
 *
 * What the code does
 * ------------------
 * It tests a condition: when it holds, it returns `1`; otherwise it
 * returns `0`. It returns an `int`.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends with the last of
 * its blocks, after the code of every test, and every byte of it is
 * compared.  Its last 4 bytes are a `nop` the assembler writes, and the
 * disc has it before the next function: the compiler aligns on eight
 * bytes a label only a branch reaches (`.p2align 3`), the function's
 * section takes that alignment, and its size is rounded to it.
 *
 * What is still a hypothesis
 * --------------------------
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_815D80_s0`, `struct sub_815D80_s1` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The tests in one value.  `c0` holds both conditions as one `_Bool`,
 *   which the compiler lays out as the disc does: the side that returns
 *   falls through with a copy of the epilogue of its own.  It lays out a
 *   C++ `if (a && f(a))` so too, and C's `&&` in the `if`, or the tests
 *   as two `if`s, otherwise (docs/COMPILER.md, a test and a call as one
 *   truth value).
 * * The checks in one value.  `c0` holds the failures of the tests as one
 *   `_Bool`, and the code they fail into comes once, at the end, after a
 *   `goto`: the compiler then lays out the failure after the first test
 *   and each later test away from it, as the disc does.  Generated
 *   bindings check their arguments so - in C++,
 *   `if (!a || !b) goto error;`, whose condition is a `bool` -; two
 *   `if`s, or C's `||` in the `if`, put the failure out of the way
 *   (docs/COMPILER.md, checks that fail into one block).
 * * The name.  `sub_815D80` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_815D80_s0;
struct sub_815D80_s1;
struct sub_815D80_s0 {
    char pad_0[0x10];
    unsigned int f_10;
};
struct sub_815D80_s1 {
    char pad_0[0x4];
    unsigned int f_4;
};

int sub_815D80(struct sub_815D80_s0 *p0, struct sub_815D80_s1 *p1)
{
    _Bool c0 =
        ((unsigned int)((char *)p1 + 0x8) & 0xF) != 0 && p1->f_4 != 7
                || p0->f_10 > p1;
    if (c0)
        goto e0;
    {
        return 0;
    }
e0:
    return 1;
}
