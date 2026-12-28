/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls five functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_1DE8F8`
 * Address  : 0x001DE8F8
 * Extent   : 0x001DE8F8 .. 0x001DE9FC (260 bytes, 65 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_107C0`, at 0x000107C0 (disc)
 * Callee   : `sub_11770`, at 0x00011770 (disc)
 * Callee   : `sub_12730`, at 0x00012730 (disc)
 * Callee   : `sub_13800`, at 0x00013800 (disc)
 * Callee   : `sub_13960`, at 0x00013960 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008953BC, 0x008953CC, 0x008953D0, 0x008953D4,
 *            0x008953DC (disc),
 *            the slots of the five TOC entries it reads
 * Global   : `g_10723AC4`, at 0x10723AC4 (disc)
 * Global   : `g_10723AC8`, at 0x10723AC8 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 260 bytes at
 *            0x001DE8F8 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_1DE8F8.cpp
 *     disc: match: 260 bytes at 0x1DE8F8, and its TOC entries at 0x8953BC,
 *       0x8953CC, 0x8953D0, 0x8953D4, 0x8953DC
 *
 * What the code does
 * ------------------
 * It moves its variable on. It tests `p0->f_2c >= 0`: when it holds, it
 * tests again and moves its variable on. It calls `sub_13800` and
 * `sub_107C0` and `sub_11770` and `sub_12730` and `sub_13960` and writes
 * two fields.
 *
 * The extent
 * ----------
 * A frame and five calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads five entries of the TOC, the first time with
 * `lwz r9,0x5498(r2)`; they do not follow each other.  The compiler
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
 * The local `l0` is in the frame of 160 bytes, above the 112 bytes it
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
 * * The arguments of `sub_13800`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r9`, `r10` is its own.
 * * The arguments of `sub_13960`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r7`, `r10` is its own.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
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
 *   `struct sub_1DE8F8_l0`, `struct sub_1DE8F8_s0`,
 *   `struct sub_1DE8F8_s1`, `struct sub_1DE8F8_s2`,
 *   `struct sub_1DE8F8_s3`, `struct sub_1DE8F8_s4`,
 *   `struct sub_1DE8F8_vec4` stand for what a pointer points to: only the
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
 * * The name.  `sub_1DE8F8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_1DE8F8_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

struct sub_1DE8F8_l0 {
    struct sub_1DE8F8_vec4 f_0;
};

struct sub_1DE8F8_s0;
struct sub_1DE8F8_s1;
struct sub_1DE8F8_s2;
struct sub_1DE8F8_s3;
struct sub_1DE8F8_s4;
struct sub_1DE8F8_s0 {
    int f_0;
};
struct sub_1DE8F8_s1 {
    int f_0;
};
struct sub_1DE8F8_s2 {
    char pad_0[0xA4];
    float f_a4;
};
struct sub_1DE8F8_s3 {
    char pad_0[0x30];
    struct sub_1DE8F8_vec4 f_30;
};
struct sub_1DE8F8_s4 {
    char pad_0[0x14];
    struct sub_1DE8F8_s3 *f_14;
    char pad_18[0x14];
    int f_2c;
    float f_30;
    char pad_34[0x4];
    float f_38;
};

extern "C" {
extern struct sub_1DE8F8_s0 g_10723AC4[];
extern struct sub_1DE8F8_s1 g_10723AC8[];
extern struct sub_1DE8F8_s2 g_10731D00[];
extern float sub_107C0(float, float, void *, float, float, float, float);
extern float sub_11770(unsigned int, float, float, int, int);
extern void sub_12730(struct sub_1DE8F8_l0 *, unsigned int, float, int);
extern float sub_13800(unsigned int, int);
extern void sub_13960(unsigned int);
}

extern "C" void sub_1DE8F8(struct sub_1DE8F8_s4 *p0)
{
    struct sub_1DE8F8_l0 l0;
    int x0;
    x0 = 0;
    if (p0->f_2c >= 0) {
        x0 = 0;
        if (g_10723AC4->f_0 > p0->f_2c) {
            x0 = ((p0->f_2c << 4) + g_10723AC8->f_0);
        }
    }
    float r0 = sub_13800(x0, 1);
    char *q0 = (char *)p0 + 0x3C;
    float r1 =
        sub_107C0(0.0f,
                  r0,
                  q0,
                  (p0->f_38 * 0.5f),
                  (p0->f_38 * 0.5f),
                  p0->f_38,
                  g_10731D00->f_a4);
    float r2 = sub_11770(x0, p0->f_30, r1, 1, 0);
    struct sub_1DE8F8_s3 *v0 = p0->f_14;
    p0->f_30 = r2;
    sub_12730(&l0, x0, r2, 1);
    v0->f_30 = l0.f_0;
    sub_13960((unsigned int)p0->f_14);
}
