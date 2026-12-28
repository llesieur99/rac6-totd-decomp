/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_12B9E8`
 * Address  : 0x0012B9E8
 * Extent   : 0x0012B9E8 .. 0x0012BAE4 (252 bytes, 63 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Callee   : `sub_10770`, at 0x00010770 (disc)
 * Callee   : `sub_10F50`, at 0x00010F50 (disc)
 * Callee   : `sub_12980`, at 0x00012980 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00891E5C, 0x00891E60 (disc),
 *            the slots of the two TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 252 bytes at
 *            0x0012B9E8 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at their slots and the TOC base
 * at the disc's; the code is compared with the disc's bytes, and so are
 * the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_12B9E8.cpp
 *     disc: match: 252 bytes at 0x12B9E8, and its TOC entries at 0x891E5C,
 *       0x891E60
 *
 * What the code does
 * ------------------
 * It calls `sub_10F50`. It tests `v3->f_50 != 0xFFFF`: when it holds, it
 * calls `sub_10770` and `sub_12980`. It calls `sub_103E0` and writes four
 * fields.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, the first time with
 * `lfs f0,0x1F28(r2)`; they follow each other, but the code first reads
 * them in another order than the disc lays them.  The compiler writes a
 * file's entries in the order of their first use, so another function of
 * the game's file reads one of them first, or the compiler's order of
 * their first use is not the code's.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * each slot is the base plus a displacement of the code, the `Slots`
 * line.  The gate compiles the file to the compiler's assembly, gives
 * each entry (`.tc32`) a section of its own, and links each at the slot
 * of the `Slots` line that holds its value on the disc, one slot each;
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
 * * The arguments of `sub_103E0`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9`, `r10` is its own.
 * * The arguments of `sub_10770`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9`, `r10` is its own.
 * * The arguments of `sub_10F50`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r5` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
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
 *   `struct sub_12B9E8_s0`, `struct sub_12B9E8_s1`,
 *   `struct sub_12B9E8_s2`, `struct sub_12B9E8_s3`,
 *   `struct sub_12B9E8_s4`, `struct sub_12B9E8_s5`,
 *   `struct sub_12B9E8_s6`, `struct sub_12B9E8_s7`,
 *   `struct sub_12B9E8_s8`, `struct sub_12B9E8_s9` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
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
 * * The name.  `sub_12B9E8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_12B9E8_s0;
struct sub_12B9E8_s1;
struct sub_12B9E8_s2;
struct sub_12B9E8_s3;
struct sub_12B9E8_s4;
struct sub_12B9E8_s5;
struct sub_12B9E8_s6;
struct sub_12B9E8_s7;
struct sub_12B9E8_s8;
struct sub_12B9E8_s9;
struct sub_12B9E8_s0 {
    char pad_0[0x64];
    unsigned int f_64;
};
struct sub_12B9E8_s1 {
    char pad_0[0x214];
    float f_214;
    float f_218;
};
struct sub_12B9E8_s2 {
    char pad_0[0x14];
    struct sub_12B9E8_s0 *f_14;
};
struct sub_12B9E8_s3 {
    char pad_0[0x14];
    struct sub_12B9E8_s7 *f_14;
};
struct sub_12B9E8_s4 {
    char pad_0[0x550];
    unsigned int f_550;
};
struct sub_12B9E8_s5 {
    char pad_0[0x550];
    struct sub_12B9E8_s1 *f_550;
};
struct sub_12B9E8_s6 {
    char pad_0[0x4C0];
    unsigned char f_4c0;
};
struct sub_12B9E8_s7 {
    char pad_0[0x50];
    unsigned short f_50;
    char pad_52[0x2];
    struct sub_12B9E8_s8 *f_54;
    char pad_58[0x28];
    unsigned int f_80;
    unsigned int f_84;
    unsigned int f_88;
    char pad_8c[0xC];
    unsigned int f_98;
    char pad_9c[0x34];
    float f_d0;
};
struct sub_12B9E8_s8 {
    char pad_0[0x48];
    unsigned int f_48;
    unsigned int f_4c;
};
struct sub_12B9E8_s9 {
    char pad_0[0x10];
    struct sub_12B9E8_s3 *f_10;
};

extern "C" {
extern void sub_103E0(void *, int);
extern void sub_10770(unsigned int, unsigned int, unsigned int);
extern void sub_10F50(unsigned int);
extern void sub_12980(unsigned int,
                      unsigned int,
                      unsigned int,
                      unsigned int,
                      void *,
                      void *,
                      float,
                      unsigned int);
}

extern "C" void sub_12B9E8(struct sub_12B9E8_s9 *p0)
{
    struct sub_12B9E8_s2 *v0 = (struct sub_12B9E8_s2 *)p0->f_10;
    struct sub_12B9E8_s0 *v1 = v0->f_14;
    sub_10F50(v1->f_64);
    struct sub_12B9E8_s3 *v2 = p0->f_10;
    struct sub_12B9E8_s7 *v3 = v2->f_14;
    if (v3->f_50 != 0xFFFF) {
        sub_10770(v3->f_80, v3->f_84, v3->f_88);
        struct sub_12B9E8_s8 *v4 = v3->f_54;
        char *q0 = (char *)v3 + 0x30;
        sub_12980(v3->f_80,
                  v4->f_48,
                  v3->f_88,
                  v4->f_4c,
                  v3,
                  q0,
                  v3->f_d0,
                  v3->f_98);
    }
    struct sub_12B9E8_s4 *v5 = (struct sub_12B9E8_s4 *)p0->f_10;
    char *q1 = (char *)p0 + 0x50A0;
    v5->f_550 = (unsigned int)((char *)v5 + 0x5C0);
    struct sub_12B9E8_s5 *v6 = (struct sub_12B9E8_s5 *)p0->f_10;
    struct sub_12B9E8_s1 *v7 = v6->f_550;
    v7->f_214 = -25.0f;
    v7->f_218 = -50.0f;
    struct sub_12B9E8_s6 *v8 = (struct sub_12B9E8_s6 *)p0->f_10;
    v8->f_4c0 = 1;
    sub_103E0(q1, 0);
}
