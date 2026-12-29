/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls `sub_48F488` and `sub_48F4B0`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_495360`
 * Address  : 0x00495360
 * Extent   : 0x00495360 .. 0x00495428 (200 bytes, 50 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_48F488`, at 0x0048F488 (disc)
 * Callee   : `sub_48F4B0`, at 0x0048F4B0 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A6B30 (disc), the TOC entry it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 200 bytes at
 *            0x00495360 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A6B30.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_495360.cpp
 *     disc: match: 200 bytes at 0x495360, and its TOC entries at 0x8A6B30
 *
 * What the code does
 * ------------------
 * It tests `v0 != 0`: when it holds, it writes four fields; otherwise it
 * writes three fields. It calls `sub_48F488` and `sub_48F4B0`.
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
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lfs f1,0x6C10(r2)`.  The base is the module descriptor's for this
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
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_495360_s0`, `struct sub_495360_s1`,
 *   `struct sub_495360_s2`, `struct sub_495360_s3`,
 *   `struct sub_495360_s4` stand for what a pointer points to: only the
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
 * * The name.  `sub_495360` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_495360_s0;
struct sub_495360_s1;
struct sub_495360_s2;
struct sub_495360_s3;
struct sub_495360_s4;
struct sub_495360_s0 {
    char pad_0[0x1C];
    struct sub_495360_s2 *f_1c;
};
struct sub_495360_s1 {
    char pad_0[0x1C];
    unsigned int f_1c;
};
struct sub_495360_s2 {
    char pad_0[0x18];
    unsigned int f_18;
};
struct sub_495360_s3 {
    struct sub_495360_s1 *f_0;
};
struct sub_495360_s4 {
    char pad_0[0x18];
    unsigned int f_18;
    unsigned int f_1c;
};

extern "C" {
extern void sub_48F488(void *, float);
extern void sub_48F4B0(void *, int);
}

extern "C" void sub_495360(struct sub_495360_s3 *p0, struct sub_495360_s4 *p1)
{
    struct sub_495360_s0 *v0 = (struct sub_495360_s0 *)p0->f_0;
    if (v0 != 0) {
        struct sub_495360_s2 *v1 = v0->f_1c;
        v1->f_18 = (unsigned int)p1;
        p1->f_18 = (unsigned int)p0->f_0;
        p1->f_1c = (unsigned int)v1;
        struct sub_495360_s1 *v2 = p0->f_0;
        v2->f_1c = (unsigned int)p1;
    } else {
        p0->f_0 = (struct sub_495360_s1 *)p1;
        p1->f_18 = (unsigned int)p1;
        p1->f_1c = (unsigned int)p1;
    }
    sub_48F488(p1, 0.0f);
    sub_48F4B0(p1, 0x11);
}
