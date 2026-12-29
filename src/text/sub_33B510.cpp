/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_33B510`
 * Address  : 0x0033B510
 * Extent   : 0x0033B510 .. 0x0033B65C (332 bytes, 83 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_24F4F8`, at 0x0024F4F8 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Callee   : `sub_309A78`, at 0x00309A78 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A10A0, 0x008A10A4, 0x008A10A8, 0x008A10AC,
 *            0x008A10B0, 0x008A10B4, 0x008A10B8, 0x008A10BC (disc),
 *            the slots of the eight TOC entries it reads
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 332 bytes at
 *            0x0033B510 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_33B510.cpp
 *     disc: match: 332 bytes at 0x33B510, and its TOC entries at 0x8A10A0,
 *       0x8A10A4, 0x8A10A8, 0x8A10AC, 0x8A10B0, 0x8A10B4, 0x8A10B8, 0x8A10BC
 *
 * What the code does
 * ------------------
 * It calls `sub_309A78` and passes it its first argument. It writes
 * twelve fields, at offsets from 0x0 to 0x110 of five objects. It then
 * calls `sub_24F4F8` and passes it two arguments: the 32-bit field at
 * 0x14 of its first argument and 0. It then calls `sub_252E28` and passes
 * it two arguments: the address of a local of its frame and 62. It writes
 * the 32-bit field at 0x14 of its first argument into a local of its
 * frame; it writes 1 into a local of its frame; it writes 1 into a local
 * of its frame. It then calls `sub_24F0E8` and passes it two arguments:
 * the address of a local of its frame and the address of a local of its
 * frame. It copies a local of its frame to the 32-bit field at 0xC4 of
 * the object its first argument points to.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.  `sub_24F0E8` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  `sub_24F4F8` is not a function of the
 * game but a TOC-adjusting stub the linker put between the functions: the
 * call goes through it, and the link step writes the TOC restore after
 * the call, as the disc has it (docs/ABI.md, the stub groups and the
 * import stubs).  `sub_252E28` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads eight entries of the TOC, the first time with
 * `lfs f6,0x1180(r2)`; they follow each other, but the code first reads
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
 * * The arguments of `sub_24F0E8`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r9` is its own.
 * * The arguments of `sub_24F4F8`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r6`, `r7`, `r9`, `r10` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_33B510_l0`, `struct sub_33B510_l1`,
 *   `struct sub_33B510_s0`, `struct sub_33B510_s1`,
 *   `struct sub_33B510_s2`, `struct sub_33B510_s3`,
 *   `struct sub_33B510_s4`, `struct sub_33B510_s5`,
 *   `struct sub_33B510_s6`, `struct sub_33B510_s7` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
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
 * * The name.  `sub_33B510` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_33B510_l0 {
    int f_0;
    char pad_4[12];
};
struct sub_33B510_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[22];
    unsigned char f_7e;
    char pad_7f[1];
};

struct sub_33B510_s0;
struct sub_33B510_s1;
struct sub_33B510_s2;
struct sub_33B510_s3;
struct sub_33B510_s4;
struct sub_33B510_s5;
struct sub_33B510_s6;
struct sub_33B510_s7;
struct sub_33B510_s0 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_33B510_s1 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_33B510_s2 {
    unsigned int f_0;
};
struct sub_33B510_s3 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_33B510_s4 {
    char pad_0[0x60];
    float f_60;
};
struct sub_33B510_s5 {
    char pad_0[0x110];
    float f_110;
};
struct sub_33B510_s6 {
    char pad_0[0xD0];
    float f_d0;
};
struct sub_33B510_s7 {
    char pad_0[0x14];
    char *f_14;
    char pad_18[0x54];
    unsigned int f_6c;
    char pad_70[0x54];
    unsigned int f_c4;
};

extern "C" {
extern struct sub_33B510_s2 g_106755B0[];
extern struct sub_33B510_s3 g_10731D00[];
extern void sub_24F0E8(struct sub_33B510_l0 *, void *);
extern void sub_24F4F8(unsigned int, int);
extern void sub_252E28(void *, int);
extern void sub_309A78(void *);
}

extern "C" void sub_33B510(struct sub_33B510_s7 *p0)
{
    struct sub_33B510_l0 l0;
    struct sub_33B510_l1 l1;
    sub_309A78(p0);
    struct sub_33B510_s4 *v0 = (struct sub_33B510_s4 *)p0->f_14;
    v0->f_60 = 1000000.0f;
    struct sub_33B510_s5 *v1 = (struct sub_33B510_s5 *)p0->f_14;
    v1->f_110 = 64.0f;
    struct sub_33B510_s1 *q0 = (struct sub_33B510_s1 *)((char *)p0 + 0x5C);
    unsigned int t0 = g_106755B0->f_0;
    struct sub_33B510_s6 *v2 = (struct sub_33B510_s6 *)p0->f_14;
    g_106755B0->f_0 =
        ((((g_106755B0->f_0 * 0x343FD) + 0x270000) - 0x613D) >> 1);
    v2->f_d0 =
        ((((float)((((t0 * 0x343FD) + 0x270000) - 0x613D) >> 8)
                * 5.9604645e-08f) * 0.0f) + 1.0f);
    p0->f_6c = 0;
    q0->f_8 = 1;
    q0->f_0 = 0;
    q0->f_4 = g_10731D00->f_b4;
    char *v3 = p0->f_14;
    struct sub_33B510_s0 *q1 = (struct sub_33B510_s0 *)(v3 + 0x140);
    q1->f_0 = 0.0f;
    q1->f_4 = 0.5019608f;
    q1->f_8 = 1.0f;
    q1->f_c = 1.0f;
    sub_24F4F8((unsigned int)p0->f_14, 0);
    sub_252E28(&l1, 0x3E);
    l1.f_7e = 1;
    l1.f_0 = (unsigned int)p0->f_14;
    l1.f_64 = 1;
    sub_24F0E8(&l0, &l1);
    p0->f_c4 = l0.f_0;
}
