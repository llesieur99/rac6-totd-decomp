/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_66938`
 * Address  : 0x00066938
 * Extent   : 0x00066938 .. 0x00066A68 (304 bytes, 76 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_10770`, at 0x00010770 (disc)
 * Callee   : `sub_12980`, at 0x00012980 (disc)
 * Callee   : `sub_13B10`, at 0x00013B10 (disc)
 * Callee   : `sub_61D78`, at 0x00061D78 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x0088A8E8 (disc), the TOC entry it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 304 bytes at
 *            0x00066938 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x0088A8E8.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_66938.cpp
 *     disc: match: 304 bytes at 0x66938, and its TOC entries at 0x88A8E8
 *
 * What the code does
 * ------------------
 * It calls `sub_61D78` and `sub_13B10` and writes four fields. It tests
 * `v6->f_50 != 0xFFFF`: when it holds, it calls `sub_10770` and
 * `sub_12980`. It writes three fields.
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
 * The function reads one entry of the TOC, the first time with
 * `lfs f0,-0x5650(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds a constant is the constant
 * itself, so the literal of the source is checked bit for bit.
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
 * * The arguments of `sub_10770`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r7`, `r8`, `r9`, `r10` is its own.
 * * The arguments of `sub_61D78`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_66938_s0`, `struct sub_66938_s1`, `struct sub_66938_s2`,
 *   `struct sub_66938_s3`, `struct sub_66938_s4`, `struct sub_66938_s5`,
 *   `struct sub_66938_s6`, `struct sub_66938_s7`, `struct sub_66938_s8`
 *   stand for what a pointer points to: only the fields the code reaches
 *   are written, at their offsets, named by them, with padding between
 *   them; the rest of the layout is unknown.  The code reaches the fields
 *   through the structure because the compiler then keeps each field's
 *   offset in the load or store that uses it, as the disc does; a byte
 *   pointer plus an offset makes it compute the address apart when the
 *   code reaches the same field twice.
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
 * * The name.  `sub_66938` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_66938_s0;
struct sub_66938_s1;
struct sub_66938_s2;
struct sub_66938_s3;
struct sub_66938_s4;
struct sub_66938_s5;
struct sub_66938_s6;
struct sub_66938_s7;
struct sub_66938_s8;
struct sub_66938_s0 {
    unsigned char f_0;
};
struct sub_66938_s1 {
    char pad_0[0x68];
    unsigned int f_68;
};
struct sub_66938_s2 {
    char pad_0[0x6C];
    struct sub_66938_s0 *f_6c;
};
struct sub_66938_s3 {
    char pad_0[0x54];
    struct sub_66938_s1 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_66938_s4 {
    char pad_0[0x118];
    unsigned long long f_118;
};
struct sub_66938_s5 {
    char pad_0[0x54];
    struct sub_66938_s2 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_66938_s6 {
    char pad_0[0x50];
    unsigned short f_50;
    char pad_52[0x2];
    struct sub_66938_s7 *f_54;
    char pad_58[0x28];
    unsigned int f_80;
    unsigned int f_84;
    unsigned int f_88;
    char pad_8c[0xC];
    unsigned int f_98;
    char pad_9c[0x34];
    float f_d0;
};
struct sub_66938_s7 {
    char pad_0[0x48];
    unsigned int f_48;
    unsigned int f_4c;
};
struct sub_66938_s8 {
    char pad_0[0x14];
    struct sub_66938_s6 *f_14;
    char pad_18[0x110];
    float f_128;
    char pad_12c[0xC];
    unsigned char f_138;
    unsigned char f_139;
    unsigned char f_13a;
};

extern "C" {
extern void sub_10770(unsigned int, unsigned int, unsigned int);
extern void sub_12980(unsigned int,
                      unsigned int,
                      unsigned int,
                      unsigned int,
                      void *,
                      void *,
                      float,
                      unsigned int);
extern void sub_13B10(void *);
extern void sub_61D78(void *);
}

extern "C" void sub_66938(struct sub_66938_s8 *p0)
{
    p0->f_13a = 1;
    sub_61D78(p0);
    char *q0 = (char *)p0 + 0x24;
    sub_13B10(q0);
    struct sub_66938_s3 *v0 = (struct sub_66938_s3 *)p0->f_14;
    struct sub_66938_s1 *v1 = v0->f_54;
    v0->f_118 =
        (v0->f_118
                & (~((unsigned long long)(((unsigned long long)1 << v1->f_68)
                        - 1) << 1)));
    struct sub_66938_s4 *v2 = (struct sub_66938_s4 *)p0->f_14;
    v2->f_118 = ((unsigned long long)v2->f_118 & 0xFFFFFFFFFFFFFFFEULL);
    struct sub_66938_s5 *v3 = (struct sub_66938_s5 *)p0->f_14;
    struct sub_66938_s2 *v4 = v3->f_54;
    struct sub_66938_s0 *v5 = v4->f_6c;
    v3->f_118 = (v3->f_118 | ((unsigned long long)1 << v5->f_0));
    struct sub_66938_s6 *v6 = p0->f_14;
    if (v6->f_50 != 0xFFFF) {
        sub_10770(v6->f_80, v6->f_84, v6->f_88);
        struct sub_66938_s7 *v7 = v6->f_54;
        char *q1 = (char *)v6 + 0x30;
        sub_12980(v6->f_80,
                  v7->f_48,
                  v6->f_88,
                  v7->f_4c,
                  v6,
                  q1,
                  v6->f_d0,
                  v6->f_98);
    }
    p0->f_128 = 9216.0f;
    p0->f_139 = -1;
    p0->f_138 = 1;
}
