/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls eight functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_4F3478`
 * Address  : 0x004F3478
 * Extent   : 0x004F3478 .. 0x004F36C8 (592 bytes, 148 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_4EEB48`, at 0x004EEB48 (disc)
 * Callee   : `sub_4EEBE0`, at 0x004EEBE0 (disc)
 * Callee   : `sub_4EEC10`, at 0x004EEC10 (disc)
 * Callee   : `sub_4EED78`, at 0x004EED78 (disc)
 * Callee   : `sub_4EEE98`, at 0x004EEE98 (disc)
 * Callee   : `sub_4EF888`, at 0x004EF888 (disc)
 * Callee   : `sub_4F0370`, at 0x004F0370 (disc)
 * Callee   : `sub_4F0748`, at 0x004F0748 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A7250, 0x008A7258, 0x008A7260, 0x008A7264,
 *            0x008A7268, 0x008A726C, 0x008A7270, 0x008A7274,
 *            0x008A7278, 0x008A727C, 0x008A7280 (disc),
 *            the slots of the eleven TOC entries it reads
 * Global   : `g_100AE9A8`, at 0x100AE9A8 (disc)
 * Global   : `g_100AF5EC`, at 0x100AF5EC (disc)
 * Global   : `g_100D5BD0`, at 0x100D5BD0 (disc)
 * Global   : `g_10616080`, at 0x10616080 (disc)
 * Global   : `g_1064F9C0`, at 0x1064F9C0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 592 bytes at
 *            0x004F3478 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_4F3478.cpp
 *     disc: match: 592 bytes at 0x4F3478, and its TOC entries at 0x8A7250,
 *       0x8A7258, 0x8A7260, 0x8A7264, 0x8A7268, 0x8A726C, 0x8A7270, 0x8A7274,
 *       0x8A7278, 0x8A727C, 0x8A7280
 *
 * What the code does
 * ------------------
 * It calls `sub_4EEC10`. It tests `p2 != 0`: when it holds, it calls
 * `sub_4EED78`; otherwise it calls `sub_4EED78` and `sub_4EF888`. It
 * calls `sub_4EEE98` and `sub_4EEBE0` and `sub_4EEB48` and `sub_4F0370`
 * and `sub_4F0748`.
 *
 * The extent
 * ----------
 * A frame and eight calls.  The start is in the module descriptor; the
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
 * The function reads eleven entries of the TOC, the first time with
 * `lwz r11,0x7330(r2)`; they do not follow each other.  The compiler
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
 * The locals `l0`, `l1`, `l2` and `l3` are in the frame of 256 bytes,
 * above the 112 bytes it starts with - the link area and the parameter
 * area of the calls it makes - and below the registers it saves; the size
 * of the frame is the compiler's, from the locals' sizes.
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
 * * The arguments of `sub_4EEB48`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9`, `r10` is its own.
 * * The arguments of `sub_4EEC10`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9`, `r10` is its own.
 * * The arguments of `sub_4EED78`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5` is its own.
 * * The arguments of `sub_4EEE98`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r7`, `r8`, `r9`, `r10` is its own.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_4F3478_l0`, `struct sub_4F3478_l1`,
 *   `struct sub_4F3478_l2`, `struct sub_4F3478_l3`,
 *   `struct sub_4F3478_s0`, `struct sub_4F3478_s1`,
 *   `struct sub_4F3478_s2`, `struct sub_4F3478_s3`,
 *   `struct sub_4F3478_s4`, `struct sub_4F3478_s5`,
 *   `struct sub_4F3478_s6` stand for what a pointer points to: only the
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_4F3478` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_4F3478_l0 {
    unsigned char f_0;
    unsigned char f_1;
    char pad_2[2];
};
struct sub_4F3478_l1 {
    unsigned int f_0;
    unsigned int f_4;
};
struct sub_4F3478_l2 {
    unsigned int f_0;
    unsigned int f_4;
    unsigned int f_8;
    unsigned int f_c;
    unsigned int f_10;
    unsigned int f_14;
    unsigned int f_18;
    unsigned int f_1c;
};
struct sub_4F3478_l3 {
    unsigned char f_0;
    char pad_1[3];
    unsigned int f_4;
    unsigned int f_8;
    unsigned int f_c;
    unsigned int f_10;
    unsigned int f_14;
    unsigned int f_18;
    char pad_1c[4];
    unsigned char f_20;
    char pad_21[19];
};

