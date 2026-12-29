/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_C3710`
 * Address  : 0x000C3710
 * Extent   : 0x000C3710 .. 0x000C3800 (240 bytes, 60 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_11840`, at 0x00011840 (disc)
 * Callee   : `sub_123A0`, at 0x000123A0 (disc)
 * Callee   : `sub_12DA0`, at 0x00012DA0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x0089021C, 0x00890220, 0x00890224 (disc),
 *            the slots of the three TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 240 bytes at
 *            0x000C3710 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_C3710.cpp
 *     disc: match: 240 bytes at 0xC3710, and its TOC entries at 0x89021C,
 *       0x890220, 0x890224
 *
 * What the code does
 * ------------------
 * It calls `sub_123A0` and writes two fields. It tests `r0 == 0`: when it
 * holds, it calls `sub_11840` and `sub_11230`. It calls `sub_12DA0`.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads three entries of the TOC, the first time with
 * `lfs f1,0x2EC(r2)`; they follow each other, but the code first reads
 * them in another order than the disc lays them.  The compiler writes a
 * file's entries in the order of their first use, so another function of
 * the game's file reads one of them first, or the compiler's order of
 * their first use is not the code's.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * each slot is the base plus a displacement of the code, the `Slots`
 * line.  The gate compiles the file to the compiler's assembly, gives
 * each entry (`.tc32`) a section of its own, and links each at the slot
 * of the `Slots` line that holds its value on the disc, one slot each;
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds a constant is the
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
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_C3710_s0`, `struct sub_C3710_s1`, `struct sub_C3710_s2`,
 *   `struct sub_C3710_s3`, `struct sub_C3710_s4`, `struct sub_C3710_s5`,
 *   `struct sub_C3710_s6` stand for what a pointer points to: only the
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
 * * The name.  `sub_C3710` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_C3710_s0;
struct sub_C3710_s1;
struct sub_C3710_s2;
struct sub_C3710_s3;
struct sub_C3710_s4;
struct sub_C3710_s5;
struct sub_C3710_s6;
struct sub_C3710_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_C3710_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_C3710_s2 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_C3710_s3 {
    char pad_0[0x54];
    struct sub_C3710_s0 *f_54;
};
struct sub_C3710_s4 {
    char pad_0[0x54];
    struct sub_C3710_s1 *f_54;
};
struct sub_C3710_s5 {
    char pad_0[0x54];
    struct sub_C3710_s2 *f_54;
};
struct sub_C3710_s6 {
    char pad_0[0x4];
    struct sub_C3710_s5 *f_4;
    char pad_8[0x38];
    unsigned int f_40;
    unsigned int f_44;
};

extern "C" {
extern void sub_11230(void *, void *, float, float, float);
extern int sub_11840(unsigned int, int, int);
extern char *sub_123A0(unsigned int);
extern void sub_12DA0(void *, void *, float, float, float);
}

extern "C" void sub_C3710(struct sub_C3710_s6 *p0,
                          unsigned int p1,
                          unsigned int p2)
{
    p0->f_44 = p2;
    p0->f_40 = p1;
    char *r0 = sub_123A0((unsigned int)p0->f_4);
    if (r0 == 0) {
        int r3 = sub_11840((unsigned int)p0->f_4, 1, 0);
        struct sub_C3710_s5 *v0 = p0->f_4;
        struct sub_C3710_s2 *v1 = v0->f_54;
        sub_11230(v0, (void *)((r3 << 5) + v1->f_40), 0.0f, 1.0f, 0.05f);
    }
    struct sub_C3710_s3 *v2 = (struct sub_C3710_s3 *)p0->f_4;
    struct sub_C3710_s0 *v3 = v2->f_54;
    sub_12DA0(v2, (void *)((p0->f_40 << 5) + v3->f_40), 0.0f, 0.0f, 0.0f);
    struct sub_C3710_s4 *v4 = (struct sub_C3710_s4 *)p0->f_4;
    struct sub_C3710_s1 *v5 = v4->f_54;
    sub_12DA0(v4, (void *)((p0->f_44 << 5) + v5->f_40), 0.0f, 0.0f, 0.0f);
}
