/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_668F60`
 * Address  : 0x00668F60
 * Extent   : 0x00668F60 .. 0x00669060 (256 bytes, 64 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_672130`, at 0x00672130 (disc)
 * Callee   : `sub_6733A0`, at 0x006733A0 (disc)
 * Callee   : `sub_674EB0`, at 0x00674EB0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 256 bytes at
 *            0x00668F60 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_668F60.cpp
 *     disc: match: 256 bytes at 0x668F60
 *
 * What the code does
 * ------------------
 * It calls `sub_674EB0` and writes three fields. It tests
 * `(int)(p0->f_18 - (unsigned int)p0->f_8) <= 8`: when it holds, it calls
 * `sub_672130`. It writes three fields. It tests
 * `(int)(p0->f_18 - (unsigned int)p0->f_8) <= 8`: when it holds, it calls
 * `sub_672130`. It calls `sub_6733A0` and writes one field.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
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
 * * The arguments of `sub_672130`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r6`, `r7`, `r9`, `r10` is its own.
 * * The arguments of `sub_6733A0`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9`, `r10` is its own.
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
 *   `struct sub_668F60_s0`, `struct sub_668F60_s1`,
 *   `struct sub_668F60_s2`, `struct sub_668F60_s3`,
 *   `struct sub_668F60_s4` stand for what a pointer points to: only the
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
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_668F60` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_668F60_s0;
struct sub_668F60_s1;
struct sub_668F60_s2;
struct sub_668F60_s3;
struct sub_668F60_s4;
struct sub_668F60_s0 {
    unsigned int f_0;
    unsigned int f_4;
};
struct sub_668F60_s1 {
    char pad_0[0xC];
    unsigned int f_c;
};
struct sub_668F60_s2 {
    unsigned int f_0;
    unsigned int f_4;
};
struct sub_668F60_s3 {
    char pad_0[0x8];
    char *f_8;
    char pad_c[0xC];
    unsigned int f_18;
};
struct sub_668F60_s4 {
    unsigned int f_0;
    unsigned int f_4;
};

extern "C" {
extern void sub_672130(void *, int);
extern void sub_6733A0(void *, void *, int);
extern char *sub_674EB0(void *, int);
}

extern "C" void sub_668F60(struct sub_668F60_s3 *p0, struct sub_668F60_s4 *p1)
{
    struct sub_668F60_s1 *r0 = (struct sub_668F60_s1 *)sub_674EB0(p0, 0);
    r0->f_c = p1->f_0;
    struct sub_668F60_s2 *v0 = (struct sub_668F60_s2 *)p0->f_8;
    v0->f_0 = 6;
    v0->f_4 = (unsigned int)r0;
    if ((int)(p0->f_18 - (unsigned int)p0->f_8) <= 8) {
        sub_672130(p0, 1);
    }
    char *v1 = p0->f_8;
    struct sub_668F60_s0 *q0 = (struct sub_668F60_s0 *)(v1 + 0x8);
    p0->f_8 = (char *)q0;
    q0->f_0 = 2;
    q0->f_4 = p1->f_4;
    if ((int)(p0->f_18 - (unsigned int)p0->f_8) <= 8) {
        sub_672130(p0, 1);
    }
    char *v2 = p0->f_8;
    char *q1 = v2 - 0x8;
    p0->f_8 = (v2 + 0x8);
    sub_6733A0(p0, q1, 0);
}
