/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with two tests: it writes three fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006BF7C8
 * Extent   : 0x006BF7C8 .. 0x006BF83C (116 bytes, 29 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 116 bytes at
 *            0x006BF7C8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6BF7C8.c
 *     disc: match: 116 bytes at 0x6BF7C8
 *
 * What the code does
 * ------------------
 * It tests `p1->f_0 == 0xC`: when it holds, it writes one field and tests
 * again.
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
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_6BF7C8_s0`, `struct sub_6BF7C8_s1`,
 *   `struct sub_6BF7C8_s2`, `struct sub_6BF7C8_s3` stand for what a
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
 * * The name.  `sub_6BF7C8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_6BF7C8_s0;
struct sub_6BF7C8_s1;
struct sub_6BF7C8_s2;
struct sub_6BF7C8_s3;
struct sub_6BF7C8_s0 {
    char pad_0[0xC];
    unsigned int f_c;
};
struct sub_6BF7C8_s1 {
    char pad_0[0xC];
    unsigned int f_c;
};
struct sub_6BF7C8_s2 {
    struct sub_6BF7C8_s1 *f_0;
};
struct sub_6BF7C8_s3 {
    unsigned int f_0;
    unsigned int f_4;
};

void sub_6BF7C8(struct sub_6BF7C8_s2 *p0, struct sub_6BF7C8_s3 *p1, char *p2)
{
    if (p1->f_0 == 0xC) {
        struct sub_6BF7C8_s0 *v0 = p0->f_0;
        *(unsigned int *)(((p1->f_4 << 2) + v0->f_c)) =
            ((*(const unsigned int *)(((p1->f_4 << 2) + v0->f_c))
                    & 0xFFFF803F)
                            | (((unsigned int)(p2 + 0x1) << 6) & 0x7FC0));
        if (p2 == 1) {
            p1->f_0 = 0xB;
            struct sub_6BF7C8_s1 *v1 = p0->f_0;
            p1->f_4 = *(const unsigned char *)(((p1->f_4 << 2) + v1->f_c));
        }
    }
}
