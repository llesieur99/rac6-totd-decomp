/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_304F38`
 * Address  : 0x00304F38
 * Extent   : 0x00304F38 .. 0x00305028 (240 bytes, 60 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F4F8`, at 0x0024F4F8 (disc)
 * Callee   : `sub_2FFD50`, at 0x002FFD50 (disc)
 * Callee   : `sub_300218`, at 0x00300218 (disc)
 * Callee   : `sub_49E428`, at 0x0049E428 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A0148 (disc), the first of the three TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 240 bytes at
 *            0x00304F38 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008A0148.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_304F38.cpp
 *     disc: match: 240 bytes at 0x304F38, and its TOC entries at 0x8A0148
 *
 * What the code does
 * ------------------
 * It calls `sub_2FFD50` and `sub_24F4F8` and writes one field. It tests
 * `v1->f_50 != 0xFFFF`: when it holds, it calls `sub_49E428` and tests
 * again. It calls `sub_300218`.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_24F4F8` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads three entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lfs f1,0x228(r2)`.  The base is the module descriptor's for this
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
 * * The arguments of `sub_24F4F8`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5` is its own.
 * * The arguments of `sub_300218`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r7`, `r8`, `r10` is its own.
 * * The arguments of `sub_49E428`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_304F38_s0`, `struct sub_304F38_s1`,
 *   `struct sub_304F38_s2`, `struct sub_304F38_s3`,
 *   `struct sub_304F38_s4` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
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
 * * The name.  `sub_304F38` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_304F38_s0;
struct sub_304F38_s1;
struct sub_304F38_s2;
struct sub_304F38_s3;
struct sub_304F38_s4;
struct sub_304F38_s0 {
    char pad_0[0x79];
    unsigned char f_79;
};
struct sub_304F38_s1 {
    char pad_0[0x79];
    unsigned char f_79;
};
struct sub_304F38_s2 {
    char pad_0[0xD0];
    float f_d0;
};
struct sub_304F38_s3 {
    char pad_0[0x50];
    unsigned short f_50;
    char pad_52[0x2E];
    struct sub_304F38_s0 *f_80;
    char pad_84[0x4];
    struct sub_304F38_s1 *f_88;
};
struct sub_304F38_s4 {
    char pad_0[0x14];
    struct sub_304F38_s3 *f_14;
};

extern "C" {
extern void sub_24F4F8(unsigned int, int);
extern void sub_2FFD50(void *, float, float);
extern void sub_300218(void *);
extern void sub_49E428(void *, void *);
}

extern "C" void sub_304F38(struct sub_304F38_s4 *p0)
{
    sub_2FFD50(p0, 8.0f, 256.0f);
    struct sub_304F38_s2 *v0 = (struct sub_304F38_s2 *)p0->f_14;
    v0->f_d0 = 0.2f;
    sub_24F4F8((unsigned int)p0->f_14, 0);
    struct sub_304F38_s3 *v1 = p0->f_14;
    if (v1->f_50 != 0xFFFF) {
        struct sub_304F38_s0 *v3 = v1->f_80;
        struct sub_304F38_s1 *v2 = v1->f_88;
        sub_49E428(v3, v2);
        if (v3 != 0) {
            v3->f_79 = (v3->f_79 & 0xFFFFFFF7);
        }
        if (v2 != 0) {
            v2->f_79 = (v2->f_79 & 0xFFFFFFF7);
        }
    }
    sub_300218(p0);
}
