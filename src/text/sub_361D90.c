/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter: it writes three fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00361D90
 * Extent   : 0x00361D90 .. 0x00361DA8 (24 bytes, 6 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 24 bytes at
 *            0x00361D90 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_361D90.c
 *     disc: match: 24 bytes at 0x361D90
 *
 * What the code does
 * ------------------
 * It writes 0 into the 32-bit field at 0xC4 of the object its first
 * argument points to; it writes 0 into the 32-bit field at 0xCC of the
 * object its first argument points to; it writes 0 into the 32-bit field
 * at 0xD4 of the object its first argument points to.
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
 *   `struct sub_361D90_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_361D90` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_361D90_s0;
struct sub_361D90_s0 {
    char pad_0[0xC4];
    float f_c4;
    char pad_c8[0x4];
    float f_cc;
    char pad_d0[0x4];
    unsigned int f_d4;
};

void sub_361D90(struct sub_361D90_s0 *p0)
{
    p0->f_c4 = 0.0f;
    p0->f_cc = 0.0f;
    p0->f_d4 = 0;
}
