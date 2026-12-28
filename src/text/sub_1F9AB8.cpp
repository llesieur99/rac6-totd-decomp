/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_1F9AB8`
 * Address  : 0x001F9AB8
 * Extent   : 0x001F9AB8 .. 0x001F9C1C (356 bytes, 89 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_11520`, at 0x00011520 (disc)
 * Callee   : `sub_12C70`, at 0x00012C70 (disc)
 * Callee   : `sub_13930`, at 0x00013930 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x00895ADC (disc), the TOC entry it reads
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 356 bytes at
 *            0x001F9AB8 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x00895ADC.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_1F9AB8.cpp
 *     disc: match: 356 bytes at 0x1F9AB8, and its TOC entries at 0x895ADC
 *
 * What the code does
 * ------------------
 * It looks an entry up in a table by its handle, with a routine the
 * compiler put in line. It calls `sub_11520` and `sub_11230` and
 * `sub_12C70` and `sub_13930` and writes one field.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r7,0x5BA4(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds the address of a global is
 * relocated to the global, which the link places at its disc address.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The arguments of `sub_11520`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r5` is its own.
 * * The arguments of `sub_13930`.  The code hands it four, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The routine in line.  `sub_1F9AB8_find` stands for a routine whose
 *   body the compiler copied into its callers, this one among them: the
 *   low half of a handle is an index in a table, and a mask made of the
 *   two differences, not a test, gives 0 when the entry holds another
 *   handle.  Written with a test, or without a routine, the same work
 *   gives other bytes (docs/COMPILER.md, an entry looked up by its
 *   handle).  The disc has no copy of the routine on its own, so its
 *   name, the types of the table and of its entries,
 *   `struct sub_1F9AB8_table` and `struct sub_1F9AB8_item`, and the
 *   fields the code does not reach are not known.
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
 *   `struct sub_1F9AB8_s0`, `struct sub_1F9AB8_s1`,
 *   `struct sub_1F9AB8_s2`, `struct sub_1F9AB8_s3`,
 *   `struct sub_1F9AB8_s4`, `struct sub_1F9AB8_s5`,
 *   `struct sub_1F9AB8_s6` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_1F9AB8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_1F9AB8_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_1F9AB8_table {
    struct sub_1F9AB8_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

struct sub_1F9AB8_s0;
struct sub_1F9AB8_s1;
struct sub_1F9AB8_s2;
struct sub_1F9AB8_s3;
struct sub_1F9AB8_s4;
struct sub_1F9AB8_s5;
struct sub_1F9AB8_s6;
struct sub_1F9AB8_s0 {
    char pad_0[0xD8];
    unsigned int f_d8;
};
struct sub_1F9AB8_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_1F9AB8_s2 {
    char pad_0[0x54];
    struct sub_1F9AB8_s5 *f_54;
};
struct sub_1F9AB8_s3 {
    char pad_0[0x54];
    struct sub_1F9AB8_s1 *f_54;
};
struct sub_1F9AB8_s4 {
    char pad_0[0x94];
    unsigned int f_94;
};
struct sub_1F9AB8_s5 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_1F9AB8_s6 {
    char pad_0[0x4];
    struct sub_1F9AB8_s4 *f_4;
    char pad_8[0xC];
    char *f_14;
    unsigned int f_18;
    unsigned int f_1c;
    char pad_20[0x60];
    unsigned int f_80;
};

extern "C" {
extern struct sub_1F9AB8_table g_1064FC80[];
extern void sub_11230(void *, void *, float, float, float);
extern char *sub_11520(void *);
extern char *sub_12C70(void *);
extern void sub_13930(unsigned int, void *, void *, void *);
}

static inline char *sub_1F9AB8_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_1F9AB8_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" void sub_1F9AB8(struct sub_1F9AB8_s6 *p0,
                           float f0,
                           float f1,
                           float f2)
{
    char *v0 = p0->f_14;
    p0->f_18 = 0;
    char *q0 = v0 + 0x1E00;
    struct sub_1F9AB8_s0 *r0 = (struct sub_1F9AB8_s0 *)sub_11520(q0);
    struct sub_1F9AB8_s2 *v1 =
        (struct sub_1F9AB8_s2 *)(sub_1F9AB8_find(r0->f_d8));
    struct sub_1F9AB8_s3 *v2 = (struct sub_1F9AB8_s3 *)p0->f_4;
    struct sub_1F9AB8_s1 *v3 = v2->f_54;
    sub_11230(v2, (void *)((p0->f_1c << 5) + v3->f_40), f0, f1, f2);
    char *v4 = (char *)p0->f_4;
    char *r2 = sub_12C70(v4);
    struct sub_1F9AB8_s5 *v5 = v1->f_54;
    sub_11230(v1, (void *)((p0->f_80 << 5) + v5->f_40), f0, f1, f2);
    char *r4 = sub_12C70(v1);
    struct sub_1F9AB8_s4 *v6 = p0->f_4;
    sub_13930(v6->f_94, r2, r4, v1);
}
