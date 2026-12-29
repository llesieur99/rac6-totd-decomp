/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls a function through a pointer.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_1D4270`
 * Address  : 0x001D4270
 * Extent   : 0x001D4270 .. 0x001D4388 (280 bytes, 70 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00895044, 0x00895048, 0x0089504C, 0x00895088 (disc),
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
 *            0x001D4270 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entries
 * at their slots and the TOC base at the disc's; the code is compared
 * with the disc's bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_1D4270.cpp
 *     disc: match: 280 bytes at 0x1D4270, and its TOC entries at 0x895044,
 *       0x895048, 0x89504C, 0x895088
 *
 * What the code does
 * ------------------
 * It looks an entry up in a table by its handle, with a routine the
 * compiler put in line. It tests a condition: when it holds, it writes
 * one field and tests again; otherwise it writes one field.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  A call through a pointer owes
 * nothing to the link step: the pointer is the address of the function's
 * descriptor, `bctrl` jumps to the address in its first word with its
 * second in `r2`, the callee's TOC, and the caller's TOC waits in its
 * save slot at `0x28(r1)`, where the compiler stores it before the call
 * and loads it back after (docs/ABI.md).
 *
 * The TOC
 * -------
 * The function reads four entries of the TOC, the first time with
 * `lfs f12,0x5150(r2)`; they do not follow each other.  The compiler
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
 * The frame
 * ---------
 * The local `l0` is in the frame of 128 bytes, above the 112 bytes it
 * starts with - the link area and the parameter area of the calls it
 * makes - and below the registers it saves; the size of the frame is the
 * compiler's, from the locals' sizes.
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
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The routine in line.  `sub_1D4270_find` stands for a routine whose
 *   body the compiler copied into its callers, this one among them: the
 *   low half of a handle is an index in a table, and a mask made of the
 *   two differences, not a test, gives 0 when the entry holds another
 *   handle.  Written with a test, or without a routine, the same work
 *   gives other bytes (docs/COMPILER.md, an entry looked up by its
 *   handle).  The disc has no copy of the routine on its own, so its
 *   name, the types of the table and of its entries,
 *   `struct sub_1D4270_table` and `struct sub_1D4270_item`, and the
 *   fields the code does not reach are not known.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_1D4270_s0`, `struct sub_1D4270_s1`,
 *   `struct sub_1D4270_s2`, `struct sub_1D4270_s3`,
 *   `struct sub_1D4270_s4`, `struct sub_1D4270_s5`,
 *   `struct sub_1D4270_s6` stand for what a pointer points to: only the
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
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_1D4270` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_1D4270_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_1D4270_table {
    struct sub_1D4270_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

struct sub_1D4270_s0;
struct sub_1D4270_s1;
struct sub_1D4270_s2;
struct sub_1D4270_s3;
struct sub_1D4270_s4;
struct sub_1D4270_s5;
struct sub_1D4270_s6;
struct sub_1D4270_s0 {
    unsigned long long f_0;
};
struct sub_1D4270_s1 {
    unsigned long long f_0;
};
struct sub_1D4270_s2 {
    char pad_0[0x60];
    char *f_60;
};
struct sub_1D4270_s3 {
    char pad_0[0x40];
    struct sub_1D4270_s5 *f_40;
};
struct sub_1D4270_s4 {
    char pad_0[0x48];
    unsigned long long f_48;
};
struct sub_1D4270_s5 {
    struct sub_1D4270_s2 *f_0;
};
struct sub_1D4270_s6 {
    char pad_0[0x14];
    struct sub_1D4270_s4 *f_14;
    char pad_18[0x278];
    unsigned long long f_290;
    unsigned int f_298;
    char pad_29c[0x44];
    unsigned int f_2e0;
    char pad_2e4[0xC];
    float f_2f0;
    char pad_2f4[0x8];
    float f_2fc;
    char pad_300[0x4];
    unsigned char f_304;
    unsigned char f_305;
};

extern "C" {
extern struct sub_1D4270_s0 g_10027BC0[];
extern struct sub_1D4270_s1 g_10027BE0[];
extern struct sub_1D4270_table g_1064FC80[];
}

static inline char *sub_1D4270_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_1D4270_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" void sub_1D4270(struct sub_1D4270_s6 *p0)
{
    unsigned long long l0;
    if (p0->f_304 != 0 || !(!(p0->f_2fc > (p0->f_2f0 - 0.1f)))) {
        p0->f_304 = 1;
        if (p0->f_2e0 == 1) {
            struct sub_1D4270_s3 *v5 =
                (struct sub_1D4270_s3 *)(sub_1D4270_find(((p0->f_290
                        & g_10027BE0->f_0) >> g_10027BC0->f_0)));
            if (v5 != 0 && p0->f_305 == 0) {
                p0->f_305 = p0->f_2e0;
                struct sub_1D4270_s5 *v6 = v5->f_40;
                struct sub_1D4270_s4 *v7 = p0->f_14;
                struct sub_1D4270_s2 *v8 = v6->f_0;
                char *v9 = v8->f_60;
                l0 = v7->f_48;
                ((void (*)(void *, unsigned long long *, unsigned int))v9)(v6,
                 &l0,
                 p0->f_298);
            }
        }
    } else {
        p0->f_304 = p0->f_304;
    }
}
