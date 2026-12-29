/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with five tests: it calls six functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_20E8A8`
 * Address  : 0x0020E8A8
 * Extent   : 0x0020E8A8 .. 0x0020EA30 (392 bytes, 98 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_10410`, at 0x00010410 (disc)
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_11960`, at 0x00011960 (disc)
 * Callee   : `sub_12490`, at 0x00012490 (disc)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00896720, 0x00896740, 0x00896758, 0x00896774,
 *            0x00896778 (disc),
 *            the slots of the five TOC entries it reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 392 bytes at
 *            0x0020E8A8 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_20E8A8.cpp
 *     disc: match: 392 bytes at 0x20E8A8, and its TOC entries at 0x896720,
 *       0x896740, 0x896758, 0x896774, 0x896778
 *
 * What the code does
 * ------------------
 * It tests `v0 == 0`: when it holds, it calls `sub_10DC0` and tests
 * again; otherwise it tests again.
 *
 * The extent
 * ----------
 * A frame and six calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads five entries of the TOC, the first time with
 * `lfs f1,0x6840(r2)`; they do not follow each other.  The compiler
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
 * The local `l0` is in the frame of 192 bytes, above the 112 bytes it
 * starts with - the link area and the parameter area of the calls it
 * makes - and below the registers it saves; the size of the frame is the
 * compiler's, from the locals' sizes.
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
 * * The arguments of `sub_10410`.  The code hands it four, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r8`, `r10` is its own.
 * * The arguments of `sub_11960`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r7` is its own.
 * * The arguments of `sub_12490`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r9` is its own.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_20E8A8_l0`, `struct sub_20E8A8_s0`,
 *   `struct sub_20E8A8_s1`, `struct sub_20E8A8_s2`,
 *   `struct sub_20E8A8_s3`, `struct sub_20E8A8_s4`,
 *   `struct sub_20E8A8_s5`, `struct sub_20E8A8_s6`,
 *   `struct sub_20E8A8_s7` stand for what a pointer points to: only the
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
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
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
 * * The name.  `sub_20E8A8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_20E8A8_l0 {
    char pad_0[16];
    unsigned int f_10;
    unsigned int f_14;
    char pad_18[24];
};

struct sub_20E8A8_s0;
struct sub_20E8A8_s1;
struct sub_20E8A8_s2;
struct sub_20E8A8_s3;
struct sub_20E8A8_s4;
struct sub_20E8A8_s5;
struct sub_20E8A8_s6;
struct sub_20E8A8_s7;
struct sub_20E8A8_s0 {
    char *f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_20E8A8_s1 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_20E8A8_s2 {
    char pad_0[0x90];
    unsigned int f_90;
};
struct sub_20E8A8_s3 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_20E8A8_s4 {
    char pad_0[0x1B5D];
    unsigned char f_1b5d;
};
struct sub_20E8A8_s5 {
    char pad_0[0x14];
    struct sub_20E8A8_s2 *f_14;
};
struct sub_20E8A8_s6 {
    char pad_0[0x54];
    struct sub_20E8A8_s3 *f_54;
};
struct sub_20E8A8_s7 {
    char pad_0[0x4];
    struct sub_20E8A8_s6 *f_4;
    char pad_8[0xC];
    struct sub_20E8A8_s5 *f_14;
    char pad_18[0x38];
    char *f_50;
};

extern "C" {
extern struct sub_20E8A8_s1 g_10731D00[];
extern void sub_10410(void *, int, int, int);
extern int sub_10DC0(unsigned int);
extern void sub_11230(void *, void *, float, float, float);
extern void sub_11960(void *);
extern unsigned char sub_12490(void *, float, void *);
extern float sub_12B60(unsigned int);
}

extern "C" void sub_20E8A8(struct sub_20E8A8_s7 *p0)
{
    struct sub_20E8A8_l0 l0;
    struct sub_20E8A8_s0 *q0 = (struct sub_20E8A8_s0 *)((char *)p0 + 0x18);
    char *v0 = q0->f_0;
    if (v0 == 0) {
        int r4 = sub_10DC0((unsigned int)p0->f_4);
        if (r4 == 0x10) {
            float r5 = sub_12B60((unsigned int)p0->f_4);
            if (r5 >= 15.0f) {
                struct sub_20E8A8_s6 *v1 = p0->f_4;
                struct sub_20E8A8_s3 *v2 = v1->f_54;
                char *v3 = v2->f_40;
                char *q1 = v3 + 0x220;
                sub_11230(v1, q1, 0.0f, 1.0f, 0.05f);
                q0->f_0 = (char *)1;
                q0->f_8 = 1;
                q0->f_4 = g_10731D00->f_b4;
            }
        }
    } else {
        if (v0 == (char *)1 && p0->f_50 == 0
                && ((struct sub_20E8A8_s4 *)p0->f_14)->f_1b5d == 0) {
            sub_10410(&l0, 0, 1, 1);
            struct sub_20E8A8_s5 *v4 = p0->f_14;
            char *q2 = (char *)p0 + 0x30;
            struct sub_20E8A8_s2 *v5 = v4->f_14;
            l0.f_14 = v5->f_90;
            l0.f_10 = (unsigned int)v5;
            unsigned char r1 = sub_12490(q2, 0.05f, &l0);
            if (r1 == 0) {
                q0->f_8 = (unsigned int)v0;
                q0->f_0 = (char *)3;
                q0->f_4 = g_10731D00->f_b4;
                sub_11960(&l0);
            } else {
                sub_11960(&l0);
            }
        }
    }
}
