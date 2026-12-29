/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with five tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_202D20`
 * Address  : 0x00202D20
 * Extent   : 0x00202D20 .. 0x00202E90 (368 bytes, 92 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_13390`, at 0x00013390 (disc)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Callee   : `sub_1D76D8`, at 0x001D76D8 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00895EEC, 0x00895F00, 0x00895F04, 0x00895F08,
 *            0x00895F20 (disc),
 *            the slots of the five TOC entries it reads
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 368 bytes at
 *            0x00202D20 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_202D20.cpp
 *     disc: match: 368 bytes at 0x202D20, and its TOC entries at 0x895EEC,
 *       0x895F00, 0x895F04, 0x895F08, 0x895F20
 *
 * What the code does
 * ------------------
 * It looks an entry up in a table by its handle, with a routine the
 * compiler put in line. It tests `q0->f_0 != 1`: when it holds, it tests
 * again.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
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
 * The function reads five entries of the TOC, the first time with
 * `lwz r11,0x5FC8(r2)`; they do not follow each other.  The compiler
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
 * * The arguments of `sub_13390`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r6`, `r7`, `r8`, `r9` is its own.
 * * The arguments of `sub_1D76D8`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4` is its own.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The routine in line.  `sub_202D20_find` stands for a routine whose
 *   body the compiler copied into its callers, this one among them: the
 *   low half of a handle is an index in a table, and a mask made of the
 *   two differences, not a test, gives 0 when the entry holds another
 *   handle.  Written with a test, or without a routine, the same work
 *   gives other bytes (docs/COMPILER.md, an entry looked up by its
 *   handle).  The disc has no copy of the routine on its own, so its
 *   name, the types of the table and of its entries,
 *   `struct sub_202D20_table` and `struct sub_202D20_item`, and the
 *   fields the code does not reach are not known.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_202D20_s0`, `struct sub_202D20_s1`,
 *   `struct sub_202D20_s2`, `struct sub_202D20_s3`,
 *   `struct sub_202D20_s4`, `struct sub_202D20_s5`,
 *   `struct sub_202D20_s6`, `struct sub_202D20_s7`,
 *   `struct sub_202D20_s8` stand for what a pointer points to: only the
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
 * * The name.  `sub_202D20` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_202D20_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_202D20_table {
    struct sub_202D20_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

struct sub_202D20_s0;
struct sub_202D20_s1;
struct sub_202D20_s2;
struct sub_202D20_s3;
struct sub_202D20_s4;
struct sub_202D20_s5;
struct sub_202D20_s6;
struct sub_202D20_s7;
struct sub_202D20_s8;
struct sub_202D20_s0 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_202D20_s1 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_202D20_s2 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_202D20_s3 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_202D20_s4 {
    unsigned long long f_0;
};
struct sub_202D20_s5 {
    unsigned long long f_0;
};
struct sub_202D20_s6 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_202D20_s7 {
    char pad_0[0x14];
    char *f_14;
};
struct sub_202D20_s8 {
    char pad_0[0x14];
    char *f_14;
    char pad_18[0x10];
    unsigned long long f_28;
};

extern "C" {
extern struct sub_202D20_s4 g_10027BC0[];
extern struct sub_202D20_s5 g_10027BE0[];
extern struct sub_202D20_table g_1064FC80[];
extern struct sub_202D20_s6 g_10731D00[];
extern char *sub_13390(void *);
extern unsigned char sub_13C10(void *, int);
extern void sub_1D76D8(unsigned int);
}

static inline char *sub_202D20_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_202D20_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" void sub_202D20(struct sub_202D20_s8 *p0)
{
    struct sub_202D20_s2 *q0 = (struct sub_202D20_s2 *)((char *)p0 + 0x18);
    if (q0->f_0 != 1) {
        char *v0 =
            sub_202D20_find(((p0->f_28 & g_10027BE0->f_0) >> g_10027BC0->f_0));
        struct sub_202D20_s1 *q1 = (struct sub_202D20_s1 *)(v0 + 0x30);
        if (v0 != 0) {
            struct sub_202D20_s7 *v1 = (struct sub_202D20_s7 *)p0->f_14;
            char *v2 = v1->f_14;
            struct sub_202D20_s0 *q2 = (struct sub_202D20_s0 *)(v2 + 0x30);
            if ((((q1->f_8 - q2->f_8) * (q1->f_8 - q2->f_8))
                    + (((q1->f_0 - q2->f_0) * (q1->f_0 - q2->f_0))
                            + ((q1->f_4 - q2->f_4)
                                    * (q1->f_4 - q2->f_4)))) < 9.0f) {
                q0->f_0 = 1;
                q0->f_8 = 1;
                q0->f_4 = g_10731D00->f_b4;
                char *v3 = p0->f_14;
                char *q3 = v3 + 0x1E00;
                struct sub_202D20_s3 *r0 =
                    (struct sub_202D20_s3 *)(sub_13390(q3));
                if (r0 != 0 && r0->f_40 != 0) {
                    unsigned char r1 = sub_13C10((void *)r0->f_40, 0x161);
                    if (r1 != 0) {
                        sub_1D76D8(r0->f_40);
                    }
                }
            }
        }
    }
}
