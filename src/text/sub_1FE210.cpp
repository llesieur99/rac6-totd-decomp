/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of eight calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_1FE210`
 * Address  : 0x001FE210
 * Extent   : 0x001FE210 .. 0x001FE35C (332 bytes, 83 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_134C0`, at 0x000134C0 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_13D50`, at 0x00013D50 (disc)
 * Callee   : `sub_1E20E8`, at 0x001E20E8 (disc)
 * Callee   : `sub_1E21D8`, at 0x001E21D8 (disc)
 * Callee   : `sub_1FD520`, at 0x001FD520 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00895D38, 0x00895D3C, 0x00895D40, 0x00895D44,
 *            0x00895D48 (disc),
 *            the slots of the five TOC entries it reads
 * Global   : `g_10063B30`, at 0x10063B30 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 332 bytes at
 *            0x001FE210 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_1FE210.cpp
 *     disc: match: 332 bytes at 0x1FE210, and its TOC entries at 0x895D38,
 *       0x895D3C, 0x895D40, 0x895D44, 0x895D48
 *
 * What the code does
 * ------------------
 * It calls `sub_1E20E8` and passes it the 32-bit field at 0x14 of its
 * first argument. It then calls `sub_1FD520` and passes it four
 * arguments: its first argument; the float constant 0.0; the float
 * constant 20.0; and the float constant 0.0. It then calls `sub_11230`
 * and passes it five arguments: the 32-bit field at 0x4 of its first
 * argument; the pointer at 0x40 of the object pointed to by the pointer
 * at 0x54 of the object pointed to by the pointer at 0x4 of its first
 * argument, advanced by 0x1600; the float constant 0.0; the float
 * constant 1.0; and the float constant 0.25. It then calls `sub_134C0`
 * and passes it the 32-bit field at 0x14 of its first argument. It then
 * calls `sub_13D50` and passes it five arguments: the result of the
 * fourth call; 31; 0; the float constant 1.0; and 0. It writes eight
 * fields, at offsets from 0x0 to 0x1FB4 of four objects. It then calls
 * `sub_137E0` and passes it two arguments: the address of a local of its
 * frame and 54. It then calls `sub_1E21D8` and passes it the 32-bit field
 * at 0x14 of its first argument. It writes the 32-bit field at 0x14 of
 * the object pointed to by the pointer at 0x14 of its first argument into
 * a local of its frame; it writes the result of the seventh call into a
 * local of its frame; it writes 1 into a local of its frame. It then
 * calls `sub_11070` and passes it two arguments: the address of a local
 * of its frame and the address of a local of its frame.
 *
 * The extent
 * ----------
 * A frame and eight calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads five entries of the TOC, the first time with
 * `lfs f31,0x5E10(r2)`; they follow each other, but the code first reads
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
 *   wrote in `r5`, `r9` is its own.
 * * The arguments of `sub_137E0`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r7`, `r8`, `r10` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_1FE210_l1`, `struct sub_1FE210_s0`,
 *   `struct sub_1FE210_s1`, `struct sub_1FE210_s2`,
 *   `struct sub_1FE210_s3`, `struct sub_1FE210_s4`,
 *   `struct sub_1FE210_s5`, `struct sub_1FE210_s6` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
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
 * * The name.  `sub_1FE210` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_1FE210_l1 {
    unsigned int f_0;
    char pad_4[88];
    unsigned int f_5c;
    char pad_60[4];
    unsigned int f_64;
    char pad_68[24];
};

struct sub_1FE210_s0;
struct sub_1FE210_s1;
struct sub_1FE210_s2;
struct sub_1FE210_s3;
struct sub_1FE210_s4;
struct sub_1FE210_s5;
struct sub_1FE210_s6;
struct sub_1FE210_s0 {
    char pad_0[0x54];
    unsigned int f_54;
    unsigned int f_58;
};
struct sub_1FE210_s1 {
    unsigned char f_0;
};
struct sub_1FE210_s2 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_1FE210_s3 {
    char pad_0[0x1FB4];
    unsigned char f_1fb4;
};
struct sub_1FE210_s4 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_1FE210_s5 {
    char pad_0[0x54];
    struct sub_1FE210_s2 *f_54;
};
struct sub_1FE210_s6 {
    char pad_0[0x4];
    struct sub_1FE210_s5 *f_4;
    char pad_8[0xC];
    struct sub_1FE210_s4 *f_14;
    char pad_18[0xC];
    float f_24;
    float f_28;
    float f_2c;
    unsigned char f_30;
};

extern "C" {
extern struct sub_1FE210_s1 g_10063B30[];
extern void sub_11070(void *, void *);
extern void sub_11230(void *, void *, float, float, float);
extern char *sub_134C0(unsigned int);
extern void sub_137E0(void *, int);
extern void sub_13D50(void *, int, int, float, int);
extern void sub_1E20E8(unsigned int);
extern unsigned int sub_1E21D8(unsigned int);
extern void sub_1FD520(void *, float, float, float);
}

extern "C" void sub_1FE210(struct sub_1FE210_s6 *p0)
{
    char l0[16];
    struct sub_1FE210_l1 l1;
    sub_1E20E8((unsigned int)p0->f_14);
    sub_1FD520(p0, 0.0f, 20.0f, 0.0f);
    struct sub_1FE210_s5 *v0 = p0->f_4;
    struct sub_1FE210_s2 *v1 = v0->f_54;
    char *v2 = v1->f_40;
    char *q0 = v2 + 0x1600;
    sub_11230(v0, q0, 0.0f, 1.0f, 0.25f);
    char *r3 = sub_134C0((unsigned int)p0->f_14);
    sub_13D50(r3, 0x1F, 0, 1.0f, 0);
    char *v3 = (char *)p0->f_14;
    struct sub_1FE210_s0 *q1 = (struct sub_1FE210_s0 *)(v3 + 0x1FC0);
    q1->f_54 = 1;
    q1->f_58 = 1;
    struct sub_1FE210_s3 *v4 = (struct sub_1FE210_s3 *)p0->f_14;
    p0->f_30 = 0;
    p0->f_2c = 0.0f;
    p0->f_24 = 0.0f;
    p0->f_28 = 0.0f;
    v4->f_1fb4 = 0;
    g_10063B30->f_0 = 0;
    sub_137E0(&l1, 0x36);
    unsigned int r6 = sub_1E21D8((unsigned int)p0->f_14);
    struct sub_1FE210_s4 *v5 = p0->f_14;
    l1.f_5c = r6;
    l1.f_0 = v5->f_14;
    l1.f_64 = 1;
    sub_11070(l0, &l1);
}
