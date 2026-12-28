/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with four tests: it calls six functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_242650`
 * Address  : 0x00242650
 * Extent   : 0x00242650 .. 0x002427A8 (344 bytes, 86 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_10390`, at 0x00010390 (disc)
 * Callee   : `sub_109D0`, at 0x000109D0 (disc)
 * Callee   : `sub_12830`, at 0x00012830 (disc)
 * Callee   : `sub_134C0`, at 0x000134C0 (disc)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Callee   : `sub_14100`, at 0x00014100 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00897BF4, 0x00897BF8, 0x00897BFC, 0x00897C14 (disc),
 *            the slots of the four TOC entries it reads
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10650288`, at 0x10650288 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 344 bytes at
 *            0x00242650 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_242650.cpp
 *     disc: match: 344 bytes at 0x242650, and its TOC entries at 0x897BF4,
 *       0x897BF8, 0x897BFC, 0x897C14
 *
 * What the code does
 * ------------------
 * It looks an entry up in a table by its handle, with a routine the
 * compiler put in line. It writes one field. It tests `v4->f_40 != 0`:
 * when it holds, it calls `sub_13C10` and tests again. It tests
 * `v2->f_9c != -1`: when it holds, it calls `sub_12830` and tests again.
 * It calls `sub_14100`.
 *
 * The extent
 * ----------
 * A frame and six calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads four entries of the TOC, the first time with
 * `lwz r3,0x7CC0(r2)`; they do not follow each other.  The compiler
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
 * which the link places at its disc address.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The constant.  `g_10027BC0` is in the read-only data, and 258 entries
 *   of the TOC hold its address: several files name it, so it is declared
 *   `extern`, and the code reads it at run time.  Its extent and its
 *   meaning remain unknown (docs/ABI.md, what a TOC entry holds).
 * * The constant.  `g_10027BE0` is in the read-only data, and 258 entries
 *   of the TOC hold its address: several files name it, so it is declared
 *   `extern`, and the code reads it at run time.  Its extent and its
 *   meaning remain unknown (docs/ABI.md, what a TOC entry holds).
 * * The arguments of `sub_109D0`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r9` is its own.
 * * The arguments of `sub_12830`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4` is its own.
 * * The arguments of `sub_13C10`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r8`, `r10` is its own.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The routine in line.  `sub_242650_find` stands for a routine whose
 *   body the compiler copied into its callers, this one among them: the
 *   low half of a handle is an index in a table, and a mask made of the
 *   two differences, not a test, gives 0 when the entry holds another
 *   handle.  Written with a test, or without a routine, the same work
 *   gives other bytes (docs/COMPILER.md, an entry looked up by its
 *   handle).  The disc has no copy of the routine on its own, so its
 *   name, the types of the table and of its entries,
 *   `struct sub_242650_table` and `struct sub_242650_item`, and the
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
 *   `struct sub_242650_s0`, `struct sub_242650_s1`,
 *   `struct sub_242650_s10`, `struct sub_242650_s2`,
 *   `struct sub_242650_s3`, `struct sub_242650_s4`,
 *   `struct sub_242650_s5`, `struct sub_242650_s6`,
 *   `struct sub_242650_s7`, `struct sub_242650_s8`,
 *   `struct sub_242650_s9` stand for what a pointer points to: only the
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_242650` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_242650_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_242650_table {
    struct sub_242650_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

struct sub_242650_s0;
struct sub_242650_s1;
struct sub_242650_s10;
struct sub_242650_s2;
struct sub_242650_s3;
struct sub_242650_s4;
struct sub_242650_s5;
struct sub_242650_s6;
struct sub_242650_s7;
struct sub_242650_s8;
struct sub_242650_s9;
struct sub_242650_s0 {
    char pad_0[0x40];
    struct sub_242650_s4 *f_40;
    char pad_44[0x10];
    unsigned int f_54;
};
struct sub_242650_s1 {
    unsigned long long f_0;
};
struct sub_242650_s10 {
    char pad_0[0x10];
    char *f_10;
};
struct sub_242650_s2 {
    unsigned long long f_0;
};
struct sub_242650_s3 {
    unsigned long long f_0;
};
struct sub_242650_s4 {
    char pad_0[0x54];
    unsigned int f_54;
};
struct sub_242650_s5 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_242650_s6 {
    char pad_0[0x40];
    struct sub_242650_s9 *f_40;
};
struct sub_242650_s7 {
    char pad_0[0x1A58];
    unsigned long long f_1a58;
};
struct sub_242650_s8 {
    char pad_0[0x14];
    struct sub_242650_s5 *f_14;
};
struct sub_242650_s9 {
    char pad_0[0x9C];
    char *f_9c;
};

extern "C" {
extern struct sub_242650_s1 g_10027BC0[];
extern struct sub_242650_s2 g_10027BE0[];
extern struct sub_242650_table g_1064FC80[];
extern struct sub_242650_s3 g_10650288[];
extern void sub_10390(void *, int, unsigned int);
extern void sub_109D0(void *);
extern char *sub_12830(void *);
extern char *sub_134C0(unsigned int);
extern unsigned char sub_13C10(void *, int);
extern void sub_14100(void *);
}

static inline char *sub_242650_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_242650_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" void sub_242650(struct sub_242650_s10 *p0)
{
    struct sub_242650_s7 *v0 = (struct sub_242650_s7 *)p0->f_10;
    struct sub_242650_s6 *v1 =
        (struct sub_242650_s6 *)(sub_242650_find(((v0->f_1a58
                & g_10027BE0->f_0) >> g_10027BC0->f_0)));
    struct sub_242650_s9 *v2 = v1->f_40;
    v0->f_1a58 = g_10650288->f_0;
    struct sub_242650_s8 *v3 = (struct sub_242650_s8 *)p0->f_10;
    struct sub_242650_s5 *v4 = v3->f_14;
    if (v4->f_40 != 0) {
        unsigned char r0 = sub_13C10(v4->f_40, 0x211);
        if (r0 != 0) {
            char *v5 = p0->f_10;
            char *q0 = v5 + 0x1E00;
            sub_109D0(q0);
        }
    }
    if (v2->f_9c != (char *)(-1)) {
        struct sub_242650_s0 *r1 = (struct sub_242650_s0 *)sub_12830(v2->f_9c);
        if (r1 != 0) {
            struct sub_242650_s4 *v6 = r1->f_40;
            char *r2 = sub_134C0((unsigned int)p0->f_10);
            sub_10390(r2, (int)v6->f_54, r1->f_54);
        }
    }
    sub_14100(v1);
}
