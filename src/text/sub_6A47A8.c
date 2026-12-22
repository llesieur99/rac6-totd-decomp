/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006A47A8
 * Extent   : 0x006A47A8 .. 0x006A4840 (152 bytes, 38 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_5A6010`, at 0x005A6010 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 152 bytes at
 *            0x006A47A8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6A47A8.c
 *     disc: match: 152 bytes at 0x6A47A8
 *
 * What the code does
 * ------------------
 * It calls `sub_5A6010` and passes it three arguments: the address of a
 * local of its frame; the address of a local of its frame; and the float
 * field at 0x4 of its first argument. It then calls `sub_5A6010` and
 * passes it three arguments: the address of a local of its frame; the
 * address of a local of its frame; and the float field at 0x8 of its
 * first argument. It writes a value computed from the float field at 0x0
 * of its first argument and a local of its frame into the float field at
 * 0x0 of the structure it returns; it writes a value computed from the
 * float field at 0x0 of its first argument and a local of its frame into
 * the float field at 0x4 of the structure it returns; it writes a value
 * computed from the float field at 0x0 of its first argument and a local
 * of its frame into the float field at 0x8 of the structure it returns;
 * it writes 0 into the 32-bit field at 0xC of the structure it returns.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callee is placed at the address the disc's own `bl` names, and the link
 * step applies the SDK's call rule.
 *
 * The frame
 * ---------
 * The locals `l0`, `l1`, `l2` and `l3` are in the frame of 160 bytes,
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
 * * The returned structure.  The function returns
 *   `struct sub_6A47A8_vec4`: GCC passes the address the caller receives
 *   it at as a hidden first argument, in `r3`, and gives that place to
 *   the local every `return` names.  It extends the address first and
 *   copies it back last, as the disc does; it extends one the function
 *   takes and returns last (docs/COMPILER.md, a structure returned in
 *   memory).  Its fields' types are those the code writes; its name is
 *   not known.
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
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
 * * The name.  `sub_6A47A8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_6A47A8_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

extern void sub_5A6010(float *, float *, float);

struct sub_6A47A8_vec4 sub_6A47A8(char *p1)
{
    struct sub_6A47A8_vec4 out;
    float l0;
    float l1;
    float l2;
    float l3;
    sub_5A6010(&l0, &l1, *(const float *)(p1 + 0x4));
    sub_5A6010(&l2, &l3, *(const float *)(p1 + 0x8));
    out.w = 0;
    out.z = ((*(const float *)p1 * l3) * l1);
    out.y = (*(const float *)p1 * l2);
    out.x = ((*(const float *)p1 * l3) * l0);
    return out;
}
