/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls `sub_103E0`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_1F87F8`
 * Address  : 0x001F87F8
 * Extent   : 0x001F87F8 .. 0x001F8890 (152 bytes, 38 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00895A2C, 0x00895A38 (disc),
 *            the slots of the two TOC entries it reads
 * Global   : `g_10063B30`, at 0x10063B30 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 152 bytes at
 *            0x001F87F8 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callee at
 * its retail address, its TOC entries at their slots and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_1F87F8.cpp
 *     disc: match: 152 bytes at 0x1F87F8, and its TOC entries at 0x895A2C,
 *       0x895A38
 *
 * What the code does
 * ------------------
 * It calls `sub_103E0` and writes six fields.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, the first time with
 * `lwz r6,0x5AF4(r2)`; they do not follow each other.  The compiler
 * writes a file's entries in the order of their first use, so other
 * functions of the game's file read the entries between them first.  The
 * base is the module descriptor's for this function - one of the disc's
 * three - and the gate checks it; each slot is the base plus a
 * displacement of the code, the `Slots` line.  The gate compiles the file
 * to the compiler's assembly, gives each entry (`.tc32`) a section of its
 * own, and links each at the slot of the `Slots` line that holds its
 * value on the disc, one slot each; the SDK's linker computes the
 * displacements from the base, which it takes 0x8000 past the start of
 * the output's `.got`.  The bytes of the entries are compared too: an
 * entry that holds the address of a global is relocated to the global,
 * which the link places at its disc address.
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
 *   wrote in `r5`, `r6`, `r7`, `r10` is its own.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_1F87F8_s0`, `struct sub_1F87F8_s1`,
 *   `struct sub_1F87F8_s2`, `struct sub_1F87F8_s3`,
 *   `struct sub_1F87F8_s4`, `struct sub_1F87F8_s5` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The globals.  Their types are not known: a global the code reaches by
 *   fields is declared as an array of the structure the code reaches,
 *   which places its first field at the global's address; `g_` and the
 *   address on the disc make their aliases.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_1F87F8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_1F87F8_s0;
struct sub_1F87F8_s1;
struct sub_1F87F8_s2;
struct sub_1F87F8_s3;
struct sub_1F87F8_s4;
struct sub_1F87F8_s5;
struct sub_1F87F8_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_1F87F8_s1 {
    unsigned char f_0;
};
struct sub_1F87F8_s2 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_1F87F8_s3 {
    char pad_0[0x1FB4];
    unsigned char f_1fb4;
};
struct sub_1F87F8_s4 {
    char pad_0[0x1DF1];
    unsigned char f_1df1;
};
struct sub_1F87F8_s5 {
    char pad_0[0x14];
    struct sub_1F87F8_s4 *f_14;
};

extern "C" {
extern struct sub_1F87F8_s1 g_10063B30[];
extern struct sub_1F87F8_s2 g_10731D00[];
extern void sub_103E0(void *, int);
}

extern "C" void sub_1F87F8(struct sub_1F87F8_s5 *p0)
{
    char *v0 = (char *)p0->f_14;
    struct sub_1F87F8_s0 *q0 = (struct sub_1F87F8_s0 *)(v0 + 0x1F7C);
    char *q1 = (char *)p0 + 0x24;
    q0->f_8 = 1;
    q0->f_0 = 0;
    q0->f_4 = g_10731D00->f_b4;
    g_10063B30->f_0 = 1;
    sub_103E0(q1, 0);
    char *q2 = (char *)p0 + 0x28;
    sub_103E0(q2, 0);
    struct sub_1F87F8_s3 *v1 = (struct sub_1F87F8_s3 *)p0->f_14;
    v1->f_1fb4 = 1;
    struct sub_1F87F8_s4 *v2 = p0->f_14;
    v2->f_1df1 = 1;
}
