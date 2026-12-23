/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls `sub_76D0F0`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007741AC
 * Extent   : 0x007741AC .. 0x00774210 (100 bytes, 25 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_76D0F0`, at 0x0076D0F0 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 100 bytes at
 *            0x007741AC are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7741AC.c
 *     disc: match: 100 bytes at 0x7741AC
 *
 * What the code does
 * ------------------
 * It writes seven fields, at offsets from 0x-20 to 0x18 of three objects.
 * It calls `sub_76D0F0` and passes it four arguments: the address 0x8
 * bytes into its first argument; 0; 0x400; and the address of a local of
 * its frame.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callee is placed at the address the disc's own `bl` names, and the link
 * step applies the SDK's call rule.
 *
 * The frame
 * ---------
 * The local `l0` is in the frame of 144 bytes, above the 112 bytes it
 * starts with - the link area and the parameter area of the calls it
 * makes - and below the registers it saves; the size of the frame is the
 * compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The arguments of `sub_76D0F0`.  The code hands it four, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9`, `r10` is its own.
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_7741AC_l0`, `struct sub_7741AC_s0`,
 *   `struct sub_7741AC_s1` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_7741AC` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_7741AC_l0 {
    unsigned int f_0;
    char pad_4[28];
};

struct sub_7741AC_s0;
struct sub_7741AC_s1;
struct sub_7741AC_s0 {
    char pad_0[0x4];
    unsigned int f_4;
    unsigned int f_8;
    unsigned int f_c;
};
struct sub_7741AC_s1 {
    unsigned int f_0;
    unsigned int f_4;
    char pad_8[0x10];
    unsigned int f_18;
};

extern void sub_76D0F0(char *, int, int, struct sub_7741AC_l0 *);

void sub_7741AC(struct sub_7741AC_s1 *p0)
{
    struct sub_7741AC_l0 l0;
    struct sub_7741AC_s0 *q0 = (struct sub_7741AC_s0 *)((char *)p0 + 0x8);
    q0->f_4 = 0;
    p0->f_18 = 0;
    p0->f_0 = 0;
    p0->f_4 = -1;
    q0->f_8 = 0;
    q0->f_c = 0;
    l0.f_0 = 0;
    sub_76D0F0(q0, 0, 0x400, &l0);
}
