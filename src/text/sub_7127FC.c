/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An initialiser: it writes twelve fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007127FC
 * Extent   : 0x007127FC .. 0x00712844 (72 bytes, 18 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 72 bytes at
 *            0x007127FC are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7127FC.c
 *     disc: match: 72 bytes at 0x7127FC
 *
 * What the code does
 * ------------------
 * It writes twelve fields, at offsets from 0x0 to 0x70 of two objects.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends at the return,
 * and every byte of it is compared.
 *
 * What is still a hypothesis
 * --------------------------
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_7127FC_s0`, `struct sub_7127FC_s1` stand for what a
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
 * * The name.  `sub_7127FC` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_7127FC_s0;
struct sub_7127FC_s1;
struct sub_7127FC_s0 {
    unsigned int f_0;
    unsigned int f_4;
    unsigned int f_8;
    unsigned int f_c;
    unsigned int f_10;
    unsigned int f_14;
    unsigned int f_18;
};
struct sub_7127FC_s1 {
    unsigned char f_0;
    unsigned char f_1;
    char pad_2[0x42];
    unsigned int f_44;
    unsigned int f_48;
    char pad_4c[0x24];
    unsigned int f_70;
};

void sub_7127FC(struct sub_7127FC_s1 *p0)
{
    struct sub_7127FC_s0 *q0 = (struct sub_7127FC_s0 *)((char *)p0 + 0x4);
    p0->f_0 = 0;
    p0->f_1 = 0;
    p0->f_44 = 0;
    p0->f_70 = 0;
    p0->f_48 = -1;
    q0->f_0 = 0;
    q0->f_4 = 0;
    q0->f_8 = 0;
    q0->f_c = 0;
    q0->f_10 = 0;
    q0->f_14 = 0;
    q0->f_18 = 0;
}
