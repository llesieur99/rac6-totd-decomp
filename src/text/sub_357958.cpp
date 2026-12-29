/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls five functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_357958`
 * Address  : 0x00357958
 * Extent   : 0x00357958 .. 0x00357AB0 (344 bytes, 86 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Callee   : `sub_309A78`, at 0x00309A78 (disc)
 * Callee   : `sub_494348`, at 0x00494348 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A17D8, 0x008A17DC, 0x008A17E0, 0x008A17E4 (disc),
 *            the slots of the four TOC entries it reads
 * Global   : `g_101EFAF8`, at 0x101EFAF8 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 344 bytes at
 *            0x00357958 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_357958.cpp
 *     disc: match: 344 bytes at 0x357958, and its TOC entries at 0x8A17D8,
 *       0x8A17DC, 0x8A17E0, 0x8A17E4
 *
 * What the code does
 * ------------------
 * It calls `sub_309A78` and `sub_252E28` and `sub_24F0E8` and a function
 * through a pointer and `sub_494348` and writes 15 fields.
 *
 * The extent
 * ----------
 * A frame and five calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  A call through a pointer owes nothing to the link step: the
 * pointer is the address of the function's descriptor, `bctrl` jumps to
 * the address in its first word with its second in `r2`, the callee's
 * TOC, and the caller's TOC waits in its save slot at `0x28(r1)`, where
 * the compiler stores it before the call and loads it back after
 * (docs/ABI.md).  `sub_24F0E8` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_252E28` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads four entries of the TOC, the first time with
 * `lfs f31,0x18C4(r2)`; they follow each other, but the code first reads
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
 *   wrote in `r7` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_357958_l0`, `struct sub_357958_l1`,
 *   `struct sub_357958_s0`, `struct sub_357958_s1`,
 *   `struct sub_357958_s2`, `struct sub_357958_s3`,
 *   `struct sub_357958_s4`, `struct sub_357958_s5`,
 *   `struct sub_357958_s6`, `struct sub_357958_s7` stand for what a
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
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_357958` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_357958_l0 {
    unsigned int f_0;
    char pad_4[12];
};
struct sub_357958_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[22];
    unsigned char f_7e;
    char pad_7f[1];
};

struct sub_357958_s0;
struct sub_357958_s1;
struct sub_357958_s2;
struct sub_357958_s3;
struct sub_357958_s4;
struct sub_357958_s5;
struct sub_357958_s6;
struct sub_357958_s7;
struct sub_357958_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_357958_s1 {
    char pad_0[0x8];
    unsigned int f_8;
};
struct sub_357958_s2 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_357958_s3 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_357958_s4 {
    char pad_0[0x50];
    char *f_50;
};
struct sub_357958_s5 {
    char pad_0[0x64];
    unsigned int f_64;
};
struct sub_357958_s6 {
    char pad_0[0x54];
    struct sub_357958_s3 *f_54;
};
struct sub_357958_s7 {
    struct sub_357958_s4 *f_0;
    char pad_4[0x10];
    struct sub_357958_s6 *f_14;
    char pad_18[0x44];
    float f_5c;
    float f_60;
    float f_64;
    char pad_68[0x8];
    unsigned int f_70;
    unsigned int f_74;
    unsigned int f_78;
    unsigned int f_7c;
    float f_80;
    unsigned int f_84;
    char pad_88[0x8];
    unsigned int f_90;
    char pad_94[0x7C];
    unsigned int f_110;
};

extern "C" {
extern struct sub_357958_s1 g_101EFAF8[];
extern struct sub_357958_s2 g_10731D00[];
extern void sub_24F0E8(struct sub_357958_l0 *, void *);
extern void sub_252E28(void *, int);
extern void sub_309A78(void *);
extern void sub_494348(void *, void *, float, float, float);
}

extern "C" void sub_357958(struct sub_357958_s7 *p0)
{
    struct sub_357958_l0 l0;
    struct sub_357958_l1 l1;
    sub_309A78(p0);
    sub_252E28(&l1, 0x3E);
    l1.f_0 = (unsigned int)p0->f_14;
    l1.f_7e = 1;
    l1.f_64 = 1;
    sub_24F0E8(&l0, &l1);
    struct sub_357958_s5 *v0 = (struct sub_357958_s5 *)p0->f_14;
    struct sub_357958_s0 *q0 = (struct sub_357958_s0 *)((char *)p0 + 0x104);
    p0->f_5c = 0.0f;
    p0->f_110 = l0.f_0;
    p0->f_84 = -1;
    p0->f_64 = 0.0f;
    p0->f_60 = 0.0f;
    p0->f_70 = 0;
    p0->f_74 = 0;
    p0->f_78 = 0;
    p0->f_7c = 0;
    p0->f_80 = 0.0f;
    p0->f_90 = 0;
    g_101EFAF8->f_8 = v0->f_64;
    q0->f_0 = 0;
    q0->f_8 = 1;
    q0->f_4 = g_10731D00->f_b4;
    struct sub_357958_s4 *v1 = p0->f_0;
    struct sub_357958_s6 *v2 = p0->f_14;
    char *v3 = v1->f_50;
    int r3 = ((int (*)(void *, int))v3)(p0, 0);
    struct sub_357958_s3 *v4 = v2->f_54;
    sub_494348(v2, (void *)((r3 << 5) + v4->f_40), 0.0f, 1.0f, 0.0f);
}
