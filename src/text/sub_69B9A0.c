/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An initialiser: it writes seven fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0069B9A0
 * Extent   : 0x0069B9A0 .. 0x0069B9F8 (88 bytes, 22 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 88 bytes at
 *            0x0069B9A0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_69B9A0.c
 *     disc: match: 88 bytes at 0x69B9A0
 *
 * What the code does
 * ------------------
 * It writes seven fields, at offsets from 0x0 to 0x22 of the object its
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
 *   `struct sub_69B9A0_s0`, `struct sub_69B9A0_vec4` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_69B9A0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_69B9A0_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

static inline struct sub_69B9A0_vec4 sub_69B9A0_vec4(float x,
                                                     float y,
                                                     float z,
                                                     float w)
{
    struct sub_69B9A0_vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

struct sub_69B9A0_s0;
struct sub_69B9A0_s0 {
    struct sub_69B9A0_vec4 f_0;
    unsigned int f_10;
    unsigned int f_14;
    unsigned int f_18;
    unsigned int f_1c;
    unsigned short f_20;
    unsigned short f_22;
};

void sub_69B9A0(struct sub_69B9A0_s0 *p0,
                unsigned int p1,
                unsigned short p2,
                unsigned int p3,
                unsigned int p4,
                unsigned short p5)
{
    p0->f_10 = p1;
    p0->f_22 = p2;
    p0->f_14 = p3;
    p0->f_1c = p4;
    p0->f_20 = p5;
    p0->f_0 = sub_69B9A0_vec4(0.0f, 0.0f, 0.0f, 0.0f);
    p0->f_18 = 0;
}
