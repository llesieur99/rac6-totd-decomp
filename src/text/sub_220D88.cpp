/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls eight functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_220D88`
 * Address  : 0x00220D88
 * Extent   : 0x00220D88 .. 0x00220EF8 (368 bytes, 92 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_10390`, at 0x00010390 (disc)
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Callee   : `sub_10420`, at 0x00010420 (disc)
 * Callee   : `sub_109D0`, at 0x000109D0 (disc)
 * Callee   : `sub_12F40`, at 0x00012F40 (disc)
 * Callee   : `sub_134C0`, at 0x000134C0 (disc)
 * Callee   : `sub_13F30`, at 0x00013F30 (disc)
 * Callee   : `sub_68070`, at 0x00068070 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00896C94, 0x00896C98 (disc),
 *            the slots of the two TOC entries it reads
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 368 bytes at
 *            0x00220D88 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_220D88.cpp
 *     disc: match: 368 bytes at 0x220D88, and its TOC entries at 0x896C94,
 *       0x896C98
 *
 * What the code does
 * ------------------
 * It looks an entry up in a table by its handle, with a routine the
 * compiler put in line. It calls `sub_134C0` and `sub_10420` and writes
 * one field. It tests `r1 == 0x11`: when it holds, it calls `sub_10390`
 * and `sub_13F30`. It calls `sub_109D0` and `sub_103E0` and `sub_68070`.
 * It tests `v4 != 0`: when it holds, it calls `sub_12F40`. It writes one
 * field.
 *
 * The extent
 * ----------
 * A frame and eight calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, the first time with
 * `lwz r6,0x6D60(r2)`; they follow each other, but the code first reads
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
 * * The arguments of `sub_109D0`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5` is its own.
 * * The arguments of `sub_12F40`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r7`, `r8`, `r9` is its own.
 * * The arguments of `sub_134C0`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r6`, `r9` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The routine in line.  `sub_220D88_find` stands for a routine whose
 *   body the compiler copied into its callers, this one among them: the
 *   low half of a handle is an index in a table, and a mask made of the
 *   two differences, not a test, gives 0 when the entry holds another
 *   handle.  Written with a test, or without a routine, the same work
 *   gives other bytes (docs/COMPILER.md, an entry looked up by its
 *   handle).  The disc has no copy of the routine on its own, so its
 *   name, the types of the table and of its entries,
 *   `struct sub_220D88_table` and `struct sub_220D88_item`, and the
 *   fields the code does not reach are not known.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_220D88_s0`, `struct sub_220D88_s1`,
 *   `struct sub_220D88_s2`, `struct sub_220D88_s3`,
 *   `struct sub_220D88_s4`, `struct sub_220D88_s5` stand for what a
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
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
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
 * * The name.  `sub_220D88` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_220D88_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_220D88_table {
    struct sub_220D88_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

struct sub_220D88_s0;
struct sub_220D88_s1;
struct sub_220D88_s2;
struct sub_220D88_s3;
struct sub_220D88_s4;
struct sub_220D88_s5;
struct sub_220D88_s0 {
    char pad_0[0x24];
    unsigned int f_24;
};
struct sub_220D88_s1 {
    char pad_0[0x213C];
    char *f_213c;
};
struct sub_220D88_s2 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_220D88_s3 {
    char pad_0[0x21B0];
    unsigned int f_21b0;
};
struct sub_220D88_s4 {
    char pad_0[0x1DF1];
    unsigned char f_1df1;
};
struct sub_220D88_s5 {
    char pad_0[0x14];
    struct sub_220D88_s3 *f_14;
    char pad_18[0x8C];
    float f_a4;
    float f_a8;
    float f_ac;
    float f_b0;
};

extern "C" {
extern struct sub_220D88_table g_1064FC80[];
extern void sub_10390(void *, int, int);
extern void sub_103E0(void *, int);
extern int sub_10420(void *);
extern void sub_109D0(void *);
extern void sub_12F40(unsigned int);
extern char *sub_134C0(unsigned int);
extern void sub_13F30(void *, float, float, float, float, float, float);
extern void sub_68070(void *);
}

static inline char *sub_220D88_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_220D88_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" void sub_220D88(struct sub_220D88_s5 *p0)
{
    char *v0 = (char *)p0->f_14;
    struct sub_220D88_s0 *q0 = (struct sub_220D88_s0 *)(v0 + 0x1160);
    q0->f_24 = (q0->f_24 & 0xFFFFFFDF);
    struct sub_220D88_s1 *r0 =
        (struct sub_220D88_s1 *)(sub_134C0((unsigned int)p0->f_14));
    int r1 = sub_10420(r0);
    if (r1 == 0x11) {
        sub_10390(r0, 0x11, 0);
        char *v1 = r0->f_213c;
        char *q1 = v1 + 0x1380;
        sub_13F30(q1, p0->f_a4, p0->f_a8, p0->f_ac, p0->f_b0, 0.0f, 0.0f);
    }
    char *v2 = (char *)p0->f_14;
    char *q2 = v2 + 0x1E00;
    sub_109D0(q2);
    char *q3 = (char *)p0 + 0x24;
    sub_103E0(q3, 0);
    char *q4 = (char *)p0 + 0x30;
    sub_68070(q4);
    struct sub_220D88_s3 *v3 = p0->f_14;
    struct sub_220D88_s2 *v4 =
        (struct sub_220D88_s2 *)(sub_220D88_find(v3->f_21b0));
    if (v4 != 0) {
        sub_12F40(v4->f_40);
    }
    struct sub_220D88_s4 *v5 = (struct sub_220D88_s4 *)p0->f_14;
    v5->f_1df1 = 1;
}
