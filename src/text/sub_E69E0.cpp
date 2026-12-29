/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls six functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_E69E0`
 * Address  : 0x000E69E0
 * Extent   : 0x000E69E0 .. 0x000E6AF8 (280 bytes, 70 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_104F0`, at 0x000104F0 (disc)
 * Callee   : `sub_109C0`, at 0x000109C0 (disc)
 * Callee   : `sub_11A50`, at 0x00011A50 (disc)
 * Callee   : `sub_11E30`, at 0x00011E30 (disc)
 * Callee   : `sub_12DE0`, at 0x00012DE0 (disc)
 * Callee   : `sub_C6D30`, at 0x000C6D30 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 280 bytes at
 *            0x000E69E0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_E69E0.cpp
 *     disc: match: 280 bytes at 0xE69E0
 *
 * What the code does
 * ------------------
 * It calls `sub_11A50`. It tests `r0 != 0`: when it holds, it calls
 * `sub_C6D30`. It calls `sub_11E30`. It tests
 * `((unsigned int)r5 ^ 0xFFFD0000) != -1`: when it holds, it calls
 * `sub_109C0` and tests again.
 *
 * The extent
 * ----------
 * A frame and six calls.  The start is in the module descriptor; the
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
 * * The arguments of `sub_104F0`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6` is its own.
 * * The arguments of `sub_109C0`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r7` is its own.
 * * The arguments of `sub_11A50`.  The code hands it two, more than the
 *   one its own code reads (docs/ABI.md, a routine's arity): no
 *   instruction reads what the caller wrote in `r4` before the call, and
 *   the compiler keeps no value nothing uses.
 * * The arguments of `sub_11E30`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_E69E0_s0`, `struct sub_E69E0_s1`, `struct sub_E69E0_s2`,
 *   `struct sub_E69E0_s3` stand for what a pointer points to: only the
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_E69E0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_E69E0_s0;
struct sub_E69E0_s1;
struct sub_E69E0_s2;
struct sub_E69E0_s3;
struct sub_E69E0_s0 {
    char pad_0[0x94];
    unsigned int f_94;
};
struct sub_E69E0_s1 {
    char pad_0[0x14];
    struct sub_E69E0_s0 *f_14;
};
struct sub_E69E0_s2 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_E69E0_s3 {
    char pad_0[0x10];
    struct sub_E69E0_s1 *f_10;
};

extern "C" {
extern void sub_104F0(unsigned int, void *);
extern unsigned char sub_109C0(unsigned int, int);
extern char *sub_11A50(unsigned int, int);
extern char *sub_11E30(unsigned int);
extern void sub_12DE0(unsigned int, void *, int);
extern void sub_C6D30(void *, int);
}

extern "C" void sub_E69E0(struct sub_E69E0_s3 *p0)
{
    char *r0 = sub_11A50((unsigned int)p0->f_10, 0xE3);
    if (r0 != 0) {
        sub_C6D30(r0, 1);
        sub_C6D30(r0, 3);
        sub_C6D30(r0, 0);
        sub_C6D30(r0, 2);
    }
    struct sub_E69E0_s1 *v0 = p0->f_10;
    struct sub_E69E0_s0 *v1 = v0->f_14;
    unsigned int v2 = v1->f_94;
    char *r5 = sub_11E30(v2);
    if (((unsigned int)r5 ^ 0xFFFD0000) != -1) {
        struct sub_E69E0_s2 *v3 = (struct sub_E69E0_s2 *)p0->f_10;
        unsigned char r6 = sub_109C0(v3->f_14, 0);
        if (r6 != 0) {
            sub_104F0(v2, r5);
            sub_12DE0(v2, r5, 1);
        }
    }
}
