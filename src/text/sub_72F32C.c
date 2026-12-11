/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls `sub_72EFDC` and `sub_733728`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0072F32C
 * Extent   : 0x0072F32C .. 0x0072F3B8 (140 bytes, 35 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_72EFDC`, at 0x0072EFDC (disc)
 * Callee   : `sub_733728`, at 0x00733728 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O1 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 140 bytes at
 *            0x0072F32C are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_72F32C.c
 *     disc: match: 140 bytes at 0x72F32C
 *
 * What the code does
 * ------------------
 * It calls `sub_72EFDC` and `sub_733728` and writes five fields.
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
 *   `struct sub_72F32C_s0`, `struct sub_72F32C_s1` stand for what a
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_72F32C` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_72F32C_s0;
struct sub_72F32C_s1;
struct sub_72F32C_s0 {
    unsigned int f_0;
    unsigned int f_4;
    unsigned int f_8;
    char pad_c[0x6C];
    unsigned int f_78;
    unsigned char f_7c;
};
struct sub_72F32C_s1 {
    unsigned int f_0;
    unsigned int f_4;
    unsigned int f_8;
    char pad_c[0x6C];
    unsigned int f_78;
    unsigned char f_7c;
};

extern void sub_72EFDC(char *, char *);
extern void sub_733728(char *, char *);

void sub_72F32C(struct sub_72F32C_s0 *p0, struct sub_72F32C_s1 *p1)
{
    p0->f_0 = p1->f_0;
    p0->f_4 = p1->f_4;
    p0->f_8 = p1->f_8;
    char *q0 = (char *)p0 + 0xC;
    char *q1 = (char *)p1 + 0xC;
    sub_72EFDC(q0, q1);
    char *q2 = (char *)p0 + 0x28;
    char *q3 = (char *)p1 + 0x28;
    sub_733728(q2, q3);
    p0->f_78 = p1->f_78;
    p0->f_7c = p1->f_7c;
}
