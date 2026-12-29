/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_2095D8`
 * Address  : 0x002095D8
 * Extent   : 0x002095D8 .. 0x002096D0 (248 bytes, 62 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_2414E0`, at 0x002414E0 (disc)
 * Callee   : `sub_2414F8`, at 0x002414F8 (disc)
 * Callee   : `sub_241BE8`, at 0x00241BE8 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008962FC, 0x00896300, 0x00896304, 0x00896308,
 *            0x0089630C, 0x00896310, 0x00896314, 0x00896318,
 *            0x0089631C, 0x00896320, 0x00896324, 0x00896328 (disc),
 *            the slots of the twelve TOC entries it reads
 * Global   : `g_100608E0`, at 0x100608E0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 248 bytes at
 *            0x002095D8 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_2095D8.cpp
 *     disc: match: 248 bytes at 0x2095D8, and its TOC entries at 0x8962FC,
 *       0x896300, 0x896304, 0x896308, 0x89630C, 0x896310, 0x896314, 0x896318,
 *       0x89631C, 0x896320, 0x896324, 0x896328
 *
 * What the code does
 * ------------------
 * It calls a function through a pointer and `sub_2414E0` and `sub_2414F8`
 * and `sub_241BE8` and writes four fields.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  A call through a pointer owes nothing to the link step: the
 * pointer is the address of the function's descriptor, `bctrl` jumps to
 * the address in its first word with its second in `r2`, the callee's
 * TOC, and the caller's TOC waits in its save slot at `0x28(r1)`, where
 * the compiler stores it before the call and loads it back after
 * (docs/ABI.md).
 *
 * The TOC
 * -------
 * The function reads twelve entries of the TOC, the first time with
 * `lfs f31,0x63F0(r2)`; they follow each other, but the code first reads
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
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_2095D8_s0`, `struct sub_2095D8_s1`,
 *   `struct sub_2095D8_s2`, `struct sub_2095D8_s3` stand for what a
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
 * * The name.  `sub_2095D8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_2095D8_s0;
struct sub_2095D8_s1;
struct sub_2095D8_s2;
struct sub_2095D8_s3;
struct sub_2095D8_s0 {
    char pad_0[0x54];
    unsigned int f_54;
    unsigned int f_58;
};
struct sub_2095D8_s1 {
    float f_0;
};
struct sub_2095D8_s2 {
    char pad_0[0x34];
    char *f_34;
};
struct sub_2095D8_s3 {
    struct sub_2095D8_s2 *f_0;
    char pad_4[0x60];
    char *f_64;
    float f_68;
    unsigned char f_6c;
};

extern "C" {
extern struct sub_2095D8_s1 g_100608E0[];
extern void sub_2414E0(void *, float, float, float, int);
extern void sub_2414F8(void *,
                       int,
                       float,
                       float,
                       float,
                       float,
                       float,
                       float,
                       int);
extern void sub_241BE8(void *);
}

extern "C" void sub_2095D8(struct sub_2095D8_s3 *p0)
{
    struct sub_2095D8_s2 *v0 = p0->f_0;
    char *v1 = v0->f_34;
    ((void (*)(void *, float, float, float, float))v1)(p0,
     -15.0f,
     1.6f,
     -1.0f,
     0.0f);
    sub_2414E0(p0, 10.0f, 10.0f, 3.5f, 1);
    sub_2414F8(p0, 0xC, 0.0f, 4.0f, 11.0f, 19.0f, 68.0f, g_100608E0->f_0, 0);
    sub_241BE8(p0);
    char *v2 = p0->f_64;
    struct sub_2095D8_s0 *q0 = (struct sub_2095D8_s0 *)(v2 + 0x1FC0);
    p0->f_68 = 2.4f;
    p0->f_6c = 1;
    q0->f_54 = 1;
    q0->f_58 = 1;
}
