/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three loops: it calls `sub_466A60`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_35DC80`
 * Address  : 0x0035DC80
 * Extent   : 0x0035DC80 .. 0x0035DD98 (280 bytes, 70 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_466A60`, at 0x00466A60 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A194C (disc), the TOC entry it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 280 bytes at
 *            0x0035DC80 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A194C.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callee at
 * its retail address, its TOC entry at the slot and the TOC base at the
 * disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_35DC80.cpp
 *     disc: match: 280 bytes at 0x35DC80, and its TOC entries at 0x8A194C
 *
 * What the code does
 * ------------------
 * It calls `sub_466A60` and writes 17 fields. It runs a round `0x20`
 * times: each round, it writes one field. It runs a round `0x17` times:
 * each round, it writes three fields and moves its variable on. It runs a
 * round nine times: each round, it does nothing more. It writes two
 * fields.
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
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lfs f0,0x1A2C(r2)`.  The base is the module descriptor's for this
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
 * * The arrays.  The code adds a sign-extended index to a base and keeps
 *   a displacement in the access: the element of an array member, which
 *   GCC adds to its base in 64 bits, where a pointer plus an integer is
 *   summed on 32 bits and extended again (`clrldi`).
 *   `struct sub_35DC80_a0` stands for what holds the array: GCC keeps the
 *   part of a member's offset that is a multiple of 16 with the index and
 *   the rest in the displacement, so the offsets are chosen to give the
 *   disc's split (docs/COMPILER.md, an element of an array member); the
 *   array's length, and the layout around it, are not known, and `[1]` is
 *   written.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_35DC80_b1`, `struct sub_35DC80_s0` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The loops.  The form of each - `for` when it counts down the count
 *   register, `while` when its test comes first, `do` ... `while` when
 *   the first round runs at once - and the width and signedness of each
 *   test are the code's, and give the disc's layout of the blocks.  The
 *   loops' variables are the values a round hands to the next, named by
 *   their order (`x`); the authors may have walked the same values
 *   another way - an index rather than a pointer, a count kept apart -
 *   that gives the same bytes.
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
 * * The name.  `sub_35DC80` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_35DC80_s0;
struct sub_35DC80_s0 {
    char pad_0[0x418];
    unsigned int f_418;
    unsigned int f_41c;
    unsigned int f_420;
    unsigned int f_424;
    float f_428;
    unsigned int f_42c;
    unsigned int f_430;
    unsigned int f_434;
    unsigned int f_438;
    unsigned int f_43c;
    unsigned int f_440;
    unsigned int f_444;
    unsigned int f_448;
    unsigned int f_44c;
    unsigned int f_450;
    unsigned int f_454;
    unsigned int f_458;
    unsigned int f_45c;
    char pad_460[0x20];
    unsigned int f_480;
};

extern "C" {
extern void sub_466A60(void *);
}

struct sub_35DC80_a0 {
    char f_0;
    char pad_1[0x3];
};

struct sub_35DC80_b1 {
    char pad_0[0x45C];
    unsigned int f_45c[1];
};

extern "C" void sub_35DC80(struct sub_35DC80_s0 *p0)
{
    sub_466A60(p0);
    p0->f_428 = 1.0f;
    p0->f_418 = 0;
    p0->f_41c = 0;
    p0->f_420 = 0;
    p0->f_424 = 0;
    p0->f_42c = -1;
    p0->f_430 = -1;
    p0->f_434 = -1;
    p0->f_444 = 1;
    p0->f_448 = 0;
    p0->f_44c = 0;
    p0->f_450 = 0;
    p0->f_454 = 0;
    p0->f_458 = 0;
    p0->f_438 = 0;
    p0->f_43c = 0;
    p0->f_440 = 0;
    int i0;
    for (i0 = 0; i0 < 0x20; i0++) {
        *(unsigned int *)(0x284
                + ((char *)&((struct sub_35DC80_a0 *)p0)[i0])) = -1;
    }
    int x7 = 0;
    int i1;
    for (i1 = 0; i1 < 0x17; i1++) {
        *(unsigned int *)((x7 + (char *)p0) + 0x304) = 0;
        *(unsigned int *)((x7 + (char *)p0) + 0x360) = 0;
        *(unsigned int *)((x7 + (char *)p0) + 0x3BC) = 0;
        x7 += 4;
    }
    int i2;
    for (i2 = 0; i2 < 9; i2++) {
        ((struct sub_35DC80_b1 *)p0)->f_45c[i2] = 0;
    }
    p0->f_480 = 0;
    p0->f_45c = 1;
}
