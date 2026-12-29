/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls seven functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_22C9F8`
 * Address  : 0x0022C9F8
 * Extent   : 0x0022C9F8 .. 0x0022CB1C (292 bytes, 73 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_218778`, at 0x00218778 (disc)
 * Callee   : `sub_218790`, at 0x00218790 (disc)
 * Callee   : `sub_2187B0`, at 0x002187B0 (disc)
 * Callee   : `sub_2187D0`, at 0x002187D0 (disc)
 * Callee   : `sub_218800`, at 0x00218800 (disc)
 * Callee   : `sub_218CF0`, at 0x00218CF0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008971C0 (disc), the first of the twelve TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 292 bytes at
 *            0x0022C9F8 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008971C0.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_22C9F8.cpp
 *     disc: match: 292 bytes at 0x22C9F8, and its TOC entries at 0x8971C0
 *
 * What the code does
 * ------------------
 * It calls `sub_218800` and `sub_218778` and `sub_218790` and
 * `sub_2187D0` and `sub_2187B0` and a function through a pointer and
 * `sub_218CF0`. It tests `p0->f_44 > 0.75f`: when it holds, it writes one
 * field.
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
 * (docs/ABI.md).
 *
 * The TOC
 * -------
 * The function reads twelve entries of the TOC, which follow each other
 * in the order the code first reads them, the first time with
 * `lfs f2,0x72B4(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes twelve
 * four-byte entries (`.tc32`) for the file, the link lays them from the
 * slot, and the SDK's linker computes the displacements from the base,
 * which it takes 0x8000 past the start of the output's `.got`.  The bytes
 * of the entries are compared too: an entry that holds a constant is the
 * constant itself, so the literal of the source is checked bit for bit.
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
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_22C9F8_s0`, `struct sub_22C9F8_s1` stand for what a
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
 * * The name.  `sub_22C9F8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_22C9F8_s0;
struct sub_22C9F8_s1;
struct sub_22C9F8_s0 {
    char pad_0[0x24];
    char *f_24;
};
struct sub_22C9F8_s1 {
    struct sub_22C9F8_s0 *f_0;
    char pad_4[0x10];
    unsigned int f_14;
    char pad_18[0x2C];
    float f_44;
};

extern "C" {
extern void sub_218778(void *, int, float, float, float, float);
extern void sub_218790(void *, float, float, float, float);
extern void sub_2187B0(void *, int, int, float, float, float);
extern void sub_2187D0(void *, float, float, float);
extern void sub_218800(void *, int, int);
extern void sub_218CF0(void *);
}

extern "C" void sub_22C9F8(struct sub_22C9F8_s1 *p0)
{
    sub_218800(p0, 3, 1);
    sub_218778(p0, 0x23, 23.0f, 0.0f, 0.0f, 0.0f);
    sub_218790(p0, 14.0f, 0.75f, 40.0f, 20.0f);
    sub_2187D0(p0, 0.0f, 17.0f, 25.0f);
    sub_2187B0(p0, 0x146, 2, 0.3f, 17.0f, 18.0f);
    struct sub_22C9F8_s0 *v0 = p0->f_0;
    char *v1 = v0->f_24;
    ((void (*)(void *, unsigned int, float, float, float))v1)(p0,
     p0->f_14,
     0.0f,
     1.0f,
     0.05f);
    sub_218CF0(p0);
    if (p0->f_44 > 0.75f) {
        p0->f_44 = 0.75f;
    }
}
