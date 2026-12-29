/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with four tests: it calls `sub_116A0` and `sub_10350`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_19D2A0`
 * Address  : 0x0019D2A0
 * Extent   : 0x0019D2A0 .. 0x0019D3B8 (280 bytes, 70 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_10350`, at 0x00010350 (disc)
 * Callee   : `sub_116A0`, at 0x000116A0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 280 bytes at
 *            0x0019D2A0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_19D2A0.cpp
 *     disc: match: 280 bytes at 0x19D2A0
 *
 * What the code does
 * ------------------
 * It tests `p0->f_e4c == 0`: when it holds, it calls `sub_116A0`, writes
 * four fields and tests again.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  Its last 4 bytes are a `nop` the assembler writes, and the
 * disc has it before the next function: the compiler aligns on eight
 * bytes a label only a branch reaches (`.p2align 3`), the function's
 * section takes that alignment, and its size is rounded to it.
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
 *   wrote in `r5`, `r9` is its own.
 * * The arguments of `sub_116A0`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_19D2A0_s0`, `struct sub_19D2A0_s1`,
 *   `struct sub_19D2A0_s2`, `struct sub_19D2A0_s3` stand for what a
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
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_19D2A0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_19D2A0_s0;
struct sub_19D2A0_s1;
struct sub_19D2A0_s2;
struct sub_19D2A0_s3;
struct sub_19D2A0_s0 {
    char pad_0[0x79];
    unsigned char f_79;
};
struct sub_19D2A0_s1 {
    char pad_0[0x79];
    unsigned char f_79;
};
struct sub_19D2A0_s2 {
    char pad_0[0x50];
    unsigned short f_50;
    char pad_52[0x2E];
    struct sub_19D2A0_s0 *f_80;
    char pad_84[0x4];
    struct sub_19D2A0_s1 *f_88;
};
struct sub_19D2A0_s3 {
    char pad_0[0x14];
    struct sub_19D2A0_s2 *f_14;
    char pad_18[0xE04];
    unsigned int f_e1c;
    char pad_e20[0x4];
    unsigned int f_e24;
    char pad_e28[0x4];
    unsigned int f_e2c;
    char pad_e30[0x1C];
    unsigned char f_e4c;
};

extern "C" {
extern void sub_10350(void *, void *);
extern void sub_116A0(unsigned int, int);
}

extern "C" void sub_19D2A0(struct sub_19D2A0_s3 *p0)
{
    if (p0->f_e4c == 0) {
        p0->f_e4c = 1;
        sub_116A0((unsigned int)p0->f_14, 0);
        struct sub_19D2A0_s2 *v0 = p0->f_14;
        if (v0->f_50 != 0xFFFF) {
            struct sub_19D2A0_s0 *v2 = v0->f_80;
            struct sub_19D2A0_s1 *v1 = v0->f_88;
            sub_10350(v2, v1);
            if (v2 != 0) {
                v2->f_79 = (v2->f_79 & 0xFFFFFFF7);
            }
            if (v1 != 0) {
                v1->f_79 = (v1->f_79 & 0xFFFFFFF7);
            }
        }
        p0->f_e1c = 0;
        p0->f_e24 = 0;
        p0->f_e2c = (p0->f_e2c & 0xFFFFFFEF);
    }
}
