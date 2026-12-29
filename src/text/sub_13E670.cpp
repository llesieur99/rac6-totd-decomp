/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_13E670`
 * Address  : 0x0013E670
 * Extent   : 0x0013E670 .. 0x0013E840 (464 bytes, 116 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_131E0`, at 0x000131E0 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x0089234C, 0x00892350, 0x00892354, 0x00892358,
 *            0x00892360, 0x00892364 (disc),
 *            the slots of the six TOC entries it reads
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 464 bytes at
 *            0x0013E670 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_13E670.cpp
 *     disc: match: 464 bytes at 0x13E670, and its TOC entries at 0x89234C,
 *       0x892350, 0x892354, 0x892358, 0x892360, 0x892364
 *
 * What the code does
 * ------------------
 * It looks an entry up in a table by its handle, with a routine the
 * compiler put in line. It tests `v1 == 0`: when it holds, it calls a
 * function through a pointer and `sub_BEE48` and tests again. It returns
 * an `int`.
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
 * (docs/ABI.md).  Its last 4 bytes are a `nop` the assembler writes, and
 * the disc has it before the next function: the compiler aligns on eight
 * bytes a label only a branch reaches (`.p2align 3`), the function's
 * section takes that alignment, and its size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads six entries of the TOC, the first time with
 * `lwz r3,0x2414(r2)`; they do not follow each other.  The compiler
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
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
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
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The routine in line.  `sub_13E670_find` stands for a routine whose
 *   body the compiler copied into its callers, this one among them: the
 *   low half of a handle is an index in a table, and a mask made of the
 *   two differences, not a test, gives 0 when the entry holds another
 *   handle.  Written with a test, or without a routine, the same work
 *   gives other bytes (docs/COMPILER.md, an entry looked up by its
 *   handle).  The disc has no copy of the routine on its own, so its
 *   name, the types of the table and of its entries,
 *   `struct sub_13E670_table` and `struct sub_13E670_item`, and the
 *   fields the code does not reach are not known.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_13E670_s0`, `struct sub_13E670_s1`,
 *   `struct sub_13E670_s10`, `struct sub_13E670_s11`,
 *   `struct sub_13E670_s2`, `struct sub_13E670_s3`,
 *   `struct sub_13E670_s4`, `struct sub_13E670_s5`,
 *   `struct sub_13E670_s6`, `struct sub_13E670_s7`,
 *   `struct sub_13E670_s8`, `struct sub_13E670_s9` stand for what a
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
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_13E670` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_13E670_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_13E670_table {
    struct sub_13E670_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

struct sub_13E670_s0;
struct sub_13E670_s1;
struct sub_13E670_s10;
struct sub_13E670_s11;
struct sub_13E670_s2;
struct sub_13E670_s3;
struct sub_13E670_s4;
struct sub_13E670_s5;
struct sub_13E670_s6;
struct sub_13E670_s7;
struct sub_13E670_s8;
struct sub_13E670_s9;
struct sub_13E670_s0 {
    unsigned long long f_0;
};
struct sub_13E670_s1 {
    unsigned long long f_0;
};
struct sub_13E670_s10 {
    struct sub_13E670_s6 *f_0;
};
struct sub_13E670_s11 {
    char pad_0[0x10];
    char *f_10;
};
struct sub_13E670_s2 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_13E670_s3 {
    char pad_0[0x3C];
    char *f_3c;
};
struct sub_13E670_s4 {
    char pad_0[0x58];
    char *f_58;
};
struct sub_13E670_s5 {
    char pad_0[0x54];
    struct sub_13E670_s2 *f_54;
};
struct sub_13E670_s6 {
    char pad_0[0x58];
    char *f_58;
};
struct sub_13E670_s7 {
    struct sub_13E670_s3 *f_0;
    char pad_4[0x5BC];
    unsigned long long f_5c0;
};
struct sub_13E670_s8 {
    struct sub_13E670_s4 *f_0;
};
struct sub_13E670_s9 {
    char pad_0[0x14];
    struct sub_13E670_s5 *f_14;
};

extern "C" {
extern struct sub_13E670_s0 g_10027BC0[];
extern struct sub_13E670_s1 g_10027BE0[];
extern struct sub_13E670_table g_1064FC80[];
extern void sub_11230(void *, void *, float, float, float);
extern void sub_131E0(unsigned int);
extern unsigned char sub_BEE48(void *, int, int);
}

static inline char *sub_13E670_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_13E670_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" int sub_13E670(struct sub_13E670_s11 *p0)
{
    struct sub_13E670_s7 *v0 = (struct sub_13E670_s7 *)p0->f_10;
    char *v1 =
        sub_13E670_find(((v0->f_5c0 & g_10027BE0->f_0) >> g_10027BC0->f_0));
    if (v1 == 0) {
        struct sub_13E670_s3 *v2 = v0->f_0;
        char *v3 = v2->f_3c;
        unsigned char r0 = ((unsigned char (*)(void *))v3)(v0);
        if (r0 != 0) {
            struct sub_13E670_s10 *v4 = (struct sub_13E670_s10 *)p0->f_10;
            struct sub_13E670_s6 *v5 = v4->f_0;
            char *v6 = v5->f_58;
            int r5 = ((int (*)(void *, int))v6)(v4, 0x15);
            char *v7 = p0->f_10;
            unsigned char r6 = sub_BEE48(v7, (int)r5, 1);
            return (unsigned char)r6;
        }
        struct sub_13E670_s8 *v8 = (struct sub_13E670_s8 *)p0->f_10;
        struct sub_13E670_s4 *v9 = v8->f_0;
        char *v10 = v9->f_58;
        int r1 = ((int (*)(void *, int))v10)(v8, 8);
        struct sub_13E670_s9 *v11 = (struct sub_13E670_s9 *)p0->f_10;
        unsigned char r2 = sub_BEE48(v11, (int)r1, 1);
        if (r2 != 0) {
            sub_131E0((unsigned int)v11->f_14);
            struct sub_13E670_s5 *v12 = v11->f_14;
            struct sub_13E670_s2 *v13 = v12->f_54;
            char *v14 = v13->f_40;
            char *q0 = v14 + 0x60;
            sub_11230(v12, q0, 0.0f, 1.0f, 0.05f);
            return 1;
        }
    }
    return 0;
}
