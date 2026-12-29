/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_22FC40`
 * Address  : 0x0022FC40
 * Extent   : 0x0022FC40 .. 0x0022FCDC (156 bytes, 39 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11520`, at 0x00011520 (disc)
 * Callee   : `sub_11DB0`, at 0x00011DB0 (disc)
 * Callee   : `sub_12E40`, at 0x00012E40 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x0089740C (disc), the TOC entry it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 156 bytes at
 *            0x0022FC40 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x0089740C.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_22FC40.cpp
 *     disc: match: 156 bytes at 0x22FC40, and its TOC entries at 0x89740C
 *
 * What the code does
 * ------------------
 * It calls `sub_11DB0` and `sub_12E40` and `sub_11520` and writes one
 * field. It tests `r2 != 0`: when it holds, it calls a function through a
 * pointer.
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
 * (docs/ABI.md).
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lfs f1,0x74D4(r2)`.  The base is the module descriptor's for this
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
 * * The arguments of `sub_11520`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r5`, `r9` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_22FC40_s0`, `struct sub_22FC40_s1`,
 *   `struct sub_22FC40_s2`, `struct sub_22FC40_s3` stand for what a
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
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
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
 * * The name.  `sub_22FC40` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_22FC40_s0;
struct sub_22FC40_s1;
struct sub_22FC40_s2;
struct sub_22FC40_s3;
struct sub_22FC40_s0 {
    char pad_0[0x15C];
    unsigned int f_15c;
};
struct sub_22FC40_s1 {
    struct sub_22FC40_s2 *f_0;
};
struct sub_22FC40_s2 {
    char pad_0[0x54];
    char *f_54;
};
struct sub_22FC40_s3 {
    char pad_0[0x4];
    unsigned int f_4;
    char pad_8[0xC];
    char *f_14;
};

extern "C" {
extern char *sub_11520(void *);
extern void sub_11DB0(void *);
extern void sub_12E40(unsigned int, int, float);
}

extern "C" void sub_22FC40(struct sub_22FC40_s3 *p0)
{
    sub_11DB0(p0);
    sub_12E40(p0->f_4, 0, 0.05f);
    char *v0 = p0->f_14;
    struct sub_22FC40_s0 *q0 = (struct sub_22FC40_s0 *)(v0 + 0x1E00);
    q0->f_15c = (q0->f_15c | 1);
    struct sub_22FC40_s1 *r2 = (struct sub_22FC40_s1 *)(sub_11520(q0));
    if (r2 != 0) {
        struct sub_22FC40_s2 *v1 = r2->f_0;
        char *v2 = v1->f_54;
        ((void (*)(void *))v2)(r2);
    }
}
