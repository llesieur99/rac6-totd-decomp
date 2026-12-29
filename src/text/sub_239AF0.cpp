/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_239AF0`
 * Address  : 0x00239AF0
 * Extent   : 0x00239AF0 .. 0x00239B90 (160 bytes, 40 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Callee   : `sub_135D0`, at 0x000135D0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 160 bytes at
 *            0x00239AF0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_239AF0.cpp
 *     disc: match: 160 bytes at 0x239AF0
 *
 * What the code does
 * ------------------
 * It calls `sub_135D0` and passes it its first argument. It writes a
 * value computed from the 64-bit field at 0x118 of the object pointed to
 * by the pointer at 0x14 of the object pointed to by the pointer at 0x10
 * of its first argument and the byte at 0x1 of the object pointed to by
 * the pointer at 0x6C of the object pointed to by the pointer at 0x54 of
 * the object pointed to by the pointer at 0x14 of the object pointed to
 * by the pointer at 0x10 of its first argument into the 64-bit field at
 * 0x118 of the object pointed to by the pointer at 0x14 of the object
 * pointed to by the pointer at 0x10 of its first argument; it writes a
 * value computed from the 64-bit field at 0x118 of the object pointed to
 * by the pointer at 0x14 of the object pointed to by the pointer at 0x10
 * of its first argument and the byte at 0x2 of the object pointed to by
 * the pointer at 0x6C of the object pointed to by the pointer at 0x54 of
 * the object pointed to by the pointer at 0x14 of the object pointed to
 * by the pointer at 0x10 of its first argument into the 64-bit field at
 * 0x118 of the object pointed to by the pointer at 0x14 of the object
 * pointed to by the pointer at 0x10 of its first argument. It then calls
 * `sub_103E0` and passes it two arguments: the address 0x1C bytes into
 * its first argument and 0. It writes 0 into the byte at 0x1C48 of the
 * object pointed to by the pointer at 0x10 of its first argument.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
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
 *   wrote in `r5`, `r6`, `r7`, `r8`, `r9`, `r10` is its own.
 * * The arguments of `sub_135D0`.  The code hands it one, more than the
 *   none its own code reads (docs/ABI.md, a routine's arity): no
 *   instruction reads what the caller wrote in `r3` before the call, and
 *   the compiler keeps no value nothing uses.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_239AF0_s0`, `struct sub_239AF0_s1`,
 *   `struct sub_239AF0_s2`, `struct sub_239AF0_s3`,
 *   `struct sub_239AF0_s4`, `struct sub_239AF0_s5`,
 *   `struct sub_239AF0_s6`, `struct sub_239AF0_s7`,
 *   `struct sub_239AF0_s8`, `struct sub_239AF0_s9` stand for what a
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
 * * The name.  `sub_239AF0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_239AF0_s0;
struct sub_239AF0_s1;
struct sub_239AF0_s2;
struct sub_239AF0_s3;
struct sub_239AF0_s4;
struct sub_239AF0_s5;
struct sub_239AF0_s6;
struct sub_239AF0_s7;
struct sub_239AF0_s8;
struct sub_239AF0_s9;
struct sub_239AF0_s0 {
    char pad_0[0x1];
    unsigned char f_1;
};
struct sub_239AF0_s1 {
    char pad_0[0x2];
    unsigned char f_2;
};
struct sub_239AF0_s2 {
    char pad_0[0x6C];
    struct sub_239AF0_s0 *f_6c;
};
struct sub_239AF0_s3 {
    char pad_0[0x6C];
    struct sub_239AF0_s1 *f_6c;
};
struct sub_239AF0_s4 {
    char pad_0[0x54];
    struct sub_239AF0_s2 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_239AF0_s5 {
    char pad_0[0x54];
    struct sub_239AF0_s3 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_239AF0_s6 {
    char pad_0[0x14];
    struct sub_239AF0_s4 *f_14;
};
struct sub_239AF0_s7 {
    char pad_0[0x14];
    struct sub_239AF0_s5 *f_14;
};
struct sub_239AF0_s8 {
    char pad_0[0x1C48];
    unsigned char f_1c48;
};
struct sub_239AF0_s9 {
    char pad_0[0x10];
    struct sub_239AF0_s8 *f_10;
};

extern "C" {
extern void sub_103E0(void *, int);
extern void sub_135D0(void *);
}

extern "C" void sub_239AF0(struct sub_239AF0_s9 *p0)
{
    sub_135D0(p0);
    struct sub_239AF0_s6 *v0 = (struct sub_239AF0_s6 *)p0->f_10;
    char *q0 = (char *)p0 + 0x1C;
    struct sub_239AF0_s4 *v1 = v0->f_14;
    struct sub_239AF0_s2 *v2 = v1->f_54;
    struct sub_239AF0_s0 *v3 = v2->f_6c;
    v1->f_118 = (v1->f_118 & (~((unsigned long long)1 << v3->f_1)));
    struct sub_239AF0_s7 *v4 = (struct sub_239AF0_s7 *)p0->f_10;
    struct sub_239AF0_s5 *v5 = v4->f_14;
    struct sub_239AF0_s3 *v6 = v5->f_54;
    struct sub_239AF0_s1 *v7 = v6->f_6c;
    v5->f_118 = (v5->f_118 & (~((unsigned long long)1 << v7->f_2)));
    sub_103E0(q0, 0);
    struct sub_239AF0_s8 *v8 = p0->f_10;
    v8->f_1c48 = 0;
}
