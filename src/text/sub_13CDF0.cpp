/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls `sub_11230` and `sub_14000`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_13CDF0`
 * Address  : 0x0013CDF0
 * Extent   : 0x0013CDF0 .. 0x0013CF18 (296 bytes, 74 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008922D4, 0x008922E0, 0x008922E4, 0x008922E8,
 *            0x008922EC, 0x008922F0, 0x008922F4, 0x008922F8,
 *            0x008922FC (disc),
 *            the slots of the nine TOC entries it reads
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 296 bytes at
 *            0x0013CDF0 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_13CDF0.cpp
 *     disc: match: 296 bytes at 0x13CDF0, and its TOC entries at 0x8922D4,
 *       0x8922E0, 0x8922E4, 0x8922E8, 0x8922EC, 0x8922F0, 0x8922F4, 0x8922F8,
 *       0x8922FC
 *
 * What the code does
 * ------------------
 * It writes one field. It tests `v0 != 0`: when it holds, it calls
 * `sub_11230` and writes two fields; otherwise it calls `sub_14000` and
 * tests again.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads nine entries of the TOC, the first time with
 * `lfs f1,0x23C4(r2)`; they do not follow each other.  The compiler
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
 *   `struct sub_13CDF0_s0`, `struct sub_13CDF0_s1`,
 *   `struct sub_13CDF0_s2`, `struct sub_13CDF0_s3`,
 *   `struct sub_13CDF0_s4`, `struct sub_13CDF0_s5`,
 *   `struct sub_13CDF0_s6` stand for what a pointer points to: only the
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
 * * The name.  `sub_13CDF0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_13CDF0_s0;
struct sub_13CDF0_s1;
struct sub_13CDF0_s2;
struct sub_13CDF0_s3;
struct sub_13CDF0_s4;
struct sub_13CDF0_s5;
struct sub_13CDF0_s6;
struct sub_13CDF0_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_13CDF0_s1 {
    unsigned int f_0;
};
struct sub_13CDF0_s2 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_13CDF0_s3 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_13CDF0_s4 {
    char pad_0[0x54];
    struct sub_13CDF0_s3 *f_54;
};
struct sub_13CDF0_s5 {
    char pad_0[0x14];
    struct sub_13CDF0_s4 *f_14;
};
struct sub_13CDF0_s6 {
    char pad_0[0x10];
    struct sub_13CDF0_s5 *f_10;
    char pad_14[0x68];
    float f_7c;
};

extern "C" {
extern struct sub_13CDF0_s1 g_106755B0[];
extern struct sub_13CDF0_s2 g_10731D00[];
extern char g_10731DA0[];
extern void sub_11230(void *, void *, float, float, float);
extern unsigned char sub_14000(void *, void *, float, float);
}

extern "C" void sub_13CDF0(struct sub_13CDF0_s6 *p0, float f0, float f1)
{
    struct sub_13CDF0_s0 *q0 = (struct sub_13CDF0_s0 *)((char *)p0 + 0x70);
    char *q1 = (char *)p0 + 0x7C;
    unsigned char v0 = q0->f_8;
    q0->f_8 = 0;
    if (v0 != 0) {
        struct sub_13CDF0_s5 *v1 = p0->f_10;
        struct sub_13CDF0_s4 *v2 = v1->f_14;
        struct sub_13CDF0_s3 *v3 = v2->f_54;
        char *v4 = v3->f_40;
        char *q2 = v4 + 0x240;
        sub_11230(v2, q2, 0.0f, 1.0f, 0.1f);
        unsigned int v5 = g_106755B0->f_0;
        g_106755B0->f_0 = ((((v5 * 0x343FD) + 0x270000) - 0x613D) >> 1);
        p0->f_7c =
            ((((float)((((v5 * 0x343FD) + 0x270000) - 0x613D) >> 8)
                    * 5.9604645e-08f) * 0.5f) + 2.5f);
    } else {
        unsigned char r1 = sub_14000(g_10731DA0, q1, 1.0f, f1);
        if (r1 != 0) {
            q0->f_0 = 2;
            q0->f_8 = 1;
            float v6 = g_10731D00->f_b4;
            q0->f_4 = v6;
        }
    }
}
