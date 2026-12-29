/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_1D1308`
 * Address  : 0x001D1308
 * Extent   : 0x001D1308 .. 0x001D1394 (140 bytes, 35 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 140 bytes at
 *            0x001D1308 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_1D1308.cpp
 *     disc: match: 140 bytes at 0x1D1308
 *
 * What the code does
 * ------------------
 * It calls `sub_103E0` and passes it two arguments: the address 0xD6
 * bytes into its first argument and 1. It then calls `sub_103E0` and
 * passes it two arguments: the address 0xDA bytes into its first argument
 * and 1. It then calls `sub_103E0` and passes it two arguments: the
 * address 0xDE bytes into its first argument and 1. It writes six fields,
 * at offsets from 0xE4 to 0x109 of the object its first argument points
 * to.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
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
 *   `struct sub_1D1308_s0` stands for what a pointer points to: only the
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
 * * The name.  `sub_1D1308` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_1D1308_s0;
struct sub_1D1308_s0 {
    char pad_0[0xE4];
    unsigned int f_e4;
    char pad_e8[0x18];
    unsigned char f_100;
    unsigned char f_101;
    char pad_102[0x2];
    float f_104;
    unsigned char f_108;
    unsigned char f_109;
};

extern "C" {
extern void sub_103E0(void *, int);
}

extern "C" void sub_1D1308(struct sub_1D1308_s0 *p0)
{
    char *q0 = (char *)p0 + 0xD6;
    sub_103E0(q0, 1);
    char *q1 = (char *)p0 + 0xDA;
    sub_103E0(q1, 1);
    char *q2 = (char *)p0 + 0xDE;
    sub_103E0(q2, 1);
    p0->f_104 = 0.0f;
    p0->f_108 = 0;
    p0->f_101 = 0;
    p0->f_100 = 0;
    p0->f_e4 = 0;
    p0->f_109 = 1;
}
