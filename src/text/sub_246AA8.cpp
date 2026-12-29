/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with five tests: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_246AA8`
 * Address  : 0x00246AA8
 * Extent   : 0x00246AA8 .. 0x00246BC8 (288 bytes, 72 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11810`, at 0x00011810 (disc)
 * Callee   : `sub_11E70`, at 0x00011E70 (disc)
 * Callee   : `sub_12A80`, at 0x00012A80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 288 bytes at
 *            0x00246AA8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_246AA8.cpp
 *     disc: match: 288 bytes at 0x246AA8
 *
 * What the code does
 * ------------------
 * It tests `p0->f_2c == 0`: when it holds, it calls `sub_11810` and tests
 * again; otherwise it tests again. It tests `p0->f_2c != 1`: when it
 * holds, it calls a function through a pointer.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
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
 *   this function lies: classes and their destructors are found all
 *   around it, and the source names the executable keeps end in `.cpp`.
 *   The code does not show it: the same statements in C give the same
 *   bytes (docs/COMPILER.md, the language of the game's files).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime, and `-ffunction-sections` places the function; neither is
 *   measured on the code.
 * * The arguments of `sub_11810`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5` is its own.
 * * The arguments of `sub_11E70`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r7`, `r8`, `r9` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_246AA8_s0`, `struct sub_246AA8_s1`,
 *   `struct sub_246AA8_s2`, `struct sub_246AA8_s3`,
 *   `struct sub_246AA8_s4`, `struct sub_246AA8_s5`,
 *   `struct sub_246AA8_s6` stand for what a pointer points to: only the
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
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_246AA8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_246AA8_s0;
struct sub_246AA8_s1;
struct sub_246AA8_s2;
struct sub_246AA8_s3;
struct sub_246AA8_s4;
struct sub_246AA8_s5;
struct sub_246AA8_s6;
struct sub_246AA8_s0 {
    char pad_0[0x48];
    char *f_48;
};
struct sub_246AA8_s1 {
    char pad_0[0x50];
    char *f_50;
};
struct sub_246AA8_s2 {
    struct sub_246AA8_s0 *f_0;
};
struct sub_246AA8_s3 {
    char pad_0[0x9BC];
    unsigned char f_9bc;
    unsigned char f_9bd;
};
struct sub_246AA8_s4 {
    char pad_0[0x3E0];
    unsigned char f_3e0;
};
struct sub_246AA8_s5 {
    struct sub_246AA8_s1 *f_0;
};
struct sub_246AA8_s6 {
    struct sub_246AA8_s2 *f_0;
    struct sub_246AA8_s5 *f_4;
    unsigned int f_8;
    char pad_c[0x4];
    struct sub_246AA8_s3 *f_10;
    char pad_14[0x4];
    struct sub_246AA8_s4 *f_18;
    char pad_1c[0x8];
    char *f_24;
    char pad_28[0x4];
    unsigned int f_2c;
};

extern "C" {
extern unsigned int sub_11810(void *);
extern void sub_11E70(void *);
extern void sub_12A80(unsigned int);
}

extern "C" void sub_246AA8(struct sub_246AA8_s6 *p0)
{
    if (p0->f_2c == 0) {
        char *v0 = p0->f_24;
        char *q0 = v0 + 0x1E00;
        unsigned int r0 = sub_11810(q0);
        if ((r0 + 0x1) > 1) {
            sub_12A80(p0->f_8);
        }
        struct sub_246AA8_s3 *v1 = p0->f_10;
        if (v1->f_9bc != 0 || (v1->f_9bd != 0 && (p0->f_18)->f_3e0 == 0)) {
            sub_11E70(v1);
        }
    } else {
        if (p0->f_2c == 4) {
            sub_12A80(p0->f_8);
        }
    }
    if (p0->f_2c != 1) {
        struct sub_246AA8_s5 *v2 = p0->f_4;
        struct sub_246AA8_s1 *v3 = v2->f_0;
        char *v4 = v3->f_50;
        ((void (*)(void *))v4)(v2);
        struct sub_246AA8_s2 *v5 = p0->f_0;
        struct sub_246AA8_s0 *v6 = v5->f_0;
        char *v7 = v6->f_48;
        ((void (*)(void *))v7)(v5);
    }
}
