/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls `sub_252E18` and `sub_24F208`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_253FD8`
 * Address  : 0x00253FD8
 * Extent   : 0x00253FD8 .. 0x00254090 (184 bytes, 46 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F208`, at 0x0024F208 (disc)
 * Callee   : `sub_252E18`, at 0x00252E18 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 184 bytes at
 *            0x00253FD8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_253FD8.cpp
 *     disc: match: 184 bytes at 0x253FD8
 *
 * What the code does
 * ------------------
 * It calls `sub_252E18`. It tests `r0 != 0`: when it holds, it calls
 * `sub_24F208` and tests again.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_24F208` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_252E18` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The language.  The file is C++, as the game's own files are where
 *   this function lies (docs/COMPILER.md, the language of the game's
 *   files), and the code agrees: the condition of a C++ `if` is a `bool`,
 *   and the compiler lays the tests out as the disc has them; the same
 *   `if` in C gives other bytes.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime, and `-ffunction-sections` places the function; neither is
 *   measured on the code.
 * * The arguments of `sub_24F208`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6` is its own.
 * * The arguments of `sub_252E18`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_253FD8_s0`, `struct sub_253FD8_s1`,
 *   `struct sub_253FD8_s2`, `struct sub_253FD8_s3`,
 *   `struct sub_253FD8_s4` stand for what a pointer points to: only the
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
 * * The tests in one condition.  An `if` joins the tests with `&&`: the
 *   side that returns falls through with a copy of the epilogue of its
 *   own, as on the disc.  C lays out the same `if`, or the tests as two
 *   `if`s, otherwise (docs/COMPILER.md, a test and a call as one truth
 *   value).
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_253FD8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_253FD8_s0;
struct sub_253FD8_s1;
struct sub_253FD8_s2;
struct sub_253FD8_s3;
struct sub_253FD8_s4;
struct sub_253FD8_s0 {
    char pad_0[0x14];
    struct sub_253FD8_s1 *f_14;
    char pad_18[0x1A50];
    struct sub_253FD8_s3 *f_1a68;
};
struct sub_253FD8_s1 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_253FD8_s2 {
    char pad_0[0x41C];
    unsigned int f_41c;
};
struct sub_253FD8_s3 {
    char pad_0[0x420];
    unsigned int f_420;
};
struct sub_253FD8_s4 {
    char pad_0[0x54];
    char *f_54;
    char pad_58[0xCDC];
    unsigned int f_d34;
    unsigned int f_d38;
    unsigned int f_d3c;
    unsigned int f_d40;
};

extern "C" {
extern unsigned char sub_24F208(void *, int);
extern char *sub_252E18(unsigned int);
}

extern "C" void sub_253FD8(struct sub_253FD8_s4 *p0)
{
    char *v0 = p0->f_54;
    struct sub_253FD8_s0 *r0 =
        (struct sub_253FD8_s0 *)(sub_252E18(*(const unsigned int *)((v0
                + 0x60000) - 0x4B04)));
    if (r0 != 0) {
        struct sub_253FD8_s1 *v1 = r0->f_14;
        if (v1->f_40 != 0 && sub_24F208(v1->f_40, 0x416) != 0) {
            p0->f_d40 = 0;
            p0->f_d38 = 0;
            struct sub_253FD8_s2 *v2 = (struct sub_253FD8_s2 *)r0->f_1a68;
            p0->f_d34 = v2->f_41c;
            struct sub_253FD8_s3 *v3 = r0->f_1a68;
            p0->f_d3c = v3->f_420;
        }
    }
}
