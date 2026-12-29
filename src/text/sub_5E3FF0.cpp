/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with no tests: it writes 15 fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5E3FF0`
 * Address  : 0x005E3FF0
 * Extent   : 0x005E3FF0 .. 0x005E40CC (220 bytes, 55 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A8A8C (disc), the TOC entry it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 220 bytes at
 *            0x005E3FF0 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A8A8C.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entry
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so is the entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5E3FF0.cpp
 *     disc: match: 220 bytes at 0x5E3FF0, and its TOC entries at 0x8A8A8C
 *
 * What the code does
 * ------------------
 * It writes 15 fields.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends with the last of
 * its blocks, after the code of every test, and every byte of it is
 * compared.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lfs f9,-0x73D0(r2)`.  The base is the module descriptor's for this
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
 *   `struct sub_5E3FF0_s0`, `struct sub_5E3FF0_s1`,
 *   `struct sub_5E3FF0_s10`, `struct sub_5E3FF0_s11`,
 *   `struct sub_5E3FF0_s12`, `struct sub_5E3FF0_s13`,
 *   `struct sub_5E3FF0_s14`, `struct sub_5E3FF0_s15`,
 *   `struct sub_5E3FF0_s16`, `struct sub_5E3FF0_s17`,
 *   `struct sub_5E3FF0_s2`, `struct sub_5E3FF0_s3`,
 *   `struct sub_5E3FF0_s4`, `struct sub_5E3FF0_s5`,
 *   `struct sub_5E3FF0_s6`, `struct sub_5E3FF0_s7`,
 *   `struct sub_5E3FF0_s8`, `struct sub_5E3FF0_s9` stand for what a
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
 * * The name.  `sub_5E3FF0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_5E3FF0_s0;
struct sub_5E3FF0_s1;
struct sub_5E3FF0_s10;
struct sub_5E3FF0_s11;
struct sub_5E3FF0_s12;
struct sub_5E3FF0_s13;
struct sub_5E3FF0_s14;
struct sub_5E3FF0_s15;
struct sub_5E3FF0_s16;
struct sub_5E3FF0_s17;
struct sub_5E3FF0_s2;
struct sub_5E3FF0_s3;
struct sub_5E3FF0_s4;
struct sub_5E3FF0_s5;
struct sub_5E3FF0_s6;
struct sub_5E3FF0_s7;
struct sub_5E3FF0_s8;
struct sub_5E3FF0_s9;
struct sub_5E3FF0_s0 {
    float f_0;
};
struct sub_5E3FF0_s1 {
    char pad_0[0x4];
    float f_4;
};
struct sub_5E3FF0_s10 {
    char pad_0[0x28];
    float f_28;
};
struct sub_5E3FF0_s11 {
    char pad_0[0x2C];
    unsigned int f_2c;
};
struct sub_5E3FF0_s12 {
    char pad_0[0x30];
    float f_30;
};
struct sub_5E3FF0_s13 {
    char pad_0[0x34];
    float f_34;
};
struct sub_5E3FF0_s14 {
    char *f_0;
};
struct sub_5E3FF0_s15 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_5E3FF0_s16 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_5E3FF0_s17 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_5E3FF0_s2 {
    char pad_0[0x8];
    float f_8;
};
struct sub_5E3FF0_s3 {
    char pad_0[0xC];
    float f_c;
};
struct sub_5E3FF0_s4 {
    char pad_0[0x10];
    unsigned int f_10;
};
struct sub_5E3FF0_s5 {
    char pad_0[0x14];
    float f_14;
};
struct sub_5E3FF0_s6 {
    char pad_0[0x18];
    float f_18;
};
struct sub_5E3FF0_s7 {
    char pad_0[0x1C];
    float f_1c;
};
struct sub_5E3FF0_s8 {
    char pad_0[0x20];
    float f_20;
};
struct sub_5E3FF0_s9 {
    char pad_0[0x24];
    float f_24;
};

extern "C" void sub_5E3FF0(struct sub_5E3FF0_s14 *p0,
                           struct sub_5E3FF0_s15 *p1,
                           struct sub_5E3FF0_s16 *p2,
                           unsigned int p3,
                           struct sub_5E3FF0_s17 *p4)
{
    float v0 = p1->f_0;
    float v1 = p2->f_0;
    float v2 = p1->f_4;
    float v3 = p2->f_4;
    struct sub_5E3FF0_s0 *v4 = (struct sub_5E3FF0_s0 *)p0->f_0;
    float v5 = p1->f_8;
    float v6 = p2->f_8;
    v4->f_0 = (v0 + v1);
    struct sub_5E3FF0_s1 *v7 = (struct sub_5E3FF0_s1 *)p0->f_0;
    v7->f_4 = (v2 + v3);
    struct sub_5E3FF0_s2 *v8 = (struct sub_5E3FF0_s2 *)p0->f_0;
    v8->f_8 = (v5 + v6);
    struct sub_5E3FF0_s3 *v9 = (struct sub_5E3FF0_s3 *)p0->f_0;
    v9->f_c = 1.0f;
    struct sub_5E3FF0_s4 *v10 = (struct sub_5E3FF0_s4 *)p0->f_0;
    v10->f_10 = p3;
    struct sub_5E3FF0_s5 *v11 = (struct sub_5E3FF0_s5 *)p0->f_0;
    float v12 = p4->f_0;
    v11->f_14 = v12;
    struct sub_5E3FF0_s6 *v13 = (struct sub_5E3FF0_s6 *)p0->f_0;
    float v14 = p4->f_4;
    v13->f_18 = v14;
    float v15 = p1->f_0;
    float v16 = p2->f_0;
    float v17 = p1->f_4;
    float v18 = p2->f_4;
    struct sub_5E3FF0_s7 *v19 = (struct sub_5E3FF0_s7 *)p0->f_0;
    float v20 = p1->f_8;
    float v21 = p2->f_8;
    v19->f_1c = (v15 - v16);
    struct sub_5E3FF0_s8 *v22 = (struct sub_5E3FF0_s8 *)p0->f_0;
    v22->f_20 = (v17 - v18);
    struct sub_5E3FF0_s9 *v23 = (struct sub_5E3FF0_s9 *)p0->f_0;
    v23->f_24 = (v20 - v21);
    struct sub_5E3FF0_s10 *v24 = (struct sub_5E3FF0_s10 *)p0->f_0;
    v24->f_28 = 1.0f;
    struct sub_5E3FF0_s11 *v25 = (struct sub_5E3FF0_s11 *)p0->f_0;
    v25->f_2c = p3;
    struct sub_5E3FF0_s12 *v26 = (struct sub_5E3FF0_s12 *)p0->f_0;
    float v27 = p4->f_8;
    v26->f_30 = v27;
    struct sub_5E3FF0_s13 *v28 = (struct sub_5E3FF0_s13 *)p0->f_0;
    float v29 = p4->f_c;
    v28->f_34 = v29;
    char *v30 = p0->f_0;
    p0->f_0 = (v30 + 0x38);
}
