/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls `sub_678518`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00671990
 * Extent   : 0x00671990 .. 0x00671A34 (164 bytes, 41 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_678518`, at 0x00678518 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 164 bytes at
 *            0x00671990 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_671990.c
 *     disc: match: 164 bytes at 0x671990
 *
 * What the code does
 * ------------------
 * It calls `sub_678518` and passes it four arguments: its first argument;
 * the 32-bit field at 0x28 of its first argument; a value computed from
 * the 16-bit field at 0x2C of its first argument; and a value computed
 * from its second argument. It writes a value computed from the result of
 * the first call, the 32-bit field at 0x14 of its first argument and the
 * 32-bit field at 0x28 of its first argument into the 32-bit field at
 * 0x14 of the object its first argument points to; it writes a value
 * computed from the result of the first call and its second argument into
 * the 32-bit field at 0x24 of the object its first argument points to; it
 * writes the result of the first call into the 32-bit field at 0x28 of
 * the object its first argument points to; it writes its second argument
 * into the 16-bit field at 0x2C of the object its first argument points
 * to.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callee is placed at the address the disc's own `bl` names, and the link
 * step applies the SDK's call rule.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The arguments of `sub_678518`.  The code hands it four, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9`, `r10` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_671990_s0` stands for what a pointer points to: only the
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
 * * The name.  `sub_671990` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_671990_s0;
struct sub_671990_s0 {
    char pad_0[0x14];
    unsigned int f_14;
    char pad_18[0xC];
    unsigned int f_24;
    unsigned int f_28;
    unsigned short f_2c;
};

extern unsigned int sub_678518(char *, char *, unsigned int, unsigned int);

void sub_671990(struct sub_671990_s0 *p0, int p1)
{
    unsigned int v0 = p0->f_28;
    unsigned int r0 =
        sub_678518(p0,
                   v0,
                   ((p0->f_2c * 0x18) & 0xFFFFFFF8),
                   ((p1 * 0x18) & 0xFFFFFFF8));
    p0->f_28 = r0;
    p0->f_14 = (r0 + (p0->f_14 - v0));
    p0->f_2c = p1;
    p0->f_24 = (r0 + ((p1 & 0xFFFF) * 0x18));
}
