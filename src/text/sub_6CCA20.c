/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls `sub_6CD2D8` and `sub_8144E0`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006CCA20
 * Extent   : 0x006CCA20 .. 0x006CCAD0 (176 bytes, 44 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_6CD2D8`, at 0x006CD2D8 (disc)
 * Callee   : `sub_8144E0`, at 0x008144E0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 176 bytes at
 *            0x006CCA20 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6CCA20.c
 *     disc: match: 176 bytes at 0x6CCA20
 *
 * What the code does
 * ------------------
 * It tests `(p0 & 0x18000000) != 0`: when it holds, it does nothing more.
 * It calls `sub_6CD2D8`. It tests `(p0 & 0x24000000) == 0`: when it
 * holds, it tests again; otherwise it calls `sub_8144E0` and writes one
 * field.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * What is still a hypothesis
 * --------------------------
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_6CCA20_s0`, `struct sub_6CCA20_s1` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_6CCA20` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_6CCA20_s0;
struct sub_6CCA20_s1;
struct sub_6CCA20_s0 {
    unsigned int f_0;
};
struct sub_6CCA20_s1 {
    unsigned int f_0;
};

extern void sub_6CD2D8(int);
extern char *sub_8144E0(void);

void sub_6CCA20(int p0)
{
    if ((p0 & 0x18000000) != 0) {
        p0 = (p0 | 0x2000000);
    }
    sub_6CD2D8((int)p0);
    if ((p0 & 0x24000000) == 0) {
        if ((p0 & 0x18000000) != 0) {
            struct sub_6CCA20_s0 *r1 = sub_8144E0();
            r1->f_0 = -0x7FFEFFE4;
        }
    } else {
        struct sub_6CCA20_s1 *r2 = sub_8144E0();
        r2->f_0 = -0x7FFEFFE5;
    }
}
