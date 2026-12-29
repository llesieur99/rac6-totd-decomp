/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_129360`
 * Address  : 0x00129360
 * Extent   : 0x00129360 .. 0x001293F4 (148 bytes, 37 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Callee   : `sub_10F50`, at 0x00010F50 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x00891DF4 (disc), the first of the three TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 148 bytes at
 *            0x00129360 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x00891DF4.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_129360.cpp
 *     disc: match: 148 bytes at 0x129360, and its TOC entries at 0x891DF4
 *
 * What the code does
 * ------------------
 * It calls `sub_10F50` and passes it the 32-bit field at 0x64 of the
 * object pointed to by the pointer at 0x14 of the object pointed to by
 * the pointer at 0x10 of its first argument. It writes 1 into the byte at
 * 0x4C0 of the object pointed to by the pointer at 0x10 of its first
 * argument. It then calls `sub_103E0` and passes it two arguments: the
 * address 0x50C0 bytes into its first argument and 0. It writes the float
 * constant 1.0 into the float field at 0x14C of the object pointed to by
 * the pointer at 0x14 of the object pointed to by the pointer at 0x10 of
 * its first argument; it writes the float constant -25.0 into the float
 * field at 0x214 of the object pointed to by the pointer at 0x550 of the
 * object pointed to by the pointer at 0x10 of its first argument; it
 * writes the float constant -50.0 into the float field at 0x218 of the
 * object pointed to by the pointer at 0x550 of the object pointed to by
 * the pointer at 0x10 of its first argument; it writes the pointer at
 * 0x10 of its first argument, advanced by 0x5C0 into the 32-bit field at
 * 0x550 of the object pointed to by the pointer at 0x10 of its first
 * argument.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads three entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lfs f12,0x1EBC(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes three four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds a constant is the
 * constant itself, so the literal of the source is checked bit for bit.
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
 * * The arguments of `sub_103E0`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r7`, `r8` is its own.
 * * The arguments of `sub_10F50`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_129360_s0`, `struct sub_129360_s1`,
 *   `struct sub_129360_s2`, `struct sub_129360_s3`,
 *   `struct sub_129360_s4`, `struct sub_129360_s5`,
 *   `struct sub_129360_s6`, `struct sub_129360_s7`,
 *   `struct sub_129360_s8` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_129360` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_129360_s0;
struct sub_129360_s1;
struct sub_129360_s2;
struct sub_129360_s3;
struct sub_129360_s4;
struct sub_129360_s5;
struct sub_129360_s6;
struct sub_129360_s7;
struct sub_129360_s8;
struct sub_129360_s0 {
    char pad_0[0x64];
    unsigned int f_64;
};
struct sub_129360_s1 {
    char pad_0[0x214];
    float f_214;
    float f_218;
};
struct sub_129360_s2 {
    char pad_0[0x14C];
    float f_14c;
};
struct sub_129360_s3 {
    char pad_0[0x14];
    struct sub_129360_s0 *f_14;
};
struct sub_129360_s4 {
    char pad_0[0x4C0];
    unsigned char f_4c0;
};
struct sub_129360_s5 {
    char pad_0[0x550];
    unsigned int f_550;
};
struct sub_129360_s6 {
    char pad_0[0x550];
    struct sub_129360_s1 *f_550;
};
struct sub_129360_s7 {
    char pad_0[0x14];
    struct sub_129360_s2 *f_14;
};
struct sub_129360_s8 {
    char pad_0[0x10];
    struct sub_129360_s3 *f_10;
};

extern "C" {
extern void sub_103E0(void *, int);
extern void sub_10F50(unsigned int);
}

extern "C" void sub_129360(struct sub_129360_s8 *p0)
{
    struct sub_129360_s3 *v0 = p0->f_10;
    struct sub_129360_s0 *v1 = v0->f_14;
    sub_10F50(v1->f_64);
    struct sub_129360_s4 *v2 = (struct sub_129360_s4 *)p0->f_10;
    char *q0 = (char *)p0 + 0x50C0;
    v2->f_4c0 = 1;
    sub_103E0(q0, 0);
    struct sub_129360_s5 *v3 = (struct sub_129360_s5 *)p0->f_10;
    v3->f_550 = (unsigned int)((char *)v3 + 0x5C0);
    struct sub_129360_s6 *v4 = (struct sub_129360_s6 *)p0->f_10;
    struct sub_129360_s1 *v5 = v4->f_550;
    v5->f_214 = -25.0f;
    v5->f_218 = -50.0f;
    struct sub_129360_s7 *v6 = (struct sub_129360_s7 *)p0->f_10;
    struct sub_129360_s2 *v7 = v6->f_14;
    v7->f_14c = 1.0f;
}
