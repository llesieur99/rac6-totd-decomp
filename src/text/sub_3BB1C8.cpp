/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls five functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_3BB1C8`
 * Address  : 0x003BB1C8
 * Extent   : 0x003BB1C8 .. 0x003BB290 (200 bytes, 50 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24ECE8`, at 0x0024ECE8 (disc)
 * Callee   : `sub_24EF38`, at 0x0024EF38 (disc)
 * Callee   : `sub_24F9C8`, at 0x0024F9C8 (disc)
 * Callee   : `sub_24FB88`, at 0x0024FB88 (disc)
 * Callee   : `sub_252628`, at 0x00252628 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A36BC (disc), the TOC entry it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 200 bytes at
 *            0x003BB1C8 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A36BC.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_3BB1C8.cpp
 *     disc: match: 200 bytes at 0x3BB1C8, and its TOC entries at 0x8A36BC
 *
 * What the code does
 * ------------------
 * It calls `sub_24F9C8`. It tests `r0 != 0`: when it holds, it calls
 * `sub_24FB88` and `sub_24EF38` and `sub_252628` and tests again.
 *
 * The extent
 * ----------
 * A frame and five calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_24ECE8` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_24EF38` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_24F9C8` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).  `sub_24FB88` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  `sub_252628` is not a function of the
 * game but a TOC-adjusting stub the linker put between the functions: the
 * call goes through it, and the link step writes the TOC restore after
 * the call, as the disc has it (docs/ABI.md, the stub groups and the
 * import stubs).  Its last 4 bytes are a `nop` the assembler writes, and
 * the disc has it before the next function: the compiler aligns on eight
 * bytes a label only a branch reaches (`.p2align 3`), the function's
 * section takes that alignment, and its size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lfs f1,0x379C(r2)`.  The base is the module descriptor's for this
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
 * * The arguments of `sub_252628`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_3BB1C8_s0`, `struct sub_3BB1C8_s1`,
 *   `struct sub_3BB1C8_s2`, `struct sub_3BB1C8_s3` stand for what a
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_3BB1C8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_3BB1C8_s0;
struct sub_3BB1C8_s1;
struct sub_3BB1C8_s2;
struct sub_3BB1C8_s3;
struct sub_3BB1C8_s0 {
    char pad_0[0x40];
    struct sub_3BB1C8_s1 *f_40;
};
struct sub_3BB1C8_s1 {
    char pad_0[0x8];
    struct sub_3BB1C8_s3 *f_8;
    char pad_c[0x48];
    unsigned int f_54;
};
struct sub_3BB1C8_s2 {
    char pad_0[0x54];
    unsigned int f_54;
};
struct sub_3BB1C8_s3 {
    char pad_0[0x54];
    unsigned int f_54;
};

extern "C" {
extern void sub_24ECE8(void *, int, unsigned int, float, int);
extern char *sub_24EF38(void *);
extern char *sub_24F9C8(void *);
extern char *sub_24FB88(void);
extern unsigned char sub_252628(void *, int, unsigned int);
}

extern "C" void sub_3BB1C8(int p0, int p1)
{
    struct sub_3BB1C8_s0 *r0 =
        (struct sub_3BB1C8_s0 *)(sub_24F9C8((void *)p1));
    if (r0 != 0) {
        struct sub_3BB1C8_s1 *v0 = r0->f_40;
        char *r1 = sub_24FB88();
        char *r2 = sub_24EF38(r1);
        struct sub_3BB1C8_s2 *v1 = (struct sub_3BB1C8_s2 *)v0->f_8;
        unsigned char r3 = sub_252628(r2, (int)v0->f_54, v1->f_54);
        if (r3 == 0) {
            struct sub_3BB1C8_s3 *v2 = v0->f_8;
            sub_24ECE8(r2, (int)v0->f_54, v2->f_54, 210.0f, 0);
        }
    }
}
