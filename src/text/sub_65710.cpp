/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls `sub_10350`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_65710`
 * Address  : 0x00065710
 * Extent   : 0x00065710 .. 0x000657F4 (228 bytes, 57 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_10350`, at 0x00010350 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 228 bytes at
 *            0x00065710 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_65710.cpp
 *     disc: match: 228 bytes at 0x65710
 *
 * What the code does
 * ------------------
 * It calls `sub_10350` and writes three fields. It tests `v6 != 0`: when
 * it holds, it writes one field. It writes one field.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.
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
 * * The arguments of `sub_10350`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r6`, `r7`, `r8`, `r9`, `r10` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_65710_s0`, `struct sub_65710_s1`, `struct sub_65710_s2`,
 *   `struct sub_65710_s3`, `struct sub_65710_s4`, `struct sub_65710_s5`,
 *   `struct sub_65710_s6`, `struct sub_65710_s7`, `struct sub_65710_s8`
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
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_65710` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_65710_s0;
struct sub_65710_s1;
struct sub_65710_s2;
struct sub_65710_s3;
struct sub_65710_s4;
struct sub_65710_s5;
struct sub_65710_s6;
struct sub_65710_s7;
struct sub_65710_s8;
struct sub_65710_s0 {
    char pad_0[0x68];
    unsigned int f_68;
};
struct sub_65710_s1 {
    char pad_0[0x68];
    unsigned int f_68;
    unsigned int f_6c;
};
struct sub_65710_s2 {
    char pad_0[0x79];
    unsigned char f_79;
};
struct sub_65710_s3 {
    char pad_0[0x118];
    unsigned long long f_118;
};
struct sub_65710_s4 {
    char pad_0[0x54];
    struct sub_65710_s0 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_65710_s5 {
    char pad_0[0x54];
    struct sub_65710_s1 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_65710_s6 {
    char pad_0[0x80];
    struct sub_65710_s2 *f_80;
};
struct sub_65710_s7 {
    char pad_0[0x68];
    unsigned int f_68;
};
struct sub_65710_s8 {
    char pad_0[0x14];
    struct sub_65710_s6 *f_14;
};

extern "C" {
extern void sub_10350(void *, int);
}

extern "C" void sub_65710(struct sub_65710_s8 *p0)
{
    struct sub_65710_s3 *v0 = (struct sub_65710_s3 *)p0->f_14;
    v0->f_118 = ((unsigned long long)v0->f_118 & 0xFFFFFFFFFFFFFFFEULL);
    struct sub_65710_s4 *v1 = (struct sub_65710_s4 *)p0->f_14;
    struct sub_65710_s0 *v2 = v1->f_54;
    v1->f_118 =
        (v1->f_118
                & (~((unsigned long long)(((unsigned long long)1 << v2->f_68)
                        - 1) << 1)));
    struct sub_65710_s5 *v3 = (struct sub_65710_s5 *)p0->f_14;
    struct sub_65710_s1 *v4 = v3->f_54;
    v3->f_118 =
        (v3->f_118
                | ((unsigned long long)1
                        << *(const unsigned char *)(((v4->f_68 + v4->f_6c)
                                - 1))));
    struct sub_65710_s6 *v5 = p0->f_14;
    struct sub_65710_s2 *v6 = v5->f_80;
    sub_10350(v6, 0);
    if (v6 != 0) {
        v6->f_79 = (v6->f_79 & 0xFFFFFFF7);
    }
    struct sub_65710_s7 *v7 = (struct sub_65710_s7 *)p0->f_14;
    v7->f_68 = (v7->f_68 | 2);
}
