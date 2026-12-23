/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An initialiser: it writes 14 fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00695F18
 * Extent   : 0x00695F18 .. 0x00695F6C (84 bytes, 21 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 84 bytes at
 *            0x00695F18 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_695F18.c
 *     disc: match: 84 bytes at 0x695F18
 *
 * What the code does
 * ------------------
 * It writes 14 fields, at offsets from 0x0 to 0x24 of two objects.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends at the return,
 * and every byte of it is compared.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the leaf's values sit
 *   in the registers the renaming pass gives them, and the same source
 *   without the flag fails (docs/COMPILER.md, the link register).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_695F18_s0`, `struct sub_695F18_s1`,
 *   `struct sub_695F18_s2` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_695F18` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_695F18_s0;
struct sub_695F18_s1;
struct sub_695F18_s2;
struct sub_695F18_s0 {
    char pad_0[0xC0];
    unsigned int f_c0;
    unsigned int f_c4;
    unsigned int f_c8;
    unsigned int f_cc;
};
struct sub_695F18_s1 {
    unsigned int f_0;
    unsigned int f_4;
    unsigned int f_8;
    unsigned int f_c;
};
struct sub_695F18_s2 {
    unsigned int f_0;
    unsigned int f_4;
    unsigned int f_8;
    unsigned int f_c;
    unsigned int f_10;
    unsigned int f_14;
    unsigned int f_18;
    unsigned int f_1c;
    unsigned int f_20;
    unsigned int f_24;
};

void sub_695F18(struct sub_695F18_s0 *p0,
                struct sub_695F18_s1 *p1,
                struct sub_695F18_s2 *p2)
{
    p1->f_8 = ((char *)p0 + 0x7D);
    p1->f_0 = 0;
    p1->f_4 = 0;
    p1->f_c = 0;
    p2->f_0 = p0->f_c8;
    p2->f_4 = p0->f_cc;
    p2->f_20 = p0->f_c4;
    p2->f_24 = p0->f_c0;
    p2->f_8 = 0;
    p2->f_c = 0;
    p2->f_10 = 0;
    p2->f_14 = 0;
    p2->f_18 = 0;
    p2->f_1c = 0;
}
