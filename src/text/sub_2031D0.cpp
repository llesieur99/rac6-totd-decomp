/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls `sub_241F88`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_2031D0`
 * Address  : 0x002031D0
 * Extent   : 0x002031D0 .. 0x0020328C (188 bytes, 47 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_241F88`, at 0x00241F88 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x00895F34 (disc), the TOC entry it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 188 bytes at
 *            0x002031D0 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x00895F34.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callee at
 * its retail address, its TOC entry at the slot and the TOC base at the
 * disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_2031D0.cpp
 *     disc: match: 188 bytes at 0x2031D0, and its TOC entries at 0x895F34
 *
 * What the code does
 * ------------------
 * It calls `sub_241F88`. It tests `q0->f_54 == 0`: when it holds, it
 * tests again.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lfs f11,0x5FFC(r2)`.  The base is the module descriptor's for this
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
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_2031D0_s0`, `struct sub_2031D0_s1`,
 *   `struct sub_2031D0_s2`, `struct sub_2031D0_s3`,
 *   `struct sub_2031D0_s4` stand for what a pointer points to: only the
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
 * * The name.  `sub_2031D0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_2031D0_s0;
struct sub_2031D0_s1;
struct sub_2031D0_s2;
struct sub_2031D0_s3;
struct sub_2031D0_s4;
struct sub_2031D0_s0 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_2031D0_s1 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_2031D0_s2 {
    char pad_0[0x54];
    unsigned int f_54;
    unsigned int f_58;
};
struct sub_2031D0_s3 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_2031D0_s4 {
    char pad_0[0x4];
    char *f_4;
    char pad_8[0x5C];
    char *f_64;
};

extern "C" {
extern void sub_241F88(void *);
}

extern "C" void sub_2031D0(struct sub_2031D0_s4 *p0)
{
    sub_241F88(p0);
    char *v0 = p0->f_64;
    struct sub_2031D0_s2 *q0 = (struct sub_2031D0_s2 *)(v0 + 0x1FC0);
    struct sub_2031D0_s1 *q2 = (struct sub_2031D0_s1 *)(v0 + 0x1440);
    struct sub_2031D0_s0 *q1 = (struct sub_2031D0_s0 *)(v0 + 0x1310);
    if (q0->f_54 == 0) {
        char *v1 = p0->f_4;
        struct sub_2031D0_s3 *q3 = (struct sub_2031D0_s3 *)(v1 + 0x30);
        if (((((q3->f_0 - q1->f_0) * q2->f_0)
                + ((q3->f_4 - q1->f_4) * q2->f_4))
                        + ((q3->f_8 - q1->f_8) * q2->f_8)) < -0.5f) {
            q0->f_54 = 1;
            q0->f_58 = 1;
        }
    }
}
