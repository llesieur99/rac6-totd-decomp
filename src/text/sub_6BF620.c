/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with one test: it writes two fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006BF620
 * Extent   : 0x006BF620 .. 0x006BF6C0 (160 bytes, 40 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 160 bytes at
 *            0x006BF620 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6BF620.c
 *     disc: match: 160 bytes at 0x6BF620
 *
 * What the code does
 * ------------------
 * It tests `(v0->f_0 - 0x1) > p1`: when it holds, it writes one field;
 * otherwise it writes one field. It returns an `unsigned int`.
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
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The arrays.  The code adds a sign-extended index to a base and keeps
 *   a displacement in the access: the element of an array member, which
 *   GCC adds to its base in 64 bits, where a pointer plus an integer is
 *   summed on 32 bits and extended again (`clrldi`).
 *   `struct sub_6BF620_a0` stands for what holds the array: GCC keeps the
 *   part of a member's offset that is a multiple of 16 with the index and
 *   the rest in the displacement, so the offsets are chosen to give the
 *   disc's split (docs/COMPILER.md, an element of an array member); the
 *   array's length, and the layout around it, are not known, and `[1]` is
 *   written.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_6BF620_s0`, `struct sub_6BF620_s1`,
 *   `struct sub_6BF620_s2`, `struct sub_6BF620_s3` stand for what a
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
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_6BF620` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_6BF620_s0;
struct sub_6BF620_s1;
struct sub_6BF620_s2;
struct sub_6BF620_s3;
struct sub_6BF620_s0 {
    unsigned int f_0;
    unsigned int f_4;
    unsigned int f_8;
};
struct sub_6BF620_s1 {
    char pad_0[0x8];
    unsigned int f_8;
    unsigned int f_c;
};
struct sub_6BF620_s2 {
    struct sub_6BF620_s1 *f_0;
};
struct sub_6BF620_s3 {
    unsigned int f_0;
};

struct sub_6BF620_a0 {
    char f_0;
    char pad_1[0x3];
};

unsigned int sub_6BF620(struct sub_6BF620_s2 *p0,
                        unsigned int p1,
                        struct sub_6BF620_s3 *p2)
{
    struct sub_6BF620_s0 *v0 = p0->f_0;
    if ((v0->f_0 - 0x1) > p1) {
        p2->f_0 =
            (*(const unsigned int *)(0x4
                    + ((char *)&((struct sub_6BF620_a0 *)(v0->f_8))[p1]))
                            - ((unsigned int *)(v0->f_8))[p1]);
    } else {
        p2->f_0 = (v0->f_4 - ((unsigned int *)(v0->f_8))[p1]);
    }
    struct sub_6BF620_s1 *v1 = p0->f_0;
    return (v1->f_c + ((unsigned int *)(v1->f_8))[p1]);
}
