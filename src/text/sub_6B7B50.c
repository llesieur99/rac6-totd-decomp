/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An initialiser: it writes ten fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006B7B50
 * Extent   : 0x006B7B50 .. 0x006B7B84 (52 bytes, 13 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 52 bytes at
 *            0x006B7B50 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6B7B50.c
 *     disc: match: 52 bytes at 0x6B7B50
 *
 * What the code does
 * ------------------
 * It writes ten fields, at offsets from 0x30 to 0x94 of the object its
 * first argument points to.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends at the return,
 * and every byte of it is compared.
 *
 * What is still a hypothesis
 * --------------------------
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_6B7B50_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_6B7B50` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_6B7B50_s0;
struct sub_6B7B50_s0 {
    char pad_0[0x30];
    unsigned char f_30;
    unsigned char f_31;
    unsigned char f_32;
    char pad_33[0x9];
    unsigned int f_3c;
    unsigned int f_40;
    char pad_44[0x40];
    float f_84;
    unsigned char f_88;
    char pad_89[0x3];
    unsigned int f_8c;
    unsigned int f_90;
    unsigned int f_94;
};

void sub_6B7B50(struct sub_6B7B50_s0 *p0)
{
    p0->f_84 = 0.0f;
    p0->f_3c = 0;
    p0->f_40 = 0;
    p0->f_88 = 0;
    p0->f_90 = 0;
    p0->f_94 = 0;
    p0->f_8c = 0;
    p0->f_30 = 0;
    p0->f_31 = 0;
    p0->f_32 = 0;
}
