/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An initialiser: it writes ten fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00667488
 * Extent   : 0x00667488 .. 0x006674BC (52 bytes, 13 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 52 bytes at
 *            0x00667488 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_667488.c
 *     disc: match: 52 bytes at 0x667488
 *
 * What the code does
 * ------------------
 * It writes ten fields, at offsets from 0x8 to 0x1A0 of the object its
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
 *   `struct sub_667488_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_667488` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_667488_s0;
struct sub_667488_s0 {
    char pad_0[0x8];
    unsigned char f_8;
    char pad_9[0xFF];
    unsigned char f_108;
    char pad_109[0x7F];
    unsigned char f_188;
    unsigned char f_189;
    unsigned char f_18a;
    unsigned char f_18b;
    char pad_18c[0x4];
    unsigned long long f_190;
    unsigned int f_198;
    unsigned int f_19c;
    unsigned char f_1a0;
};

void sub_667488(struct sub_667488_s0 *p0)
{
    p0->f_18a = 0;
    p0->f_189 = 0;
    p0->f_18b = 0;
    p0->f_188 = 0;
    p0->f_190 = 0;
    p0->f_8 = 0;
    p0->f_108 = 0;
    p0->f_1a0 = 0;
    p0->f_198 = 0;
    p0->f_19c = 0;
}
