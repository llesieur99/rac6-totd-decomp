/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with two tests: it writes five fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00670068
 * Extent   : 0x00670068 .. 0x006700C8 (96 bytes, 24 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 96 bytes at
 *            0x00670068 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_670068.c
 *     disc: match: 96 bytes at 0x670068
 *
 * What the code does
 * ------------------
 * It moves its variables on. It tests `p1 != 0`: when it holds, it tests
 * again and moves its variables on. It writes five fields. It returns an
 * `int`.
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
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_670068_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_670068` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_670068_s0;
struct sub_670068_s0 {
    char pad_0[0x30];
    unsigned char f_30;
    char pad_31[0x1];
    unsigned char f_32;
    char pad_33[0x1];
    unsigned int f_34;
    unsigned int f_38;
    unsigned int f_3c;
};

int sub_670068(struct sub_670068_s0 *p0, char *p1, char *p2, unsigned int p3)
{
    unsigned int x0;
    unsigned char x1;
    x0 = p1;
    x1 = 0;
    if (p1 != 0) {
        x0 = p1;
        x1 = p2;
        if (p2 == 0) {
            x0 = 0;
            x1 = 0;
        }
    }
    p0->f_32 = 0;
    p0->f_34 = p3;
    p0->f_38 = p3;
    p0->f_30 = x1;
    p0->f_3c = x0;
    return 1;
}
