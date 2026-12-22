/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls `sub_6A09A0`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006C73A8
 * Extent   : 0x006C73A8 .. 0x006C7470 (200 bytes, 50 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_6A09A0`, at 0x006A09A0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 200 bytes at
 *            0x006C73A8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6C73A8.c
 *     disc: match: 200 bytes at 0x6C73A8
 *
 * What the code does
 * ------------------
 * It calls `sub_6A09A0` and writes four fields.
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
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The arguments of `sub_6A09A0`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r7`, `r8`, `r9`, `r10` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_6C73A8_s0`, `struct sub_6C73A8_v0`,
 *   `struct sub_6C73A8_vec4` stand for what a pointer points to: only the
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
 * * The name.  `sub_6C73A8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_6C73A8_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

static inline struct sub_6C73A8_vec4 sub_6C73A8_vec4(float x,
                                                     float y,
                                                     float z,
                                                     float w)
{
    struct sub_6C73A8_vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

struct sub_6C73A8_v0 {
    char pad_0[0x10];
    struct sub_6C73A8_vec4 f_10;
    struct sub_6C73A8_vec4 f_20;
};

struct sub_6C73A8_s0;
struct sub_6C73A8_s0 {
    struct sub_6C73A8_vec4 f_0;
    struct sub_6C73A8_vec4 f_10;
    struct sub_6C73A8_vec4 f_20;
    char pad_30[0xC];
    unsigned int f_3c;
};

extern void sub_6A09A0(char *);

void sub_6C73A8(struct sub_6C73A8_s0 *p0)
{
    char *q0 = (char *)p0 + 0x30;
    p0->f_0 = sub_6C73A8_vec4(0.0f, 0.0f, 0.0f, 0.0f);
    p0->f_10 = sub_6C73A8_vec4(0.0f, 0.0f, 0.0f, 0.0f);
    p0->f_20 = sub_6C73A8_vec4(0.0f, 0.0f, 0.0f, 0.0f);
    sub_6A09A0(q0);
    p0->f_3c = 0;
}
