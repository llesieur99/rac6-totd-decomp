/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls `sub_678518`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0067EDA0
 * Extent   : 0x0067EDA0 .. 0x0067EE30 (144 bytes, 36 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_678518`, at 0x00678518 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 144 bytes at
 *            0x0067EDA0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_67EDA0.c
 *     disc: match: 144 bytes at 0x67EDA0
 *
 * What the code does
 * ------------------
 * It calls `sub_678518`, writes six fields and returns `r0`. It returns a
 * `char *`.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.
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
 *   `struct sub_67EDA0_s0`, `struct sub_67EDA0_s1`,
 *   `struct sub_67EDA0_s2` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_67EDA0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_67EDA0_s0;
struct sub_67EDA0_s1;
struct sub_67EDA0_s2;
struct sub_67EDA0_s0 {
    unsigned int f_0;
    unsigned char f_4;
    unsigned char f_5;
    char pad_6[0x2];
    unsigned int f_8;
    unsigned int f_c;
};
struct sub_67EDA0_s1 {
    char pad_0[0x10];
    unsigned int f_10;
    char pad_14[0x24];
    unsigned int f_38;
};
struct sub_67EDA0_s2 {
    char pad_0[0x10];
    struct sub_67EDA0_s1 *f_10;
};

extern char *sub_678518(char *, int, int, char *);

char *sub_67EDA0(struct sub_67EDA0_s2 *p0, char *p1)
{
    char *q0 = p1 + 0x10;
    struct sub_67EDA0_s0 *r0 = sub_678518(p0, 0, 0, q0);
    r0->f_5 = 2;
    r0->f_4 = 7;
    r0->f_c = p1;
    r0->f_8 = (p0->f_10)->f_38;
    r0->f_0 = (p0->f_10)->f_10;
    (p0->f_10)->f_10 = r0;
    return r0;
}
