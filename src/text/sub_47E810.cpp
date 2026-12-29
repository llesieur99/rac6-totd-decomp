/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_47E810`
 * Address  : 0x0047E810
 * Extent   : 0x0047E810 .. 0x0047E920 (272 bytes, 68 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_46A420`, at 0x0046A420 (disc)
 * Callee   : `sub_46A668`, at 0x0046A668 (disc)
 * Callee   : `sub_46BCF0`, at 0x0046BCF0 (disc)
 * Callee   : `sub_46D160`, at 0x0046D160 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A6574 (disc), the first of the two TOC entries it reads
 * Global   : `g_10063B30`, at 0x10063B30 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 272 bytes at
 *            0x0047E810 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008A6574.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_47E810.cpp
 *     disc: match: 272 bytes at 0x47E810, and its TOC entries at 0x8A6574
 *
 * What the code does
 * ------------------
 * It calls `sub_46BCF0`. It tests `g_10063B30->f_0 != 0`: when it holds,
 * it calls `sub_46A668` and `sub_46D160`. It tests `p0->f_20 > 1`: when
 * it holds, it calls `sub_46A420` and tests again.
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
 * The function reads two entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r9,0x6654(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes two four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address;
 * an entry that holds a constant is the constant itself, so the literal
 * of the source is checked bit for bit.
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
 * * The arguments of `sub_46A668`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_47E810_s0`, `struct sub_47E810_s1`,
 *   `struct sub_47E810_s2`, `struct sub_47E810_s3`,
 *   `struct sub_47E810_s4`, `struct sub_47E810_s5` stand for what a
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
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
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
 * * The name.  `sub_47E810` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_47E810_s0;
struct sub_47E810_s1;
struct sub_47E810_s2;
struct sub_47E810_s3;
struct sub_47E810_s4;
struct sub_47E810_s5;
struct sub_47E810_s0 {
    unsigned char f_0;
};
struct sub_47E810_s1 {
    char pad_0[0x68];
    unsigned int f_68;
};
struct sub_47E810_s2 {
    char pad_0[0x68];
    unsigned int f_68;
};
struct sub_47E810_s3 {
    char pad_0[0x54];
    struct sub_47E810_s1 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_47E810_s4 {
    char pad_0[0x54];
    struct sub_47E810_s2 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_47E810_s5 {
    char pad_0[0x14];
    struct sub_47E810_s4 *f_14;
    char pad_18[0x8];
    unsigned int f_20;
};

extern "C" {
extern struct sub_47E810_s0 g_10063B30[];
extern unsigned char sub_46A420(void *, float);
extern char *sub_46A668(void *);
extern void sub_46BCF0(void *);
extern void sub_46D160(void *, void *, int, void *);
}

extern "C" void sub_47E810(struct sub_47E810_s5 *p0)
{
    sub_46BCF0(p0);
    if (g_10063B30->f_0 != 0) {
        char *r2 = sub_46A668(p0);
        sub_46D160(p0, r2, 2, (void *)(-1));
    }
    if (p0->f_20 > 1) {
        unsigned char r1 = sub_46A420(p0, 0.0f);
        if (r1 != 0) {
            struct sub_47E810_s4 *v0 = p0->f_14;
            struct sub_47E810_s2 *v1 = v0->f_54;
            v0->f_118 =
                (((unsigned long long)(((unsigned long long)1 << v1->f_68)
                        - 1) << 1) | v0->f_118);
        } else {
            struct sub_47E810_s3 *v2 = (struct sub_47E810_s3 *)p0->f_14;
            struct sub_47E810_s1 *v3 = v2->f_54;
            v2->f_118 =
                (v2->f_118
                        & (~((unsigned long long)(((unsigned long long)1
                                << v3->f_68) - 1) << 1)));
        }
    }
}
