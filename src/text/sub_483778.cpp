/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls seven functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_483778`
 * Address  : 0x00483778
 * Extent   : 0x00483778 .. 0x004838B4 (316 bytes, 79 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_251238`, at 0x00251238 (disc)
 * Callee   : `sub_252768`, at 0x00252768 (disc)
 * Callee   : `sub_253048`, at 0x00253048 (disc)
 * Callee   : `sub_46A3C8`, at 0x0046A3C8 (disc)
 * Callee   : `sub_46B528`, at 0x0046B528 (disc)
 * Callee   : `sub_4944D8`, at 0x004944D8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A6728, 0x008A6738, 0x008A6740 (disc),
 *            the slots of the three TOC entries it reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 316 bytes at
 *            0x00483778 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at their slots and the TOC base
 * at the disc's; the code is compared with the disc's bytes, and so are
 * the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_483778.cpp
 *     disc: match: 316 bytes at 0x483778, and its TOC entries at 0x8A6728,
 *       0x8A6738, 0x8A6740
 *
 * What the code does
 * ------------------
 * It calls `sub_46B528` and `sub_4944D8` and `sub_252768` and a function
 * through a pointer. It tests `r3 != 0`: when it holds, it calls
 * `sub_46A3C8` and `sub_251238` and `sub_253048` and writes six fields.
 *
 * The extent
 * ----------
 * A frame and seven calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  A call through a pointer owes nothing to the link step: the
 * pointer is the address of the function's descriptor, `bctrl` jumps to
 * the address in its first word with its second in `r2`, the callee's
 * TOC, and the caller's TOC waits in its save slot at `0x28(r1)`, where
 * the compiler stores it before the call and loads it back after
 * (docs/ABI.md).  `sub_251238` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_252768` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_253048` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads three entries of the TOC, the first time with
 * `lfs f31,0x6820(r2)`; they do not follow each other.  The compiler
 * writes a file's entries in the order of their first use, so other
 * functions of the game's file read the entries between them first.  The
 * base is the module descriptor's for this function - one of the disc's
 * three - and the gate checks it; each slot is the base plus a
 * displacement of the code, the `Slots` line.  The gate compiles the file
 * to the compiler's assembly, gives each entry (`.tc32`) a section of its
 * own, and links each at the slot of the `Slots` line that holds its
 * value on the disc, one slot each; the SDK's linker computes the
 * displacements from the base, which it takes 0x8000 past the start of
 * the output's `.got`.  The bytes of the entries are compared too: an
 * entry that holds the address of a global is relocated to the global,
 * which the link places at its disc address; an entry that holds a
 * constant is the constant itself, so the literal of the source is
 * checked bit for bit.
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
 * * The arguments of `sub_251238`.  The code hands it three, more than
 *   the two its own code reads (docs/ABI.md, a routine's arity): no
 *   instruction reads what the caller wrote in `r5` before the call, and
 *   the compiler keeps no value nothing uses.
 * * The arguments of `sub_253048`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r9`, `r10` is its own.
 * * The arguments of `sub_46A3C8`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r7`, `r8`, `r9`, `r10` is its own.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_483778_s0`, `struct sub_483778_s1`,
 *   `struct sub_483778_s2`, `struct sub_483778_s3`,
 *   `struct sub_483778_s4`, `struct sub_483778_s5`,
 *   `struct sub_483778_s6`, `struct sub_483778_s7`,
 *   `struct sub_483778_s8` stand for what a pointer points to: only the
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
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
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
 * * The name.  `sub_483778` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_483778_s0;
struct sub_483778_s1;
struct sub_483778_s2;
struct sub_483778_s3;
struct sub_483778_s4;
struct sub_483778_s5;
struct sub_483778_s6;
struct sub_483778_s7;
struct sub_483778_s8;
struct sub_483778_s0 {
    char pad_0[0x158];
    unsigned int f_158;
    unsigned int f_15c;
};
struct sub_483778_s1 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_483778_s2 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_483778_s3 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_483778_s4 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_483778_s5 {
    char pad_0[0x78];
    char *f_78;
};
struct sub_483778_s6 {
    char pad_0[0x54];
    struct sub_483778_s4 *f_54;
};
struct sub_483778_s7 {
    char pad_0[0xD0];
    float f_d0;
};
struct sub_483778_s8 {
    struct sub_483778_s5 *f_0;
    char pad_4[0x10];
    struct sub_483778_s6 *f_14;
};

extern "C" {
extern struct sub_483778_s3 g_10731D00[];
extern void sub_251238(void *, unsigned int, void *);
extern void sub_252768(void *);
extern void sub_253048(void *, int);
extern char *sub_46A3C8(void *);
extern void sub_46B528(void *);
extern void sub_4944D8(void *, unsigned int, float, float);
}

extern "C" void sub_483778(struct sub_483778_s8 *p0)
{
    sub_46B528(p0);
    struct sub_483778_s6 *v0 = p0->f_14;
    struct sub_483778_s4 *v1 = v0->f_54;
    sub_4944D8(v0, v1->f_40, 0.0f, 1.0f);
    char *q0 = (char *)p0 + 0x1140;
    sub_252768(q0);
    struct sub_483778_s5 *v2 = p0->f_0;
    char *v3 = v2->f_78;
    unsigned char r3 = ((unsigned char (*)(void *))v3)(p0);
    struct sub_483778_s1 *q1 = (struct sub_483778_s1 *)((char *)p0 + 0xD8);
    if (r3 != 0) {
        struct sub_483778_s7 *v4 = (struct sub_483778_s7 *)p0->f_14;
        v4->f_d0 = 1.0f;
        q1->f_0 = 0;
        q1->f_8 = 1;
        q1->f_4 = g_10731D00->f_b4;
        struct sub_483778_s2 *r4 = (struct sub_483778_s2 *)(sub_46A3C8(p0));
        char *v5 = r4->f_40;
        char *q2 = (char *)p0 + 0xF0;
        sub_251238(v5, (unsigned int)p0->f_14, q2);
        struct sub_483778_s0 *q3 = (struct sub_483778_s0 *)(v5 + 0x1E00);
        char *q4 = (char *)p0 + 0x1110;
        q3->f_158 = (q3->f_158 & 0xFFFFFFDF);
        q3->f_15c = (q3->f_15c & 0xFFFFFFDF);
        sub_253048(q4, 0);
    }
}
