/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf: it writes five fields and returns a value.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007E46B8
 * Extent   : 0x007E46B8 .. 0x007E4704 (76 bytes, 19 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 76 bytes at
 *            0x007E46B8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7E46B8.c
 *     disc: match: 76 bytes at 0x7E46B8
 *
 * What the code does
 * ------------------
 * It writes five fields, at offsets from 0x0 to 0xC of two objects. It
 * returns its first argument.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends at the return,
 * and every byte of it is compared.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_7E46B8_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_7E46B8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_7E46B8_s0;
struct sub_7E46B8_s0 {
    char pad_0[0x8];
    char *f_8;
    unsigned int f_c;
};

char *sub_7E46B8(int n_p0, struct sub_7E46B8_s0 *p1)
{
    char *p0 = (char *)n_p0;
    union packed_word {
        unsigned long long whole;
        unsigned int words[2];
    };
    unsigned int t1 = p1->f_c;
    char *v0 = p1->f_8;
    p1->f_8 = ((unsigned int)(v0 + 0xF) & 0xFFFFFFF0);
    ((union packed_word *)p0)->words[1] = t1;
    union {
        unsigned long long word;
        struct {
            unsigned long long : 4;
            unsigned long long value : 12;
            unsigned long long : 48;
        } field;
    } bits0;
    bits0.word = ((union packed_word *)p0)->whole;
    bits0.field.value =
        (((0xFFFFFFF0 & (unsigned int)(0xF + v0)) - t1) & 0xFFF);
    union {
        unsigned long long word;
        struct {
            unsigned long long value : 4;
            unsigned long long : 60;
        } field;
    } bits1;
    bits1.word = bits0.word;
    bits1.field.value = 0;
    ((union packed_word *)p0)->whole = bits1.word;
    *(unsigned short *)(p0 + 0x2) = 1;
    p1->f_c = 0;
    return p0;
}
