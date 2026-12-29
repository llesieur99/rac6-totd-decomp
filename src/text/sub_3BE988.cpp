/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with no tests: it writes five fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_3BE988`
 * Address  : 0x003BE988
 * Extent   : 0x003BE988 .. 0x003BE9FC (116 bytes, 29 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 116 bytes at
 *            0x003BE988 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_3BE988.cpp
 *     disc: match: 116 bytes at 0x3BE988
 *
 * What the code does
 * ------------------
 * It writes five fields.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends with the last of
 * its blocks, after the code of every test, and every byte of it is
 * compared.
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
 * * The arrays.  The code adds a sign-extended index to a base and keeps
 *   a displacement in the access: the element of an array member, which
 *   GCC adds to its base in 64 bits, where a pointer plus an integer is
 *   summed on 32 bits and extended again (`clrldi`).
 *   `struct sub_3BE988_a0`, `struct sub_3BE988_a1`,
 *   `struct sub_3BE988_a2`, `struct sub_3BE988_a3`,
 *   `struct sub_3BE988_a4`, `struct sub_3BE988_a5`,
 *   `struct sub_3BE988_a6`, `struct sub_3BE988_a7` stand for what holds
 *   the array: GCC keeps the part of a member's offset that is a multiple
 *   of 16 with the index and the rest in the displacement, so the offsets
 *   are chosen to give the disc's split (docs/COMPILER.md, an element of
 *   an array member); the array's length, and the layout around it, are
 *   not known, and `[1]` is written.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_3BE988_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_3BE988` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_3BE988_a0 {
    unsigned int f_0;
    char pad_4[0xC];
};
struct sub_3BE988_a1 {
    char pad_0[0x8];
    struct sub_3BE988_a0 a[1];
};
struct sub_3BE988_a2 {
    float f_0;
    char pad_4[0xC];
};
struct sub_3BE988_a3 {
    char pad_0[0xC];
    struct sub_3BE988_a2 a[1];
};
struct sub_3BE988_a4 {
    char pad_0[0x4];
    float f_4;
    char pad_8[0x8];
};
struct sub_3BE988_a5 {
    char pad_0[0xC];
    struct sub_3BE988_a4 a[1];
};
struct sub_3BE988_a6 {
    char pad_0[0x8];
    unsigned int f_8;
    char pad_c[0x4];
};
struct sub_3BE988_a7 {
    char pad_0[0xC];
    struct sub_3BE988_a6 a[1];
};

struct sub_3BE988_s0;
struct sub_3BE988_s0 {
    char pad_0[0x200];
    char *f_200;
};

extern "C" void sub_3BE988(struct sub_3BE988_s0 *p0,
                           unsigned int p1,
                           float f0,
                           float f1,
                           unsigned int p4)
{
    unsigned int v0 = (unsigned int)p0->f_200;
    ((struct sub_3BE988_a1 *)p0)->a[v0 + 13].f_0 = p1;
    unsigned int v1 = (unsigned int)p0->f_200;
    ((struct sub_3BE988_a3 *)p0)->a[v1 + 13].f_0 = f0;
    unsigned int v2 = (unsigned int)p0->f_200;
    ((struct sub_3BE988_a5 *)p0)->a[v2 + 13].f_4 = f1;
    unsigned int v3 = (unsigned int)p0->f_200;
    ((struct sub_3BE988_a7 *)p0)->a[v3 + 13].f_8 = p4;
    char *v4 = p0->f_200;
    p0->f_200 = (v4 + 0x1);
}
