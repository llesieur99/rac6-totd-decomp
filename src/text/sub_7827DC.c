/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls `sub_77DE90`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007827DC
 * Extent   : 0x007827DC .. 0x00782844 (104 bytes, 26 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_77DE90`, at 0x0077DE90 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 104 bytes at
 *            0x007827DC are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7827DC.c
 *     disc: match: 104 bytes at 0x7827DC
 *
 * What the code does
 * ------------------
 * It calls `sub_77DE90`, writes six fields and returns `r0`. It returns
 * an `unsigned long long`.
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
 * * The arguments of `sub_77DE90`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_7827DC_s0`, `struct sub_7827DC_s1`,
 *   `struct sub_7827DC_s2`, `struct sub_7827DC_s3` stand for what a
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
 * * The name.  `sub_7827DC` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_7827DC_s0;
struct sub_7827DC_s1;
struct sub_7827DC_s2;
struct sub_7827DC_s3;
struct sub_7827DC_s0 {
    unsigned int f_0;
    unsigned int f_4;
};
struct sub_7827DC_s1 {
    unsigned int f_0;
    unsigned int f_4;
    unsigned int f_8;
    unsigned int f_c;
};
struct sub_7827DC_s2 {
    unsigned int f_0;
};
struct sub_7827DC_s3 {
    unsigned int f_0;
};

extern unsigned long long sub_77DE90(char *, int);

unsigned long long sub_7827DC(struct sub_7827DC_s1 *p0,
                              struct sub_7827DC_s2 *p1,
                              int p2,
                              unsigned int p3,
                              struct sub_7827DC_s3 *p4,
                              unsigned int p5)
{
    unsigned int v0 = p1->f_0;
    unsigned int v1 = p4->f_0;
    char *q0 = (char *)p0 + 0x18;
    p0->f_0 = v0;
    p0->f_4 = v1;
    p0->f_8 = p5;
    p0->f_c = p3;
    unsigned long long r0 = sub_77DE90(q0, p2);
    struct sub_7827DC_s0 *q1 = (struct sub_7827DC_s0 *)((char *)p0 + 0x10);
    q1->f_0 = 0;
    q1->f_4 = 0;
    return r0;
}
