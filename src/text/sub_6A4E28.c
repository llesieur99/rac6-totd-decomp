/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006A4E28
 * Extent   : 0x006A4E28 .. 0x006A4FCC (420 bytes, 105 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_5A6010`, at 0x005A6010 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AA5F0 (disc), the TOC entry it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 420 bytes at
 *            0x006A4E28 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008AA5F0.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callee at
 * its retail address, its TOC entry at the slot and the TOC base at the
 * disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6A4E28.c
 *     disc: match: 420 bytes at 0x6A4E28, and its TOC entries at 0x8AA5F0
 *
 * What the code does
 * ------------------
 * It calls `sub_5A6010` and passes it three arguments: the address of a
 * local of its frame; the address of a local of its frame; and the float
 * field at 0x4 of its first argument. It then calls `sub_5A6010` and
 * passes it three arguments: the address of a local of its frame; the
 * address of a local of its frame; and the float field at 0x8 of its
 * first argument. It writes a value into the 16-byte field at 0x0 of the
 * structure it returns.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callee is placed at the address the disc's own `bl` names, and the link
 * step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lfs f0,-0x586C(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds a constant is the constant
 * itself, so the literal of the source is checked bit for bit.
 *
 * The frame
 * ---------
 * The locals `l0`, `l1`, `l2` and `l3` are in the frame of 256 bytes,
 * above the 112 bytes it starts with - the link area and the parameter
 * area of the calls it makes - and below the registers it saves; the size
 * of the frame is the compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The returned structure.  The function returns `struct sub_6A4E28_s2`:
 *   GCC passes the address the caller receives it at as a hidden first
 *   argument, in `r3`, and gives that place to the local every `return`
 *   names.  It extends the address first and copies it back last, as the
 *   disc does; it extends one the function takes and returns last
 *   (docs/COMPILER.md, a structure returned in memory).  Its fields'
 *   types are those the code writes; its name is not known.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_6A4E28_s0`, `struct sub_6A4E28_s1`,
 *   `struct sub_6A4E28_s3`, `struct sub_6A4E28_s4`,
 *   `struct sub_6A4E28_s5`, `struct sub_6A4E28_vec4` stand for what a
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
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_6A4E28` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_6A4E28_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

static inline struct sub_6A4E28_vec4 sub_6A4E28_vec4(float x,
                                                     float y,
                                                     float z,
                                                     float w)
{
    struct sub_6A4E28_vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

struct sub_6A4E28_s0;
struct sub_6A4E28_s1;
struct sub_6A4E28_s2;
struct sub_6A4E28_s3;
struct sub_6A4E28_s4;
struct sub_6A4E28_s5;
struct sub_6A4E28_s0 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_6A4E28_s1 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_6A4E28_s2 {
    struct sub_6A4E28_vec4 f_0;
};
struct sub_6A4E28_s3 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_6A4E28_s4 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_6A4E28_s5 {
    float f_0;
    float f_4;
    float f_8;
};

extern void sub_5A6010(float *, float *, float);

struct sub_6A4E28_s2 sub_6A4E28(struct sub_6A4E28_s3 *p1,
                                struct sub_6A4E28_s4 *p2,
                                struct sub_6A4E28_s5 *p3)
{
    struct sub_6A4E28_s2 out;
    float l0;
    float l1;
    float l2;
    float l3;
    float v5 = p3->f_4;
    float v6 = p3->f_8;
    struct sub_6A4E28_s1 *q0 = (struct sub_6A4E28_s1 *)((char *)p3 + 0x20);
    struct sub_6A4E28_s0 *q1 = (struct sub_6A4E28_s0 *)((char *)p3 + 0x10);
    float v1 = q0->f_0;
    float v7 = q1->f_0;
    float v8 = q1->f_4;
    float v2 = q0->f_4;
    float v3 = q1->f_8;
    float v4 = p3->f_0;
    float v0 = q0->f_8;
    sub_5A6010(&l0, &l1, p1->f_4);
    sub_5A6010(&l2, &l3, p1->f_8);
    out.f_0 = sub_6A4E28_vec4((((v1 * ((p1->f_0 * l3) * l1)) + ((v4 * ((
        p1->f_0 * l3) * l0)) + (v7 * (p1->f_0 * l2)))) + p2->f_0), (((((
        p1->f_0 * l3) * l1) * v2) + ((v5 * ((p1->f_0 * l3) * l0)) + (v8 * (
        p1->f_0 * l2)))) + p2->f_4), (((v0 * ((p1->f_0 * l3) * l1)) + ((v6 * ((
        p1->f_0 * l3) * l0)) + (v3 * (p1->f_0 * l2)))) + p2->f_8), (p2->f_c +
        1.0f));
    return out;
}
