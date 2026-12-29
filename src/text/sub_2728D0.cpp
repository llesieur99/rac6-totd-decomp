/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of 15 calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_2728D0`
 * Address  : 0x002728D0
 * Extent   : 0x002728D0 .. 0x00272AC0 (496 bytes, 124 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F998`, at 0x0024F998 (disc)
 * Callee   : `sub_250F08`, at 0x00250F08 (disc)
 * Callee   : `sub_252858`, at 0x00252858 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x00898DA8 (disc), the TOC entry it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 496 bytes at
 *            0x002728D0 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x00898DA8.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_2728D0.cpp
 *     disc: match: 496 bytes at 0x2728D0, and its TOC entries at 0x898DA8
 *
 * What the code does
 * ------------------
 * It writes five fields, at offsets from 0x0 to 0x68 of two objects. It
 * calls `sub_252858` and passes it two arguments: the address 0x6C bytes
 * into its first argument and 1. It then calls `sub_24F998` and passes it
 * the address 0x6C bytes into its first argument. It then calls
 * `sub_250F08` and passes it two arguments: its first argument and the
 * address 0x6C bytes into its first argument. It writes five fields, at
 * offsets from 0x0 to 0x68 of two objects. It then calls `sub_252858` and
 * passes it two arguments: the address 0x118 bytes into its first
 * argument and 1. It then calls `sub_24F998` and passes it the address
 * 0x118 bytes into its first argument. It then calls `sub_250F08` and
 * passes it two arguments: its first argument and the address 0x118 bytes
 * into its first argument. It writes five fields, at offsets from 0x0 to
 * 0x68 of two objects. It then calls `sub_252858` and passes it two
 * arguments: the address 0x1C4 bytes into its first argument and 1. It
 * then calls `sub_24F998` and passes it the address 0x1C4 bytes into its
 * first argument. It then calls `sub_250F08` and passes it two arguments:
 * its first argument and the address 0x1C4 bytes into its first argument.
 * It writes five fields, at offsets from 0x0 to 0x68 of two objects. It
 * then calls `sub_252858` and passes it two arguments: the address 0x270
 * bytes into its first argument and 1. It then calls `sub_24F998` and
 * passes it the address 0x270 bytes into its first argument. It then
 * calls `sub_250F08` and passes it two arguments: its first argument and
 * the address 0x270 bytes into its first argument. It writes five fields,
 * at offsets from 0x0 to 0x68 of two objects. It then calls `sub_252858`
 * and passes it two arguments: the address 0x31C bytes into its first
 * argument and 1. It then calls `sub_24F998` and passes it the address
 * 0x31C bytes into its first argument. It then calls `sub_250F08` and
 * passes it two arguments: its first argument and the address 0x31C bytes
 * into its first argument.
 *
 * The extent
 * ----------
 * A frame and 15 calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.  `sub_24F998` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  `sub_250F08` is not a function of the
 * game but a TOC-adjusting stub the linker put between the functions: the
 * call goes through it, and the link step writes the TOC restore after
 * the call, as the disc has it (docs/ABI.md, the stub groups and the
 * import stubs).  `sub_252858` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lfs f31,-0x7178(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds a constant is the constant
 * itself, so the literal of the source is checked bit for bit.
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
 * * The arguments of `sub_252858`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r8`, `r9` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_2728D0_s0`, `struct sub_2728D0_s1`,
 *   `struct sub_2728D0_s2`, `struct sub_2728D0_s3`,
 *   `struct sub_2728D0_s4`, `struct sub_2728D0_s5`,
 *   `struct sub_2728D0_s6`, `struct sub_2728D0_s7`,
 *   `struct sub_2728D0_s8`, `struct sub_2728D0_s9` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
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
 * * The name.  `sub_2728D0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_2728D0_s0;
struct sub_2728D0_s1;
struct sub_2728D0_s2;
struct sub_2728D0_s3;
struct sub_2728D0_s4;
struct sub_2728D0_s5;
struct sub_2728D0_s6;
struct sub_2728D0_s7;
struct sub_2728D0_s8;
struct sub_2728D0_s9;
struct sub_2728D0_s0 {
    char pad_0[0x68];
    unsigned char f_68;
};
struct sub_2728D0_s1 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_2728D0_s2 {
    char pad_0[0x68];
    unsigned char f_68;
};
struct sub_2728D0_s3 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_2728D0_s4 {
    char pad_0[0x68];
    unsigned char f_68;
};
struct sub_2728D0_s5 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_2728D0_s6 {
    char pad_0[0x68];
    unsigned char f_68;
};
struct sub_2728D0_s7 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_2728D0_s8 {
    char pad_0[0x68];
    unsigned char f_68;
};
struct sub_2728D0_s9 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};

extern "C" {
extern void sub_24F998(void *);
extern void sub_250F08(void *, void *);
extern void sub_252858(void *, int);
}

extern "C" void sub_2728D0(char *p0)
{
    struct sub_2728D0_s0 *q1 = (struct sub_2728D0_s0 *)(p0 + 0x6C);
    struct sub_2728D0_s1 *q0 = (struct sub_2728D0_s1 *)(p0 + 0x80);
    q0->f_0 = 0.0f;
    q0->f_4 = 0.0f;
    q0->f_8 = 0.0f;
    q0->f_c = 1.0f;
    q1->f_68 = 0;
    sub_252858(q1, 1);
    sub_24F998(q1);
    sub_250F08(p0, q1);
    struct sub_2728D0_s2 *q3 = (struct sub_2728D0_s2 *)(p0 + 0x118);
    struct sub_2728D0_s3 *q2 = (struct sub_2728D0_s3 *)(p0 + 0x12C);
    q2->f_0 = 0.0f;
    q2->f_4 = 0.0f;
    q2->f_8 = 1.0f;
    q2->f_c = 0.0f;
    q3->f_68 = 0;
    sub_252858(q3, 1);
    sub_24F998(q3);
    sub_250F08(p0, q3);
    struct sub_2728D0_s4 *q4 = (struct sub_2728D0_s4 *)(p0 + 0x1C4);
    struct sub_2728D0_s5 *q5 = (struct sub_2728D0_s5 *)(p0 + 0x1D8);
    q5->f_0 = 1.0f;
    q5->f_4 = 0.0f;
    q5->f_8 = 1.0f;
    q5->f_c = 1.0f;
    q4->f_68 = 0;
    sub_252858(q4, 1);
    sub_24F998(q4);
    sub_250F08(p0, q4);
    struct sub_2728D0_s6 *q6 = (struct sub_2728D0_s6 *)(p0 + 0x270);
    struct sub_2728D0_s7 *q7 = (struct sub_2728D0_s7 *)(p0 + 0x284);
    q7->f_0 = 0.0f;
    q7->f_4 = 1.0f;
    q7->f_8 = 1.0f;
    q7->f_c = 1.0f;
    q6->f_68 = 0;
    sub_252858(q6, 1);
    sub_24F998(q6);
    sub_250F08(p0, q6);
    struct sub_2728D0_s8 *q9 = (struct sub_2728D0_s8 *)(p0 + 0x31C);
    struct sub_2728D0_s9 *q8 = (struct sub_2728D0_s9 *)(0x330 + p0);
    q8->f_0 = 0.0f;
    q8->f_8 = 1.0f;
    q8->f_4 = 0.0f;
    q8->f_c = 1.0f;
    q9->f_68 = 0;
    sub_252858((struct sub_2728D0_s8 *)(unsigned int)((unsigned int)q9), 1);
    sub_24F998((struct sub_2728D0_s8 *)(unsigned int)((unsigned int)q9));
    sub_250F08(p0, (struct sub_2728D0_s8 *)(unsigned int)((unsigned int)q9));
}
