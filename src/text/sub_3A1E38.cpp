/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with a loop: it calls `sub_3A7650`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_3A1E38`
 * Address  : 0x003A1E38
 * Extent   : 0x003A1E38 .. 0x003A1F08 (208 bytes, 52 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_3A7650`, at 0x003A7650 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A2EF8 (disc), the first of the two TOC entries it reads
 * Function : `sub_3A1F08`, at 0x003A1F08 (disc), its descriptor at 0x00871678
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 208 bytes at
 *            0x003A1E38 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008A2EF8.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callee at
 * its retail address, its TOC entries at the slot and the TOC base at the
 * disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_3A1E38.cpp
 *     disc: match: 208 bytes at 0x3A1E38, and its TOC entries at 0x8A2EF8
 *
 * What the code does
 * ------------------
 * It calls `sub_3A7650` and writes one field. It runs a round `0xA`
 * times: each round, it writes three fields and moves its variables on.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.  Its last 4 bytes are a `nop` the assembler writes, and the disc
 * has it before the next function: the compiler aligns on eight bytes the
 * head of a loop and a label only a branch reaches (`.p2align 3`), the
 * function's section takes that alignment, and its size is rounded to it.
 *
 * The TOC ------- The function reads two entries of the TOC, which follow
 * each other in the order the code first reads them, the first time with
 * `lwz r0,0x2FD8(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes two four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds a constant is the
 * constant itself, so the literal of the source is checked bit for bit;
 * an entry that holds the address of a function holds its descriptor's -
 * the function's name - and the link places the name at the descriptor
 * the disc has for it, the `Function` line; the gate checks that this
 * descriptor's first word is the function's code and its second a TOC
 * base.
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
 *   `struct sub_3A1E38_s0`, `struct sub_3A1E38_s1`,
 *   `struct sub_3A1E38_s2`, `struct sub_3A1E38_s3` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The loop.  Its form - `for` when it counts down the count register,
 *   `while` when its test comes first, `do` ... `while` when the first
 *   round runs at once - and the width and signedness of its test are the
 *   code's, and give the disc's layout of the blocks.  Its variables are
 *   the values a round hands to the next, named by their order (`x`); the
 *   authors may have walked the same values another way - an index rather
 *   than a pointer, a count kept apart - that gives the same bytes.
 * * The function whose address the code takes.  Its type is not known:
 *   `void (void)` is written, and the address of a function is the same
 *   whatever its type.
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
 * * The name.  `sub_3A1E38` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_3A1E38_s0;
struct sub_3A1E38_s1;
struct sub_3A1E38_s2;
struct sub_3A1E38_s3;
struct sub_3A1E38_s0 {
    char pad_0[0x30];
    float f_30;
};
struct sub_3A1E38_s1 {
    char pad_0[0x34];
    float f_34;
};
struct sub_3A1E38_s2 {
    char pad_0[0x38];
    float f_38;
};
struct sub_3A1E38_s3 {
    char pad_0[0x14];
    struct sub_3A1E38_s2 *f_14;
    char pad_18[0x2C];
    unsigned int f_44;
};

extern "C" {
extern void sub_3A1F08(void);
extern int sub_3A7650(void *);
}

extern "C" void sub_3A1E38(struct sub_3A1E38_s3 *p0)
{
    int r0 = sub_3A7650(p0);
    p0->f_44 = (unsigned int)sub_3A1F08;
    int x12 = 0;
    char *x13 = ((char *)p0 + 0x80);
    int i0;
    for (i0 = 0; i0 < 0xA; i0++) {
        struct sub_3A1E38_s0 *v0 = (struct sub_3A1E38_s0 *)p0->f_14;
        float v1 = v0->f_30;
        *(float *)x13 = v1;
        struct sub_3A1E38_s1 *v2 = (struct sub_3A1E38_s1 *)p0->f_14;
        float v3 = v2->f_34;
        *(float *)(x13 + 0x4) = v3;
        struct sub_3A1E38_s2 *v4 = p0->f_14;
        float v5 = v4->f_38;
        *(float *)(x13 + 0x8) =
            (v5 - (((float)(int)x12 + (float)(int)x12) + 5.0f));
        x12++;
        x13 += 0x10;
    }
}
