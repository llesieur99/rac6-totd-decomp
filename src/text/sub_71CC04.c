/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with two loops: it writes six fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0071CC04
 * Extent   : 0x0071CC04 .. 0x0071CC60 (92 bytes, 23 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 92 bytes at
 *            0x0071CC04 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_71CC04.c
 *     disc: match: 92 bytes at 0x71CC04
 *
 * What the code does
 * ------------------
 * It writes four fields. It runs rounds, the first one at once, while
 * `x3 != 2` holds after the round: each round, it loops and moves its
 * variable on. It writes one field.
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
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_71CC04_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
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
 * * The name.  `sub_71CC04` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_71CC04_s0;
struct sub_71CC04_s0 {
    unsigned int f_0;
    char pad_4[0x1000];
    unsigned int f_1004;
    unsigned int f_1008;
    unsigned int f_100c;
    unsigned int f_1010;
};

void sub_71CC04(struct sub_71CC04_s0 *p0,
                unsigned int p1,
                unsigned int p2,
                unsigned int p3,
                unsigned int p4)
{
    p0->f_1004 = p1;
    p0->f_1008 = p2;
    p0->f_100c = p3;
    p0->f_1010 = p4;
    int x3 = 0;
    do {
        char *x6 = (((x3 << 0xB) + (char *)p0) + 4);
        int i1;
        for (i1 = 0; i1 < 0x200; i1++) {
            *(unsigned int *)x6 = 0;
            x6 += 4;
        }
        x3 = (int)(x3 + 1);
    } while (x3 != 2);
    p0->f_0 = 0x20;
}
