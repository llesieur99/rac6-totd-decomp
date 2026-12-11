/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls `sub_668E50` and `sub_668680`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00747890
 * Extent   : 0x00747890 .. 0x007478F0 (96 bytes, 24 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_668680`, at 0x00668680 (disc)
 * Callee   : `sub_668E50`, at 0x00668E50 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O1 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 96 bytes at
 *            0x00747890 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_747890.c
 *     disc: match: 96 bytes at 0x747890
 *
 * What the code does
 * ------------------
 * It calls `sub_668E50` and `sub_668680` and writes four fields.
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
 * * The level.  Only `-O1` gives these bytes: the same source at `-O2`
 *   fails (docs/COMPILER.md, the optimisation level is a property of the
 *   file).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_747890_s0`, `struct sub_747890_s1`,
 *   `struct sub_747890_s2` stand for what a pointer points to: only the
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
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_747890` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_747890_s0;
struct sub_747890_s1;
struct sub_747890_s2;
struct sub_747890_s0 {
    unsigned int f_0;
};
struct sub_747890_s1 {
    struct sub_747890_s0 *f_0;
    unsigned int f_4;
    unsigned int f_8;
    unsigned char f_c;
};
struct sub_747890_s2 {
    unsigned int f_0;
};

extern unsigned int sub_668680(unsigned int);
extern void sub_668E50(unsigned int, int, int);

void sub_747890(struct sub_747890_s1 *p0,
                struct sub_747890_s2 *p1,
                int p2,
                int p3,
                unsigned char p4)
{
    p0->f_0 = p1;
    p0->f_4 = 6;
    p0->f_c = p4;
    sub_668E50(p1->f_0, p2, p3);
    struct sub_747890_s0 *v0 = p0->f_0;
    unsigned int r1 = sub_668680(v0->f_0);
    p0->f_8 = r1;
}
