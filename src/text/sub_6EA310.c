/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls `sub_6E3444`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006EA310
 * Extent   : 0x006EA310 .. 0x006EA390 (128 bytes, 32 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_6E3444`, at 0x006E3444 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 128 bytes at
 *            0x006EA310 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6EA310.c
 *     disc: match: 128 bytes at 0x6EA310
 *
 * What the code does
 * ------------------
 * It calls `sub_6E3444` and returns `0`. It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.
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
 * * The arguments of `sub_6E3444`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9`, `r10` is its own.
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_6EA310_l0`, `struct sub_6EA310_s0`,
 *   `struct sub_6EA310_s1`, `struct sub_6EA310_s2` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_6EA310` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_6EA310_l0 {
    unsigned int f_0;
    unsigned int f_4;
    unsigned int f_8;
    unsigned int f_c;
    unsigned int f_10;
    unsigned int f_14;
};

struct sub_6EA310_s0;
struct sub_6EA310_s1;
struct sub_6EA310_s2;
struct sub_6EA310_s0 {
    char pad_0[0x34];
    unsigned int f_34;
};
struct sub_6EA310_s1 {
    char pad_0[0x108];
    struct sub_6EA310_s0 *f_108;
};
struct sub_6EA310_s2 {
    unsigned int f_0;
};

extern void sub_6E3444(int, struct sub_6EA310_l0 *);

int sub_6EA310(struct sub_6EA310_s1 *p0, int p1, struct sub_6EA310_s2 *p2)
{
    struct sub_6EA310_l0 l0;
    struct sub_6EA310_s0 *v0 = p0->f_108;
    unsigned int v1 = p2->f_0;
    unsigned int v2 = v0->f_34;
    unsigned short v3 =
        *(const unsigned short *)((v2 + (v1 & 0xFFFFFF)) + 0x2);
    unsigned short v4 = *(const unsigned short *)((v2 + (v1 & 0xFFFFFF)));
    l0.f_0 = (short)v3;
    unsigned int v5 = *(const unsigned int *)((v2 + (v1 & 0xFFFFFF)) + 0x4);
    l0.f_4 = v5;
    unsigned int v6 = *(const unsigned int *)((v2 + (v1 & 0xFFFFFF)) + 0x8);
    l0.f_8 = v6;
    unsigned int v7 = *(const unsigned int *)((v2 + (v1 & 0xFFFFFF)) + 0xC);
    l0.f_c = v7;
    unsigned int v8 = *(const unsigned int *)((v2 + (v1 & 0xFFFFFF)) + 0x10);
    l0.f_14 = 0x10000;
    l0.f_10 = v8;
    sub_6E3444((short)v4, &l0);
    return 0;
}
