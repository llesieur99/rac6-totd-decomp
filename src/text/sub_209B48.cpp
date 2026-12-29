/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls five functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_209B48`
 * Address  : 0x00209B48
 * Extent   : 0x00209B48 .. 0x00209C90 (328 bytes, 82 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_12CB0`, at 0x00012CB0 (disc)
 * Callee   : `sub_2414E0`, at 0x002414E0 (disc)
 * Callee   : `sub_2414F8`, at 0x002414F8 (disc)
 * Callee   : `sub_241BE8`, at 0x00241BE8 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00896348, 0x0089634C, 0x00896350, 0x00896354,
 *            0x00896358, 0x0089635C, 0x00896360, 0x00896364,
 *            0x00896368, 0x0089636C, 0x00896370, 0x00896374,
 *            0x00896378 (disc),
 *            the slots of the 13 TOC entries it reads
 * Global   : `g_100608E0`, at 0x100608E0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 328 bytes at
 *            0x00209B48 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_209B48.cpp
 *     disc: match: 328 bytes at 0x209B48, and its TOC entries at 0x896348,
 *       0x89634C, 0x896350, 0x896354, 0x896358, 0x89635C, 0x896360, 0x896364,
 *       0x896368, 0x89636C, 0x896370, 0x896374, 0x896378
 *
 * What the code does
 * ------------------
 * It looks an entry up in a table by its handle, with a routine the
 * compiler put in line. It calls a function through a pointer and
 * `sub_2414E0` and `sub_2414F8` and `sub_241BE8` and writes three fields.
 * It tests `v4 != 0`: when it holds, it calls `sub_12CB0`.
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
 * (docs/ABI.md).
 *
 * The TOC
 * -------
 * The function reads 13 entries of the TOC, the first time with
 * `lfs f4,0x6440(r2)`; they follow each other, but the code first reads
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
 * * The arguments of `sub_12CB0`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r5`, `r8`, `r9` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The routine in line.  `sub_209B48_find` stands for a routine whose
 *   body the compiler copied into its callers, this one among them: the
 *   low half of a handle is an index in a table, and a mask made of the
 *   two differences, not a test, gives 0 when the entry holds another
 *   handle.  Written with a test, or without a routine, the same work
 *   gives other bytes (docs/COMPILER.md, an entry looked up by its
 *   handle).  The disc has no copy of the routine on its own, so its
 *   name, the types of the table and of its entries,
 *   `struct sub_209B48_table` and `struct sub_209B48_item`, and the
 *   fields the code does not reach are not known.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_209B48_s0`, `struct sub_209B48_s1`,
 *   `struct sub_209B48_s2`, `struct sub_209B48_s3`,
 *   `struct sub_209B48_s4`, `struct sub_209B48_s5` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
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
 * * The name.  `sub_209B48` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_209B48_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_209B48_table {
    struct sub_209B48_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

struct sub_209B48_s0;
struct sub_209B48_s1;
struct sub_209B48_s2;
struct sub_209B48_s3;
struct sub_209B48_s4;
struct sub_209B48_s5;
struct sub_209B48_s0 {
    char pad_0[0x54];
    unsigned int f_54;
    unsigned int f_58;
};
struct sub_209B48_s1 {
    float f_0;
};
struct sub_209B48_s2 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_209B48_s3 {
    char pad_0[0x34];
    char *f_34;
};
struct sub_209B48_s4 {
    char pad_0[0x21B0];
    unsigned int f_21b0;
};
struct sub_209B48_s5 {
    struct sub_209B48_s3 *f_0;
    char pad_4[0x60];
    struct sub_209B48_s4 *f_64;
    float f_68;
};

extern "C" {
extern struct sub_209B48_s1 g_100608E0[];
extern struct sub_209B48_table g_1064FC80[];
extern void sub_12CB0(unsigned int);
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

static inline char *sub_209B48_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_209B48_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" void sub_209B48(struct sub_209B48_s5 *p0)
{
    struct sub_209B48_s3 *v0 = p0->f_0;
    char *v1 = v0->f_34;
    ((void (*)(void *, float, float, float, float))v1)(p0,
     -35.0f,
     3.25f,
     -1.0f,
     0.0f);
    sub_2414E0(p0, 500.0f, 500.0f, 5.0f, 1);
    sub_2414F8(p0, 0x70, 0.0f, 3.0f, 10.0f, 18.0f, 33.0f, g_100608E0->f_0, 0);
    sub_241BE8(p0);
    char *v2 = (char *)p0->f_64;
    p0->f_68 = 1.4f;
    struct sub_209B48_s0 *q0 = (struct sub_209B48_s0 *)(v2 + 0x1FC0);
    q0->f_54 = 1;
    q0->f_58 = 1;
    struct sub_209B48_s4 *v3 = p0->f_64;
    struct sub_209B48_s2 *v4 =
        (struct sub_209B48_s2 *)(sub_209B48_find(v3->f_21b0));
    if (v4 != 0) {
        sub_12CB0(v4->f_40);
    }
}
