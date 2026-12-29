/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls `sub_63C200`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_63CD08`
 * Address  : 0x0063CD08
 * Extent   : 0x0063CD08 .. 0x0063CD74 (108 bytes, 27 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_63C200`, at 0x0063C200 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 108 bytes at
 *            0x0063CD08 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_63CD08.cpp
 *     disc: match: 108 bytes at 0x63CD08
 *
 * What the code does
 * ------------------
 * It calls `sub_63C200` and passes it its first argument. It writes five
 * fields, at offsets from 0x10 to 0x7C of three objects.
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
 * * The language.  The file is C++, as the game's own files are where
 *   this function lies: classes and their destructors are found all
 *   around it, and the source names the executable keeps end in `.cpp`.
 *   The code does not show it: the same statements in C give the same
 *   bytes (docs/COMPILER.md, the language of the game's files).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime, and `-ffunction-sections` places the function; neither is
 *   measured on the code.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_63CD08_s0`, `struct sub_63CD08_s1`,
 *   `struct sub_63CD08_s2` stand for what a pointer points to: only the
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
 * * The name.  `sub_63CD08` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_63CD08_s0;
struct sub_63CD08_s1;
struct sub_63CD08_s2;
struct sub_63CD08_s0 {
    char pad_0[0x10];
    unsigned int f_10;
    int f_14;
};
struct sub_63CD08_s1 {
    char pad_0[0x5C];
    int f_5c;
    unsigned int f_60;
};
struct sub_63CD08_s2 {
    char pad_0[0x74];
    float f_74;
    char pad_78[0x4];
    float f_7c;
};

extern "C" {
extern char *sub_63C200(void *);
}

extern "C" void sub_63CD08(struct sub_63CD08_s2 *p0)
{
    struct sub_63CD08_s1 *r0 = (struct sub_63CD08_s1 *)(sub_63C200(p0));
    struct sub_63CD08_s0 *q0 = (struct sub_63CD08_s0 *)((char *)r0 + 0x14);
    unsigned int t0 = q0->f_10;
    q0->f_10 = q0->f_14;
    q0->f_14 = t0;
    int t2 = r0->f_5c;
    r0->f_5c = r0->f_60;
    r0->f_60 = t2;
    p0->f_7c = (p0->f_74 - p0->f_7c);
}