struct sub_4F3478_s0;
struct sub_4F3478_s1;
struct sub_4F3478_s2;
struct sub_4F3478_s3;
struct sub_4F3478_s4;
struct sub_4F3478_s5;
struct sub_4F3478_s6;
struct sub_4F3478_s0 {
    char pad_0[0xBE4];
    unsigned int f_be4;
};
struct sub_4F3478_s1 {
    char pad_0[0x430];
    unsigned int f_430;
};
struct sub_4F3478_s2 {
    struct sub_4F3478_s4 *f_0;
};
struct sub_4F3478_s3 {
    unsigned int f_0;
    char pad_4[0x14];
    unsigned int f_18;
    unsigned int f_1c;
};
struct sub_4F3478_s4 {
    char pad_0[0x10];
    struct sub_4F3478_s5 *f_10;
};
struct sub_4F3478_s5 {
    float f_0;
    float f_4;
};
struct sub_4F3478_s6 {
    char pad_0[0x10];
    float f_10;
    float f_14;
    float f_18;
    float f_1c;
    float f_20;
    float f_24;
    float f_28;
};

extern "C" {
extern struct sub_4F3478_s0 g_100AE9A8[];
extern char g_100AF5EC[];
extern struct sub_4F3478_s1 g_100D5BD0[];
extern struct sub_4F3478_s2 g_10616080[];
extern struct sub_4F3478_s3 g_1064F9C0[];
extern void sub_4EEB48(int, struct sub_4F3478_l3 *);
extern void sub_4EEBE0(int, struct sub_4F3478_l0 *);
extern void sub_4EEC10(int, struct sub_4F3478_l1 *);
extern void sub_4EED78(int, unsigned long long);
extern void sub_4EEE98(int, int, struct sub_4F3478_l2 *);
extern void sub_4EF888(int, int, float, float, float, float);
extern void sub_4F0370(int, int, int, void *);
extern void sub_4F0748(int, int, float, float, float, float);
}

extern "C" void sub_4F3478(int p0, struct sub_4F3478_s6 *p1, int p2)
{
    struct sub_4F3478_l0 l0;
    struct sub_4F3478_l1 l1;
    struct sub_4F3478_l2 l2;
    struct sub_4F3478_l3 l3;
    l1.f_0 = g_100AE9A8->f_be4;
    l1.f_4 = g_100D5BD0->f_430;
    sub_4EEC10(p0, &l1);
    if (p2 != 0) {
        sub_4EED78(p0, ((unsigned long long)(unsigned int)g_100AF5EC + 0x90));
    } else {
        sub_4EED78(p0, ((unsigned long long)(unsigned int)g_100AF5EC + 0xD0));
        sub_4EF888(p0, 3, 1.0f, 1.0f, 1.0f, 1.0f);
    }
    l2.f_0 = g_1064F9C0->f_0;
    l2.f_4 = 0x1E529;
    l2.f_8 = 0x30303;
    l2.f_c = -0x80000000;
    l2.f_10 = 0x6AE4;
    l2.f_14 = 0x1012000;
    l2.f_18 = g_1064F9C0->f_18;
    l2.f_1c = g_1064F9C0->f_1c;
    sub_4EEE98(p0, 1, &l2);
    l0.f_0 = 1;
    l0.f_1 = 0;
    sub_4EEBE0(p0, &l0);
    l3.f_20 = 0;
    l3.f_0 = 1;
    l3.f_4 = 0x302;
    l3.f_8 = 0x303;
    l3.f_14 = 0x8006;
    l3.f_18 = 0x8006;
    l3.f_c = 0;
    l3.f_10 = 1;
    sub_4EEB48(p0, &l3);
    sub_4F0370(p0, 0x2D, 1, p1);
    struct sub_4F3478_s4 *v0 = g_10616080->f_0;
    struct sub_4F3478_s5 *v1 = v0->f_10;
    sub_4F0748(p0,
               0x2C,
               (((v1->f_0 - v1->f_4) / (v1->f_0 * v1->f_4)) * 0.0038909914f),
               (((v1->f_0 - v1->f_4) / (v1->f_0 * v1->f_4)) * 1.5199185e-05f),
               (1.0f / v1->f_0),
               (((v1->f_0 - v1->f_4) / (v1->f_0 * v1->f_4)) * 0.9960938f));
    sub_4F0748(p0, 0x2E, p1->f_10, p1->f_14, p1->f_1c, (1.0f / p1->f_18));
    sub_4F0748(p0, 0x2F, p1->f_20, (-1.0f - p1->f_24), p1->f_28, 0.0f);
}
