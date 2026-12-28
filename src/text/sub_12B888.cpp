/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with four tests: it calls six functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_12B888`
 * Address  : 0x0012B888
 * Extent   : 0x0012B888 .. 0x0012B9E8 (352 bytes, 88 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11770`, at 0x00011770 (disc)
 * Callee   : `sub_125D0`, at 0x000125D0 (disc)
 * Callee   : `sub_138D0`, at 0x000138D0 (disc)
 * Callee   : `sub_13960`, at 0x00013960 (disc)
 * Callee   : `sub_187220`, at 0x00187220 (disc)
 * Callee   : `sub_188A68`, at 0x00188A68 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00891E44, 0x00891E48, 0x00891E4C, 0x00891E50,
 *            0x00891E54, 0x00891E58 (disc),
 *            the slots of the six TOC entries it reads
 * Global   : `g_10723AC4`, at 0x10723AC4 (disc)
 * Global   : `g_10723AC8`, at 0x10723AC8 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 352 bytes at
 *            0x0012B888 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_12B888.cpp
 *     disc: match: 352 bytes at 0x12B888, and its TOC entries at 0x891E44,
 *       0x891E48, 0x891E4C, 0x891E50, 0x891E54, 0x891E58
 *
 * What the code does
 * ------------------
 * It calls `sub_188A68`. It tests `p0->f_5028 != 3`: when it holds, it
 * tests again; otherwise it calls `sub_125D0` and `sub_11770` and
 * `sub_138D0` and `sub_13960`, writes two fields, tests again and moves
 * its variable on.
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
 * The function reads six entries of the TOC, the first time with
 * `lwz r9,0x1F0C(r2)`; they follow each other, but the code first reads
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
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address;
 * an entry that holds a constant is the constant itself, so the literal
 * of the source is checked bit for bit.
 *
 * The frame
 * ---------
 * The locals `l0` and `l1` are in the frame of 176 bytes, above the 112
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
 * * The arguments of `sub_13960`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r8`, `r10` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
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
 *   `struct sub_12B888_l1`, `struct sub_12B888_s0`,
 *   `struct sub_12B888_s1`, `struct sub_12B888_s2`,
 *   `struct sub_12B888_s3`, `struct sub_12B888_s4`,
 *   `struct sub_12B888_vec4` stand for what a pointer points to: only the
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
 * * The name.  `sub_12B888` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_12B888_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

struct sub_12B888_l1 {
    struct sub_12B888_vec4 f_0;
};

struct sub_12B888_s0;
struct sub_12B888_s1;
struct sub_12B888_s2;
struct sub_12B888_s3;
struct sub_12B888_s4;
struct sub_12B888_s0 {
    int f_0;
};
struct sub_12B888_s1 {
    int f_0;
};
struct sub_12B888_s2 {
    char pad_0[0x30];
    struct sub_12B888_vec4 f_30;
};
struct sub_12B888_s3 {
    char pad_0[0x14];
    struct sub_12B888_s2 *f_14;
};
struct sub_12B888_s4 {
    char pad_0[0x4];
    int f_4;
    char pad_8[0x8];
    struct sub_12B888_s3 *f_10;
    int f_14;
    float f_18;
    char pad_1c[0x500C];
    int f_5028;
};

extern "C" {
extern struct sub_12B888_s0 g_10723AC4[];
extern struct sub_12B888_s1 g_10723AC8[];
extern char g_10731DA0[];
extern float sub_11770(unsigned int, float, float, int, int);
extern float sub_125D0(void *, float, float);
extern void sub_138D0(struct sub_12B888_l1 *,
                      unsigned int,
                      float,
                      int,
                      unsigned int *);
extern void sub_13960(unsigned int);
extern void sub_187220(void *, unsigned int, float, float, int);
extern void sub_188A68(void *);
}

extern "C" void sub_12B888(struct sub_12B888_s4 *p0)
{
    unsigned int l0;
    struct sub_12B888_l1 l1;
    int x0;
    char *q0 = (char *)p0 + 0x20;
    sub_188A68(q0);
    if (p0->f_5028 != 3) {
        if (p0->f_5028 == 1) {
            sub_187220(q0, (unsigned int)p0->f_10, 1.0f, 0.02f, 1);
        }
    } else {
        x0 = 0;
        if (p0->f_14 >= 0) {
            x0 = 0;
            if (g_10723AC4->f_0 > p0->f_14) {
                x0 = ((p0->f_14 << 4) + g_10723AC8->f_0);
            }
        }
        float v0 = p0->f_18;
        float r2 = sub_125D0(g_10731DA0, 40.0f, 1.0f);
        float r3 = sub_11770(x0, v0, r2, 0, 0);
        p0->f_18 = r3;
        sub_138D0(&l1, x0, r3, 0, &l0);
        struct sub_12B888_s3 *v1 = p0->f_10;
        struct sub_12B888_s2 *v2 = v1->f_14;
        v2->f_30 = l1.f_0;
        sub_13960(p0->f_4);
    }
}
