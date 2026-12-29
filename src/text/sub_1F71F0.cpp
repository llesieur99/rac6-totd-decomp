/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls `sub_11500` and a function through a
 * pointer.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_1F71F0`
 * Address  : 0x001F71F0
 * Extent   : 0x001F71F0 .. 0x001F7308 (280 bytes, 70 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11500`, at 0x00011500 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00895994, 0x00895998, 0x0089599C, 0x008959A0 (disc),
 *            the slots of the four TOC entries it reads
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 280 bytes at
 *            0x001F71F0 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callee at
 * its retail address, its TOC entries at their slots and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_1F71F0.cpp
 *     disc: match: 280 bytes at 0x1F71F0, and its TOC entries at 0x895994,
 *       0x895998, 0x89599C, 0x8959A0
 *
 * What the code does
 * ------------------
 * It looks an entry up in a table by its handle, with a routine the
 * compiler put in line. It calls `sub_11500` and a function through a
 * pointer and writes two fields.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.  A call through a pointer owes nothing to the link step: the
 * pointer is the address of the function's descriptor, `bctrl` jumps to
 * the address in its first word with its second in `r2`, the callee's
 * TOC, and the caller's TOC waits in its save slot at `0x28(r1)`, where
 * the compiler stores it before the call and loads it back after
 * (docs/ABI.md).
 *
 * The TOC
 * -------
 * The function reads four entries of the TOC, the first time with
 * `lwz r8,0x5A60(r2)`; they follow each other, but the code first reads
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
 * * The constant.  `g_10027BC0` is in the read-only data, and 258 entries
 *   of the TOC hold its address: several files name it, so it is declared
 *   `extern`, and the code reads it at run time.  Its extent and its
 *   meaning remain unknown (docs/ABI.md, what a TOC entry holds).
 * * The constant.  `g_10027BE0` is in the read-only data, and 258 entries
 *   of the TOC hold its address: several files name it, so it is declared
 *   `extern`, and the code reads it at run time.  Its extent and its
 *   meaning remain unknown (docs/ABI.md, what a TOC entry holds).
 * * The arguments of `sub_11500`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r7` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The routine in line.  `sub_1F71F0_find` stands for a routine whose
 *   body the compiler copied into its callers, this one among them: the
 *   low half of a handle is an index in a table, and a mask made of the
 *   two differences, not a test, gives 0 when the entry holds another
 *   handle.  Written with a test, or without a routine, the same work
 *   gives other bytes (docs/COMPILER.md, an entry looked up by its
 *   handle).  The disc has no copy of the routine on its own, so its
 *   name, the types of the table and of its entries,
 *   `struct sub_1F71F0_table` and `struct sub_1F71F0_item`, and the
 *   fields the code does not reach are not known.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_1F71F0_s0`, `struct sub_1F71F0_s1`,
 *   `struct sub_1F71F0_s2`, `struct sub_1F71F0_s3`,
 *   `struct sub_1F71F0_s4`, `struct sub_1F71F0_s5`,
 *   `struct sub_1F71F0_s6`, `struct sub_1F71F0_s7`,
 *   `struct sub_1F71F0_s8`, `struct sub_1F71F0_s9` stand for what a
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
 * * The name.  `sub_1F71F0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_1F71F0_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_1F71F0_table {
    struct sub_1F71F0_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

struct sub_1F71F0_s0;
struct sub_1F71F0_s1;
struct sub_1F71F0_s2;
struct sub_1F71F0_s3;
struct sub_1F71F0_s4;
struct sub_1F71F0_s5;
struct sub_1F71F0_s6;
struct sub_1F71F0_s7;
struct sub_1F71F0_s8;
struct sub_1F71F0_s9;
struct sub_1F71F0_s0 {
    char pad_0[0x158];
    unsigned int f_158;
};
struct sub_1F71F0_s1 {
    struct sub_1F71F0_s4 *f_0;
};
struct sub_1F71F0_s2 {
    unsigned long long f_0;
};
struct sub_1F71F0_s3 {
    unsigned long long f_0;
};
struct sub_1F71F0_s4 {
    char pad_0[0x84];
    char *f_84;
};
struct sub_1F71F0_s5 {
    char pad_0[0x50];
    char *f_50;
};
struct sub_1F71F0_s6 {
    char pad_0[0x40];
    struct sub_1F71F0_s8 *f_40;
};
struct sub_1F71F0_s7 {
    char pad_0[0x21B8];
    float f_21b8;
};
struct sub_1F71F0_s8 {
    struct sub_1F71F0_s5 *f_0;
};
struct sub_1F71F0_s9 {
    char pad_0[0x14];
    char *f_14;
    char pad_18[0x10];
    unsigned long long f_28;
};

extern "C" {
extern struct sub_1F71F0_s2 g_10027BC0[];
extern struct sub_1F71F0_s3 g_10027BE0[];
extern struct sub_1F71F0_table g_1064FC80[];
extern char *sub_11500(void *);
}

static inline char *sub_1F71F0_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_1F71F0_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" void sub_1F71F0(struct sub_1F71F0_s9 *p0)
{
    char *v0 = p0->f_14;
    struct sub_1F71F0_s0 *q0 = (struct sub_1F71F0_s0 *)(v0 + 0x1E00);
    q0->f_158 = (q0->f_158 & 0xFFFFFFFE);
    struct sub_1F71F0_s1 *r0 = (struct sub_1F71F0_s1 *)(sub_11500(q0));
    struct sub_1F71F0_s4 *v1 = r0->f_0;
    char *v2 = v1->f_84;
    ((void (*)(void *, int))v2)(r0, 0);
    struct sub_1F71F0_s7 *v3 = (struct sub_1F71F0_s7 *)p0->f_14;
    v3->f_21b8 = 0.25f;
    struct sub_1F71F0_s6 *v4 =
        (struct sub_1F71F0_s6 *)(sub_1F71F0_find(((p0->f_28 & g_10027BE0->f_0)
                >> g_10027BC0->f_0)));
    struct sub_1F71F0_s8 *v5 = v4->f_40;
    struct sub_1F71F0_s5 *v6 = v5->f_0;
    char *v7 = v6->f_50;
    ((void (*)(void *, int))v7)(v5, 0);
}
