/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_103DF0`
 * Address  : 0x00103DF0
 * Extent   : 0x00103DF0 .. 0x00103EC0 (208 bytes, 52 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 208 bytes at
 *            0x00103DF0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_103DF0.cpp
 *     disc: match: 208 bytes at 0x103DF0
 *
 * What the code does
 * ------------------
 * It tests a condition: when it holds, it returns `0`; otherwise it calls
 * a function through a pointer and `sub_BEE48` and returns
 * `(unsigned char)r2`. It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  A call through a pointer owes nothing to the link step: the
 * pointer is the address of the function's descriptor, `bctrl` jumps to
 * the address in its first word with its second in `r2`, the callee's
 * TOC, and the caller's TOC waits in its save slot at `0x28(r1)`, where
 * the compiler stores it before the call and loads it back after
 * (docs/ABI.md).  Its last 4 bytes are a `nop` the assembler writes, and
 * the disc has it before the next function: the compiler aligns on eight
 * bytes a label only a branch reaches (`.p2align 3`), the function's
 * section takes that alignment, and its size is rounded to it.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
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
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_103DF0_s0`, `struct sub_103DF0_s1`,
 *   `struct sub_103DF0_s2` stand for what a pointer points to: only the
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
 * * The checks that fail into one block.  One `if` joins the failures of
 *   the tests with `||`, and the code they fail into comes once, at the
 *   end, after a `goto`: the compiler then lays out the failure after the
 *   first test and each later test away from it, as the disc does.
 *   Generated bindings check their arguments so,
 *   `if (!a || !b) goto error;`; two `if`s, or the same `if` in C, put
 *   the failure out of the way (docs/COMPILER.md, checks that fail into
 *   one block).
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_103DF0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_103DF0_s0;
struct sub_103DF0_s1;
struct sub_103DF0_s2;
struct sub_103DF0_s0 {
    char pad_0[0x58];
    char *f_58;
};
struct sub_103DF0_s1 {
    struct sub_103DF0_s0 *f_0;
    char pad_4[0x298];
    unsigned int f_29c;
    char pad_2a0[0x254];
    unsigned int f_4f4;
    char pad_4f8[0x6C];
    unsigned int f_564;
};
struct sub_103DF0_s2 {
    char pad_0[0x10];
    struct sub_103DF0_s1 *f_10;
};

extern "C" {
extern unsigned char sub_11190(void *);
extern unsigned char sub_BEE48(void *, int, int);
}

extern "C" int sub_103DF0(struct sub_103DF0_s2 *p0)
{
    char *q0 = (char *)p0->f_10 + 0x258;
    if (q0 == 0 || sub_11190(q0) == 0
            || !((p0->f_10)->f_4f4 != -1 && (p0->f_10)->f_564 == 0
            && (p0->f_10)->f_29c <= 1))
        goto e0;
    {
        int r1 = ((int (*)(void *, int))((p0->f_10)->f_0)->f_58)(p0->f_10, 4);
        unsigned char r2 = sub_BEE48(p0->f_10, (int)r1, 1);
        return (unsigned char)r2;
    }
e0:
    return 0;
}
