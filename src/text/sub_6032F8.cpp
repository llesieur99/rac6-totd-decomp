/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls `sub_602C90` and `sub_6050F8`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_6032F8`
 * Address  : 0x006032F8
 * Extent   : 0x006032F8 .. 0x0060336C (116 bytes, 29 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_602C90`, at 0x00602C90 (disc)
 * Callee   : `sub_6050F8`, at 0x006050F8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 116 bytes at
 *            0x006032F8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6032F8.cpp
 *     disc: match: 116 bytes at 0x6032F8
 *
 * What the code does
 * ------------------
 * It calls `sub_602C90` and `sub_6050F8` and writes five fields.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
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
 * * The arguments of `sub_602C90`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_6032F8_s0`, `struct sub_6032F8_s1`,
 *   `struct sub_6032F8_s2`, `struct sub_6032F8_s3` stand for what a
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
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_6032F8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_6032F8_s0;
struct sub_6032F8_s1;
struct sub_6032F8_s2;
struct sub_6032F8_s3;
struct sub_6032F8_s0 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_6032F8_s1 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_6032F8_s2 {
    char pad_0[0x100];
    unsigned int f_100;
    char pad_104[0x3F];
    unsigned char f_143;
};
struct sub_6032F8_s3 {
    char pad_0[0x210];
    unsigned int f_210;
};

extern "C" {
extern char *sub_602C90(void *);
extern char *sub_6050F8(void *);
}

extern "C" void sub_6032F8(struct sub_6032F8_s2 *p0, struct sub_6032F8_s3 *p1)
{
    p0->f_100 = (unsigned int)p1;
    p0->f_143 = p1->f_210;
    char *r0 = sub_602C90(p1);
    char *r1 = sub_6050F8(r0);
    struct sub_6032F8_s1 *q0 = (struct sub_6032F8_s1 *)((char *)p0 + 0xD0);
    struct sub_6032F8_s0 *q1 = (struct sub_6032F8_s0 *)(r1 + 0x20);
    q0->f_0 = q1->f_0;
    q0->f_4 = q1->f_4;
    q0->f_8 = q1->f_8;
}
