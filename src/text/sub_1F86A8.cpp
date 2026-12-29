/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_1F86A8`
 * Address  : 0x001F86A8
 * Extent   : 0x001F86A8 .. 0x001F87F8 (336 bytes, 84 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_13550`, at 0x00013550 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00895A24, 0x00895A2C, 0x00895A30, 0x00895A34,
 *            0x00895A38 (disc),
 *            the slots of the five TOC entries it reads
 * Global   : `g_10063B30`, at 0x10063B30 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 336 bytes at
 *            0x001F86A8 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_1F86A8.cpp
 *     disc: match: 336 bytes at 0x1F86A8, and its TOC entries at 0x895A24,
 *       0x895A2C, 0x895A30, 0x895A34, 0x895A38
 *
 * What the code does
 * ------------------
 * It calls `sub_11230` and `sub_137E0` and `sub_13550` and writes seven
 * fields. It tests `r2 != 0`: when it holds, it does nothing more. It
 * calls `sub_11070` and writes four fields.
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
 * The function reads five entries of the TOC, the first time with
 * `lwz r27,0x5AF4(r2)`; they do not follow each other.  The compiler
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
 * entry that holds the address of a global is relocated to the global,
 * which the link places at its disc address; an entry that holds a
 * constant is the constant itself, so the literal of the source is
 * checked bit for bit.
 *
 * The frame
 * ---------
 * The locals `l0` and `l1` are in the frame of 320 bytes, above the 112
 * bytes it starts with - the link area and the parameter area of the
 * calls it makes - and below the registers it saves; the size of the
 * frame is the compiler's, from the locals' sizes.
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
 * * The arguments of `sub_11070`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5` is its own.
 * * The arguments of `sub_137E0`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_1F86A8_l0`, `struct sub_1F86A8_l1`,
 *   `struct sub_1F86A8_s0`, `struct sub_1F86A8_s1`,
 *   `struct sub_1F86A8_s10`, `struct sub_1F86A8_s11`,
 *   `struct sub_1F86A8_s2`, `struct sub_1F86A8_s3`,
 *   `struct sub_1F86A8_s4`, `struct sub_1F86A8_s5`,
 *   `struct sub_1F86A8_s6`, `struct sub_1F86A8_s7`,
 *   `struct sub_1F86A8_s8`, `struct sub_1F86A8_s9` stand for what a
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
 * * The globals.  Their types are not known: a global the code reaches by
 *   fields is declared as an array of the structure the code reaches,
 *   which places its first field at the global's address; `g_` and the
 *   address on the disc make their aliases.
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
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
 * * The name.  `sub_1F86A8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_1F86A8_l0 {
    unsigned int f_0;
    char pad_4[12];
};
struct sub_1F86A8_l1 {
    unsigned int f_0;
    char pad_4[92];
    unsigned int f_60;
    unsigned int f_64;
    char pad_68[22];
    unsigned char f_7e;
    char pad_7f[1];
};

struct sub_1F86A8_s0;
struct sub_1F86A8_s1;
struct sub_1F86A8_s10;
struct sub_1F86A8_s11;
struct sub_1F86A8_s2;
struct sub_1F86A8_s3;
struct sub_1F86A8_s4;
struct sub_1F86A8_s5;
struct sub_1F86A8_s6;
struct sub_1F86A8_s7;
struct sub_1F86A8_s8;
struct sub_1F86A8_s9;
struct sub_1F86A8_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_1F86A8_s1 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_1F86A8_s10 {
    char pad_0[0x1DF1];
    unsigned char f_1df1;
};
struct sub_1F86A8_s11 {
    char pad_0[0x14];
    struct sub_1F86A8_s6 *f_14;
    char pad_18[0x10];
    unsigned int f_28;
    float f_2c;
};
struct sub_1F86A8_s2 {
    unsigned char f_0;
};
struct sub_1F86A8_s3 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_1F86A8_s4 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_1F86A8_s5 {
    char pad_0[0x54];
    struct sub_1F86A8_s4 *f_54;
};
struct sub_1F86A8_s6 {
    char pad_0[0x1338];
    unsigned int f_1338;
};
struct sub_1F86A8_s7 {
    char pad_0[0x14];
    struct sub_1F86A8_s5 *f_14;
};
struct sub_1F86A8_s8 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_1F86A8_s9 {
    char pad_0[0x1FB4];
    unsigned char f_1fb4;
};

extern "C" {
extern struct sub_1F86A8_s2 g_10063B30[];
extern struct sub_1F86A8_s3 g_10731D00[];
extern void sub_11070(struct sub_1F86A8_l0 *, void *);
extern void sub_11230(void *, void *, float, float, float);
extern char *sub_13550(unsigned int);
extern void sub_137E0(void *, int);
}

extern "C" void sub_1F86A8(struct sub_1F86A8_s11 *p0)
{
    struct sub_1F86A8_l0 l0;
    struct sub_1F86A8_l1 l1;
    struct sub_1F86A8_s1 *q0 = (struct sub_1F86A8_s1 *)((char *)p0 + 0x18);
    struct sub_1F86A8_s6 *v0 = p0->f_14;
    q0->f_8 = 1;
    q0->f_0 = 0;
    q0->f_4 = g_10731D00->f_b4;
    struct sub_1F86A8_s7 *v1 = (struct sub_1F86A8_s7 *)p0->f_14;
    struct sub_1F86A8_s5 *v2 = v1->f_14;
    struct sub_1F86A8_s4 *v3 = v2->f_54;
    char *v4 = v3->f_40;
    char *q1 = v4 + 0x980;
    sub_11230(v2, q1, 0.0f, 1.0f, 0.2f);
    char *v5 = (char *)p0->f_14;
    struct sub_1F86A8_s0 *q2 = (struct sub_1F86A8_s0 *)(v5 + 0x1F7C);
    q2->f_0 = 1;
    q2->f_8 = 1;
    q2->f_4 = g_10731D00->f_b4;
    g_10063B30->f_0 = 0;
    sub_137E0(&l1, 0x16);
    char *r2 = sub_13550(v0->f_1338);
    if (r2 != 0) {
        l1.f_60 = (unsigned int)r2;
    }
    struct sub_1F86A8_s8 *v6 = (struct sub_1F86A8_s8 *)p0->f_14;
    l1.f_7e = 1;
    l1.f_0 = v6->f_14;
    l1.f_64 = 1;
    sub_11070(&l0, &l1);
    struct sub_1F86A8_s9 *v7 = (struct sub_1F86A8_s9 *)p0->f_14;
    p0->f_28 = l0.f_0;
    v7->f_1fb4 = 0;
    struct sub_1F86A8_s10 *v8 = (struct sub_1F86A8_s10 *)p0->f_14;
    p0->f_2c = 0.0f;
    v8->f_1df1 = 0;
}
