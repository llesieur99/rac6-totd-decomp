/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls `sub_BBD40` and `sub_10A20`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_BEBB8`
 * Address  : 0x000BEBB8
 * Extent   : 0x000BEBB8 .. 0x000BECB0 (248 bytes, 62 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_10A20`, at 0x00010A20 (disc)
 * Callee   : `sub_BBD40`, at 0x000BBD40 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00890148, 0x00890178, 0x0089017C (disc),
 *            the slots of the three TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 248 bytes at
 *            0x000BEBB8 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_BEBB8.cpp
 *     disc: match: 248 bytes at 0xBEBB8, and its TOC entries at 0x890148,
 *       0x890178, 0x89017C
 *
 * What the code does
 * ------------------
 * It calls `sub_BBD40` and writes one field. It tests `p0->f_5bc == 0`:
 * when it holds, it calls `sub_10A20`. It writes one field. It tests a
 * condition: when it holds, it writes one field. It tests a condition:
 * when it holds, it writes one field.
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
 * The function reads three entries of the TOC, the first time with
 * `lfs f13,0x210(r2)`; they do not follow each other.  The compiler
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
 * entry that holds a constant is the constant itself, so the literal of
 * the source is checked bit for bit.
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
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_BEBB8_s0`, `struct sub_BEBB8_s1`, `struct sub_BEBB8_s2`,
 *   `struct sub_BEBB8_s3`, `struct sub_BEBB8_s4` stand for what a pointer
 *   points to: only the fields the code reaches are written, at their
 *   offsets, named by them, with padding between them; the rest of the
 *   layout is unknown.  The code reaches the fields through the structure
 *   because the compiler then keeps each field's offset in the load or
 *   store that uses it, as the disc does; a byte pointer plus an offset
 *   makes it compute the address apart when the code reaches the same
 *   field twice.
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
 * * The name.  `sub_BEBB8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_BEBB8_s0;
struct sub_BEBB8_s1;
struct sub_BEBB8_s2;
struct sub_BEBB8_s3;
struct sub_BEBB8_s4;
struct sub_BEBB8_s0 {
    char pad_0[0x54];
    struct sub_BEBB8_s2 *f_54;
    char pad_58[0x78];
    float f_d0;
    char pad_d4[0x9C];
    unsigned char f_170;
};
struct sub_BEBB8_s1 {
    char pad_0[0x2C];
    float f_2c;
};
struct sub_BEBB8_s2 {
    char pad_0[0x1E];
    unsigned char f_1e;
};
struct sub_BEBB8_s3 {
    char pad_0[0x14];
    struct sub_BEBB8_s0 *f_14;
    char pad_18[0x14];
    struct sub_BEBB8_s1 *f_2c;
    char pad_30[0x4F0];
    float f_520;
    char pad_524[0x98];
    unsigned char f_5bc;
};
struct sub_BEBB8_s4 {
    float f_0;
    char pad_4[0x20];
    float f_24;
    unsigned int f_28;
    char pad_2c[0x8];
    unsigned int f_34;
};

extern "C" {
extern void sub_10A20(void *, void *);
extern void sub_BBD40(void *, float, int);
}

extern "C" void sub_BEBB8(struct sub_BEBB8_s3 *p0, struct sub_BEBB8_s4 *p1)
{
    p0->f_2c = (struct sub_BEBB8_s1 *)p1;
    char *q0 = (char *)p0 + 0x120;
    sub_BBD40(q0, p1->f_0, (int)p1->f_28);
    char *q1 = (char *)p0 + 0x30;
    if (p0->f_5bc == 0) {
        sub_10A20(q1, p1);
    }
    p0->f_520 = p1->f_24;
    if (__builtin_fabsf(((p0->f_14)->f_d0 - 1.0f)) < 0.001f && p0->f_2c != 0
            && (p0->f_2c)->f_2c > 0.01f) {
        (p0->f_14)->f_d0 = (p0->f_2c)->f_2c;
    }
    if (((p0->f_14)->f_54)->f_1e >= p1->f_34 && (p0->f_14)->f_170 == 0) {
        (p0->f_14)->f_170 = p1->f_34;
    }
}
