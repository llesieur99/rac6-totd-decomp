/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of twelve calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_265F10`
 * Address  : 0x00265F10
 * Extent   : 0x00265F10 .. 0x002661DC (716 bytes, 179 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_252858`, at 0x00252858 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00898850, 0x00898854, 0x00898858, 0x0089885C,
 *            0x00898860, 0x00898864, 0x00898868, 0x0089886C,
 *            0x00898870, 0x00898874, 0x00898878, 0x0089887C,
 *            0x00898880, 0x00898884, 0x00898888, 0x0089888C,
 *            0x00898890 (disc),
 *            the slots of the 17 TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 716 bytes at
 *            0x00265F10 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callee at
 * its retail address, its TOC entries at their slots and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_265F10.cpp
 *     disc: match: 716 bytes at 0x265F10, and its TOC entries at 0x898850,
 *       0x898854, 0x898858, 0x89885C, 0x898860, 0x898864, 0x898868, 0x89886C,
 *       0x898870, 0x898874, 0x898878, 0x89887C, 0x898880, 0x898884, 0x898888,
 *       0x89888C, 0x898890
 *
 * What the code does
 * ------------------
 * It writes the float constant -200.0 into the float field at 0x0 of the
 * member 0x4 bytes into its first argument; it writes the float constant
 * -35.0 into the float field at 0x4 of the member 0x4 bytes into its
 * first argument; it writes the float constant 200.0 into the float field
 * at 0x8 of the member 0x4 bytes into its first argument; it writes the
 * float constant 35.0 into the float field at 0xC of the member 0x4 bytes
 * into its first argument. It calls `sub_252858` and passes it two
 * arguments: its first argument and 1. It writes five fields, at offsets
 * from 0x0 to 0x68 of two objects. It then calls `sub_252858` and passes
 * it two arguments: its first argument and 1. It writes 0 into the 32-bit
 * field at 0x0 of the member 0x70 bytes into its first argument; it
 * writes 0 into the 32-bit field at 0x4 of the member 0x70 bytes into its
 * first argument; it writes the float constant 30.0 into the float field
 * at 0x8 of the member 0x70 bytes into its first argument; it writes the
 * float constant 32.0 into the float field at 0xC of the member 0x70
 * bytes into its first argument. It then calls `sub_252858` and passes it
 * two arguments: the address 0x6C bytes into its first argument and 1. It
 * writes five fields, at offsets from 0x0 to 0x68 of two objects. It then
 * calls `sub_252858` and passes it two arguments: the address 0x6C bytes
 * into its first argument and 1. It writes the float constant 370.0 into
 * the float field at 0x0 of the member 0x11C bytes into its first
 * argument; it writes 0 into the 32-bit field at 0x4 of the member 0x11C
 * bytes into its first argument; it writes the float constant 400.0 into
 * the float field at 0x8 of the member 0x11C bytes into its first
 * argument; it writes the float constant 32.0 into the float field at 0xC
 * of the member 0x11C bytes into its first argument. It then calls
 * `sub_252858` and passes it two arguments: the address 0x118 bytes into
 * its first argument and 1. It writes five fields, at offsets from 0x0 to
 * 0x68 of two objects. It then calls `sub_252858` and passes it two
 * arguments: the address 0x118 bytes into its first argument and 1. It
 * writes the float constant 30.0 into the float field at 0x0 of the
 * member 0x1C8 bytes into its first argument; it writes the float
 * constant 6.0 into the float field at 0x4 of the member 0x1C8 bytes into
 * its first argument; it writes the float constant 370.0 into the float
 * field at 0x8 of the member 0x1C8 bytes into its first argument; it
 * writes the float constant 10.0 into the float field at 0xC of the
 * member 0x1C8 bytes into its first argument. It then calls `sub_252858`
 * and passes it two arguments: the address 0x1C4 bytes into its first
 * argument and 1. It writes five fields, at offsets from 0x0 to 0x68 of
 * two objects. It then calls `sub_252858` and passes it two arguments:
 * the address 0x1C4 bytes into its first argument and 1. It writes the
 * float constant 32.0 into the float field at 0x0 of the member 0x274
 * bytes into its first argument; it writes the float constant 12.0 into
 * the float field at 0x4 of the member 0x274 bytes into its first
 * argument; it writes the float constant 368.0 into the float field at
 * 0x8 of the member 0x274 bytes into its first argument; it writes the
 * float constant 32.0 into the float field at 0xC of the member 0x274
 * bytes into its first argument. It then calls `sub_252858` and passes it
 * two arguments: the address 0x270 bytes into its first argument and 1.
 * It writes five fields, at offsets from 0x0 to 0x68 of two objects. It
 * then calls `sub_252858` and passes it two arguments: the address 0x270
 * bytes into its first argument and 1. It writes the float constant 34.0
 * into the float field at 0x0 of the member 0x320 bytes into its first
 * argument; it writes the float constant 14.0 into the float field at 0x4
 * of the member 0x320 bytes into its first argument; it writes the float
 * constant 366.0 into the float field at 0x8 of the member 0x320 bytes
 * into its first argument; it writes the float constant 30.0 into the
 * float field at 0xC of the member 0x320 bytes into its first argument.
 * It then calls `sub_252858` and passes it two arguments: the address
 * 0x31C bytes into its first argument and 1. It writes five fields, at
 * offsets from 0x0 to 0x68 of two objects. It then calls `sub_252858` and
 * passes it two arguments: the address 0x31C bytes into its first
 * argument and 1.
 *
 * The extent
 * ----------
 * A frame and twelve calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callee is placed at the address the disc's own `bl` names, and the link
 * step applies the SDK's call rule.  `sub_252858` is not a function of
 * the game but a TOC-adjusting stub the linker put between the functions:
 * the call goes through it, and the link step writes the TOC restore
 * after the call, as the disc has it (docs/ABI.md, the stub groups and
 * the import stubs).
 *
 * The TOC
 * -------
 * The function reads 17 entries of the TOC, the first time with
 * `lfs f11,-0x76D0(r2)`; they follow each other, but the code first reads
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
 * * The arguments of `sub_252858`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r6`, `r7`, `r8`, `r9` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_265F10_s0`, `struct sub_265F10_s1`,
 *   `struct sub_265F10_s10`, `struct sub_265F10_s11`,
 *   `struct sub_265F10_s12`, `struct sub_265F10_s13`,
 *   `struct sub_265F10_s14`, `struct sub_265F10_s15`,
 *   `struct sub_265F10_s16`, `struct sub_265F10_s17`,
 *   `struct sub_265F10_s2`, `struct sub_265F10_s3`,
 *   `struct sub_265F10_s4`, `struct sub_265F10_s5`,
 *   `struct sub_265F10_s6`, `struct sub_265F10_s7`,
 *   `struct sub_265F10_s8`, `struct sub_265F10_s9` stand for what a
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_265F10` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_265F10_s0;
struct sub_265F10_s1;
struct sub_265F10_s10;
struct sub_265F10_s11;
struct sub_265F10_s12;
struct sub_265F10_s13;
struct sub_265F10_s14;
struct sub_265F10_s15;
struct sub_265F10_s16;
struct sub_265F10_s17;
struct sub_265F10_s2;
struct sub_265F10_s3;
struct sub_265F10_s4;
struct sub_265F10_s5;
struct sub_265F10_s6;
struct sub_265F10_s7;
struct sub_265F10_s8;
struct sub_265F10_s9;
struct sub_265F10_s0 {
    char pad_0[0x68];
    unsigned char f_68;
};
struct sub_265F10_s1 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_265F10_s10 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_265F10_s11 {
    char pad_0[0x68];
    unsigned char f_68;
};
struct sub_265F10_s12 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_265F10_s13 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_265F10_s14 {
    char pad_0[0x68];
    unsigned char f_68;
};
struct sub_265F10_s15 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_265F10_s16 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_265F10_s17 {
    char pad_0[0x68];
    unsigned char f_68;
};
struct sub_265F10_s2 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_265F10_s3 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_265F10_s4 {
    char pad_0[0x68];
    unsigned char f_68;
};
struct sub_265F10_s5 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_265F10_s6 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_265F10_s7 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_265F10_s8 {
    char pad_0[0x68];
    unsigned char f_68;
};
struct sub_265F10_s9 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};

extern "C" {
extern void sub_252858(void *, int);
}

extern "C" void sub_265F10(struct sub_265F10_s17 *p0)
{
    struct sub_265F10_s7 *q0 = (struct sub_265F10_s7 *)((char *)p0 + 0x4);
    q0->f_0 = -200.0f;
    q0->f_4 = -35.0f;
    q0->f_8 = 200.0f;
    q0->f_c = 35.0f;
    sub_252858(p0, 1);
    struct sub_265F10_s3 *q1 = (struct sub_265F10_s3 *)((char *)p0 + 0x14);
    q1->f_0 = 0.5f;
    q1->f_4 = 0.1f;
    q1->f_8 = 0.0f;
    q1->f_c = 0.0f;
    p0->f_68 = 1;
    sub_252858(p0, 1);
    struct sub_265F10_s1 *q2 = (struct sub_265F10_s1 *)((char *)p0 + 0x70);
    struct sub_265F10_s0 *q3 = (struct sub_265F10_s0 *)((char *)p0 + 0x6C);
    q2->f_0 = 0.0f;
    q2->f_4 = 0.0f;
    q2->f_8 = 30.0f;
    q2->f_c = 32.0f;
    sub_252858(q3, 1);
    struct sub_265F10_s2 *q4 = (struct sub_265F10_s2 *)((char *)p0 + 0x80);
    q4->f_0 = 0.0f;
    q4->f_4 = 0.0f;
    q4->f_8 = 0.0f;
    q4->f_c = 0.0f;
    q3->f_68 = 0;
    sub_252858(q3, 1);
    struct sub_265F10_s5 *q5 = (struct sub_265F10_s5 *)((char *)p0 + 0x11C);
    struct sub_265F10_s4 *q6 = (struct sub_265F10_s4 *)((char *)p0 + 0x118);
    q5->f_0 = 370.0f;
    q5->f_4 = 0.0f;
    q5->f_8 = 400.0f;
    q5->f_c = 32.0f;
    sub_252858(q6, 1);
    struct sub_265F10_s6 *q7 = (struct sub_265F10_s6 *)((char *)p0 + 0x12C);
    q7->f_0 = 0.0f;
    q7->f_4 = 0.0f;
    q7->f_8 = 0.0f;
    q7->f_c = 0.0f;
    q6->f_68 = 0;
    sub_252858(q6, 1);
    struct sub_265F10_s9 *q8 = (struct sub_265F10_s9 *)((char *)p0 + 0x1C8);
    struct sub_265F10_s8 *q9 = (struct sub_265F10_s8 *)((char *)p0 + 0x1C4);
    q8->f_0 = 30.0f;
    q8->f_4 = 6.0f;
    q8->f_8 = 370.0f;
    q8->f_c = 10.0f;
    sub_252858(q9, 1);
    struct sub_265F10_s10 *q10 = (struct sub_265F10_s10 *)((char *)p0 + 0x1D8);
    q10->f_0 = 0.0f;
    q10->f_4 = 0.0f;
    q10->f_8 = 0.0f;
    q10->f_c = 0.0f;
    q9->f_68 = 0;
    sub_252858(q9, 1);
    struct sub_265F10_s12 *q11 = (struct sub_265F10_s12 *)((char *)p0 + 0x274);
    struct sub_265F10_s11 *q12 = (struct sub_265F10_s11 *)((char *)p0 + 0x270);
    q11->f_0 = 32.0f;
    q11->f_4 = 12.0f;
    q11->f_8 = 368.0f;
    q11->f_c = 32.0f;
    sub_252858(q12, 1);
    struct sub_265F10_s13 *q13 = (struct sub_265F10_s13 *)((char *)p0 + 0x284);
    q13->f_0 = 0.0f;
    q13->f_4 = 0.0f;
    q13->f_8 = 0.0f;
    q13->f_c = 0.0f;
    q12->f_68 = 0;
    sub_252858(q12, 1);
    struct sub_265F10_s15 *q14 = (struct sub_265F10_s15 *)((char *)p0 + 0x320);
    struct sub_265F10_s14 *q15 = (struct sub_265F10_s14 *)((char *)p0 + 0x31C);
    q14->f_0 = 34.0f;
    q14->f_4 = 14.0f;
    q14->f_8 = 366.0f;
    q14->f_c = 30.0f;
    sub_252858(q15, 1);
    struct sub_265F10_s16 *q16 = (struct sub_265F10_s16 *)((char *)p0 + 0x330);
    q16->f_0 = 0.0f;
    q16->f_4 = 0.0f;
    q16->f_8 = 0.0f;
    q16->f_c = 0.0f;
    q15->f_68 = 0;
    sub_252858(q15, 1);
}
