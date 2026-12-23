/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with two loops and three tests: it writes four fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006F59B0
 * Extent   : 0x006F59B0 .. 0x006F5A18 (104 bytes, 26 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008AB7A4, 0x008AB7AC (disc),
 *            the slots of the two TOC entries it reads
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -ffast-math
 * Result   : **byte-exact on the disc**, the target.  The 104 bytes at
 *            0x006F59B0 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, and linked at the measured address, with its TOC entries
 * at their slots and the TOC base at the disc's; the code is compared
 * with the disc's bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6F59B0.c
 *     disc: match: 104 bytes at 0x6F59B0, and its TOC entries at 0x8AB7A4,
 *       0x8AB7AC
 *
 * What the code does
 * ------------------
 * It tests `!(f0 < 0.0f)`: when it holds, it moves its variable on;
 * otherwise it loops and moves its variable on. It runs rounds while
 * `!(x0 < 6.2831855f)` holds: each round, it moves its variable on. It
 * writes one field and moves its variable on. It tests `!(f1 < 0.0f)`:
 * when it holds, it moves its variable on. It writes one field. It tests
 * `p3 > 3`: when it holds, it does nothing more. It writes two fields.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends with the last of
 * its blocks, after the code of every test, and every byte of it is
 * compared.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, the first time with
 * `lfs f0,-0x46B0(r2)`; they do not follow each other.  The compiler
 * writes a file's entries in the order of their first use, so other
 * functions of the game's file read the entries between them first.  The
 * base is the module descriptor's for this function - one of the disc's
 * three - and the gate checks it; each slot is the base plus a
 * displacement of the code, the `Slots` line.  The gate compiles the file
 * to the compiler's assembly, gives each entry (`.tc32`) a section of its
 * own, and links each at the slot of the `Slots` line that holds its
 * value on the disc, one slot each; the SDK's linker computes the
 * displacements from the base, which it takes 0x8000 past the start of
 * the output's `.got`.  The bytes of the entries are compared too: an
 * entry that holds a constant is the constant itself, so the literal of
 * the source is checked bit for bit.
 *
 * What is still a hypothesis
 * --------------------------
 * * The math.  `-ffast-math` is the file's: only that option makes the
 *   compiler write a `fsel` for a conditional expression, and the same
 *   source without it fails (docs/COMPILER.md, fast math).
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_6F59B0_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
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
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_6F59B0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_6F59B0_s0;
struct sub_6F59B0_s0 {
    float f_0;
    float f_4;
    unsigned int f_8;
    unsigned int f_c;
};

void sub_6F59B0(struct sub_6F59B0_s0 *p0,
                float f0,
                float f1,
                unsigned int p3,
                unsigned int p4)
{
    float x0;
    float x2;
    if (!(f0 < 0.0f)) {
        x0 = f0;
    } else {
        float x1 = f0;
        do {
            x1 = (x1 + 6.2831855f);
        } while (x1 < 0.0f);
        x0 = x1;
    }
    while (!(x0 < 6.2831855f)) {
        x0 = (x0 - 6.2831855f);
    }
    p0->f_0 = x0;
    x2 = 0.0f;
    if (!(f1 < 0.0f)) {
        x2 = (f1 - 6.2831855f >= 0.0f ? 6.2831855f : f1);
    }
    p0->f_4 = x2;
    if (p3 > 3) {
        p3 = 3;
    }
    p0->f_8 = p3;
    p0->f_c = p4;
}
