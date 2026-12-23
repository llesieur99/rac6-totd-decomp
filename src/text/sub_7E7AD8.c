/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter: it writes one field.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007E7AD8
 * Extent   : 0x007E7AD8 .. 0x007E7AEC (20 bytes, 5 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 20 bytes at
 *            0x007E7AD8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7E7AD8.c
 *     disc: match: 20 bytes at 0x7E7AD8
 *
 * What the code does
 * ------------------
 * It writes a value computed from its second argument and the 32-bit
 * field at 0x190 of its first argument into the 32-bit field at 0x20 of
 * the object pointed to by the pointer at 0x0 of its first argument.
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
 *   `struct sub_7E7AD8_s0`, `struct sub_7E7AD8_s1` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The name.  `sub_7E7AD8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_7E7AD8_s0;
struct sub_7E7AD8_s1;
struct sub_7E7AD8_s0 {
    char pad_0[0x20];
    unsigned int f_20;
};
struct sub_7E7AD8_s1 {
    struct sub_7E7AD8_s0 *f_0;
    char pad_4[0x18C];
    unsigned int f_190;
};

void sub_7E7AD8(struct sub_7E7AD8_s1 *p0, int p1)
{
    struct sub_7E7AD8_s0 *v0 = p0->f_0;
    unsigned int t0 = p1;
    t0 *= p0->f_190;
    v0->f_20 = t0;
}
