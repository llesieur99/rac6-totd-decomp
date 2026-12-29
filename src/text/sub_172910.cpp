/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls `sub_11230` and `sub_14000`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_172910`
 * Address  : 0x00172910
 * Extent   : 0x00172910 .. 0x001729F0 (224 bytes, 56 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00892E84, 0x00892E90, 0x00892E94, 0x00892E98,
 *            0x00892E9C, 0x00892EA0 (disc),
 *            the slots of the six TOC entries it reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 224 bytes at
 *            0x00172910 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_172910.cpp
 *     disc: match: 224 bytes at 0x172910, and its TOC entries at 0x892E84,
 *       0x892E90, 0x892E94, 0x892E98, 0x892E9C, 0x892EA0
 *
 * What the code does
 * ------------------
 * It writes one field. It tests `v0 != 0`: when it holds, it calls
 * `sub_11230` and writes one field. It calls `sub_14000`. It tests
 * `r0 != 0`: when it holds, it writes three fields.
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
 * The function reads six entries of the TOC, the first time with
 * `lfs f1,0x2F58(r2)`; they do not follow each other.  The compiler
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
 *   `struct sub_172910_s0`, `struct sub_172910_s1`,
 *   `struct sub_172910_s2`, `struct sub_172910_s3`,
 *   `struct sub_172910_s4`, `struct sub_172910_s5` stand for what a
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
 * * The name.  `sub_172910` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_172910_s0;
struct sub_172910_s1;
struct sub_172910_s2;
struct sub_172910_s3;
struct sub_172910_s4;
struct sub_172910_s5;
struct sub_172910_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_172910_s1 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_172910_s2 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_172910_s3 {
    char pad_0[0x54];
    struct sub_172910_s2 *f_54;
};
struct sub_172910_s4 {
    char pad_0[0x14];
    struct sub_172910_s3 *f_14;
};
struct sub_172910_s5 {
    char pad_0[0x10];
    struct sub_172910_s4 *f_10;
    char pad_14[0x30];
    float f_44;
};

extern "C" {
extern struct sub_172910_s1 g_10731D00[];
extern char g_10731DA0[];
extern void sub_11230(void *, void *, float, float, float, float);
extern unsigned char sub_14000(void *, void *, float);
}

extern "C" void sub_172910(struct sub_172910_s5 *p0,
                           float f0,
                           float f1,
                           float f2,
                           float f3)
{
    struct sub_172910_s0 *q0 = (struct sub_172910_s0 *)((char *)p0 + 0x14);
    unsigned char v0 = q0->f_8;
    q0->f_8 = 0;
    if (v0 != 0) {
        struct sub_172910_s4 *v1 = p0->f_10;
        p0->f_44 = 2.0f;
        struct sub_172910_s3 *v2 = v1->f_14;
        struct sub_172910_s2 *v3 = v2->f_54;
        char *v4 = v3->f_40;
        char *q1 = v4 + 0x100;
        sub_11230(v2, q1, 0.0f, 1.0f, 0.25f, f3);
    }
    char *q2 = (char *)p0 + 0x44;
    unsigned char r0 = sub_14000(g_10731DA0, q2, 1.0f);
    if (r0 != 0) {
        q0->f_0 = 0;
        q0->f_8 = 1;
        float v5 = g_10731D00->f_b4;
        q0->f_4 = v5;
    }
}
