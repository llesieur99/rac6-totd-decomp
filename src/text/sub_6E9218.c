/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls `sub_6E6410`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006E9218
 * Extent   : 0x006E9218 .. 0x006E927C (100 bytes, 25 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_6E6410`, at 0x006E6410 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 100 bytes at
 *            0x006E9218 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6E9218.c
 *     disc: match: 100 bytes at 0x6E9218
 *
 * What the code does
 * ------------------
 * It calls `sub_6E6410`.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.
 *
 * What is still a hypothesis
 * --------------------------
 * * The arguments of `sub_6E6410`.  The code hands it seven, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r10` is its own.
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_6E9218_s0`, `struct sub_6E9218_s1`,
 *   `struct sub_6E9218_s2` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_6E9218` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_6E9218_s0;
struct sub_6E9218_s1;
struct sub_6E9218_s2;
struct sub_6E9218_s0 {
    char pad_0[0x34];
    unsigned int f_34;
};
struct sub_6E9218_s1 {
    unsigned int f_0;
    char pad_4[0x104];
    struct sub_6E9218_s0 *f_108;
};
struct sub_6E9218_s2 {
    unsigned int f_0;
};

extern void sub_6E6410(unsigned int, int, int, int, int, int, int);

void sub_6E9218(struct sub_6E9218_s1 *p0, int p1, struct sub_6E9218_s2 *p2)
{
    struct sub_6E9218_s0 *v0 = p0->f_108;
    sub_6E6410(*(const unsigned int *)((v0->f_34
            + (p2->f_0 & 0xFFFFFF))), (int)*(const unsigned int *)((v0->f_34
                    + (p2->f_0 & 0xFFFFFF))
                            + 0x4), (int)p0->f_0, (int)((v0->f_34
                                    + (p2->f_0 & 0xFFFFFF))
                                            + 8), (int)p0, 0, 0);
}
