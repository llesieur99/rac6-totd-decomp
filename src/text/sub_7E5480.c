/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An accessor with a loop and one test: it returns a value it reads or
 * computes.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007E5480
 * Extent   : 0x007E5480 .. 0x007E54D8 (88 bytes, 22 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 88 bytes at
 *            0x007E5480 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7E5480.c
 *     disc: match: 88 bytes at 0x7E5480
 *
 * What the code does
 * ------------------
 * It tests a condition: when it holds, it loops and sets the result to
 * `(v0->f_10 + x2)`; otherwise it sets the result to `v0->f_10`. It
 * returns an `unsigned int`.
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
 * * The arrays.  The code adds a sign-extended index to a base and keeps
 *   a displacement in the access: the element of an array member, which
 *   GCC adds to its base in 64 bits, where a pointer plus an integer is
 *   summed on 32 bits and extended again (`clrldi`).
 *   `struct sub_7E5480_a0`, `struct sub_7E5480_a1`,
 *   `struct sub_7E5480_a2` stand for what holds the array: GCC keeps the
 *   part of a member's offset that is a multiple of 16 with the index and
 *   the rest in the displacement, so the offsets are chosen to give the
 *   disc's split (docs/COMPILER.md, an element of an array member); the
 *   array's length, and the layout around it, are not known, and `[1]` is
 *   written.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_7E5480_s0`, `struct sub_7E5480_s1` stand for what a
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
 * * The loop.  Its form - `for` when it counts down the count register,
 *   `while` when its test comes first, `do` ... `while` when the first
 *   round runs at once - and the width and signedness of its test are the
 *   code's, and give the disc's layout of the blocks.  Its variables are
 *   the values a round hands to the next, named by their order (`x`); the
 *   authors may have walked the same values another way - an index rather
 *   than a pointer, a count kept apart - that gives the same bytes.
 * * The name.  `sub_7E5480` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_7E5480_a0 {
    char pad_0[0x6];
    short f_6;
};
struct sub_7E5480_a1 {
    char pad_0[0xE];
    struct sub_7E5480_a0 a[1];
};
struct sub_7E5480_a2 {
    char pad_0[0xE];
    struct sub_7E5480_a1 s;
};

struct sub_7E5480_s0;
struct sub_7E5480_s1;
struct sub_7E5480_s0 {
    char pad_0[0x10];
    unsigned short f_10;
};
struct sub_7E5480_s1 {
    char pad_0[0x4];
    struct sub_7E5480_s0 *f_4;
};

unsigned int sub_7E5480(struct sub_7E5480_s1 *p0)
{
    int rv;
    struct sub_7E5480_s0 *v0 = p0->f_4;
    if (((struct sub_7E5480_a2 *)v0)->s.a[v0->f_10].f_6 != 0) {
        int x2 = 0;
        char *x3 = (((v0->f_10 << 3) + (char *)v0) + 0x2A);
        _Bool again0;
        do {
            again0 = *(const unsigned short *)x3 != 0;
            x2++;
            x3 += 8;
        } while (again0);
        rv = (v0->f_10 + x2);
    } else {
        rv = v0->f_10;
    }
    return rv;
}
