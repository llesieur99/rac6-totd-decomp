/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls `sub_116D0`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_1C0128`
 * Address  : 0x001C0128
 * Extent   : 0x001C0128 .. 0x001C0200 (216 bytes, 54 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_116D0`, at 0x000116D0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 216 bytes at
 *            0x001C0128 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_1C0128.cpp
 *     disc: match: 216 bytes at 0x1C0128
 *
 * What the code does
 * ------------------
 * It writes a value computed from the 64-bit field at 0x118 of the object
 * pointed to by the pointer at 0x14 of its first argument and the 32-bit
 * field at 0x68 of the object pointed to by the pointer at 0x54 of the
 * object pointed to by the pointer at 0x14 of its first argument into the
 * 64-bit field at 0x118 of the object pointed to by the pointer at 0x14
 * of its first argument. It calls `sub_116D0` and passes it three
 * arguments: the 32-bit field at 0x14 of its first argument; 0; and the
 * pointer at 0x68 of the object pointed to by the pointer at 0x54 of the
 * object pointed to by the pointer at 0x14 of its first argument,
 * advanced by 0x-1. It writes a value computed from the 64-bit field at
 * 0x118 of the object pointed to by the pointer at 0x14 of its first
 * argument and the byte at 0x0 of an object into the 64-bit field at
 * 0x118 of the object pointed to by the pointer at 0x14 of its first
 * argument; it writes a value computed from the 64-bit field at 0x118 of
 * the object pointed to by the pointer at 0x14 of its first argument and
 * the byte at 0xA of the object pointed to by the pointer at 0x6C of the
 * object pointed to by the pointer at 0x54 of the object pointed to by
 * the pointer at 0x14 of its first argument into the 64-bit field at
 * 0x118 of the object pointed to by the pointer at 0x14 of its first
 * argument; it writes a value computed from its second argument into the
 * 32-bit field at 0x5B4 of the object its first argument points to.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callee is placed at the address the disc's own `bl` names, and the link
 * step applies the SDK's call rule.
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
 * * The arguments of `sub_116D0`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r7`, `r8`, `r10` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_1C0128_s0`, `struct sub_1C0128_s1`,
 *   `struct sub_1C0128_s2`, `struct sub_1C0128_s3`,
 *   `struct sub_1C0128_s4`, `struct sub_1C0128_s5`,
 *   `struct sub_1C0128_s6`, `struct sub_1C0128_s7`,
 *   `struct sub_1C0128_s8`, `struct sub_1C0128_s9` stand for what a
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
 * * The name.  `sub_1C0128` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_1C0128_s0;
struct sub_1C0128_s1;
struct sub_1C0128_s2;
struct sub_1C0128_s3;
struct sub_1C0128_s4;
struct sub_1C0128_s5;
struct sub_1C0128_s6;
struct sub_1C0128_s7;
struct sub_1C0128_s8;
struct sub_1C0128_s9;
struct sub_1C0128_s0 {
    char pad_0[0xA];
    unsigned char f_a;
};
struct sub_1C0128_s1 {
    char pad_0[0x68];
    unsigned int f_68;
};
struct sub_1C0128_s2 {
    char pad_0[0x68];
    char *f_68;
};
struct sub_1C0128_s3 {
    char pad_0[0x6C];
    unsigned int f_6c;
};
struct sub_1C0128_s4 {
    char pad_0[0x6C];
    struct sub_1C0128_s0 *f_6c;
};
struct sub_1C0128_s5 {
    char pad_0[0x54];
    struct sub_1C0128_s1 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_1C0128_s6 {
    char pad_0[0x54];
    struct sub_1C0128_s2 *f_54;
};
struct sub_1C0128_s7 {
    char pad_0[0x54];
    struct sub_1C0128_s3 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_1C0128_s8 {
    char pad_0[0x54];
    struct sub_1C0128_s4 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_1C0128_s9 {
    char pad_0[0x14];
    struct sub_1C0128_s6 *f_14;
    char pad_18[0x59C];
    unsigned int f_5b4;
};

extern "C" {
extern void sub_116D0(void *, int, void *);
}

extern "C" void sub_1C0128(struct sub_1C0128_s9 *p0, int p1)
{
    struct sub_1C0128_s5 *v0 = (struct sub_1C0128_s5 *)p0->f_14;
    struct sub_1C0128_s1 *v1 = v0->f_54;
    v0->f_118 =
        (v0->f_118
                & (~((unsigned long long)(((unsigned long long)1 << v1->f_68)
                        - 1) << 1)));
    struct sub_1C0128_s6 *v2 = p0->f_14;
    struct sub_1C0128_s2 *v3 = v2->f_54;
    char *v4 = v3->f_68;
    char *q0 = v4 - 0x1;
    sub_116D0(v2, 0, q0);
    struct sub_1C0128_s7 *v5 = (struct sub_1C0128_s7 *)p0->f_14;
    struct sub_1C0128_s3 *v6 = v5->f_54;
    v5->f_118 =
        (v5->f_118
                | ((unsigned long long)1
                        << *(const unsigned char *)(((p1 & 0xFF)
                                + v6->f_6c))));
    struct sub_1C0128_s8 *v7 = (struct sub_1C0128_s8 *)p0->f_14;
    struct sub_1C0128_s4 *v8 = v7->f_54;
    struct sub_1C0128_s0 *v9 = v8->f_6c;
    v7->f_118 = (v7->f_118 | ((unsigned long long)1 << v9->f_a));
    p0->f_5b4 = (p1 & 0xFF);
}
