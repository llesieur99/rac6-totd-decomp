/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_36C578`
 * Address  : 0x0036C578
 * Extent   : 0x0036C578 .. 0x0036C710 (408 bytes, 102 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_24F4F8`, at 0x0024F4F8 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Callee   : `sub_253048`, at 0x00253048 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A1C40, 0x008A1C44, 0x008A1C48, 0x008A1C54,
 *            0x008A1C70, 0x008A1CD0 (disc),
 *            the slots of the six TOC entries it reads
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_101EFB20`, at 0x101EFB20 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 408 bytes at
 *            0x0036C578 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_36C578.cpp
 *     disc: match: 408 bytes at 0x36C578, and its TOC entries at 0x8A1C40,
 *       0x8A1C44, 0x8A1C48, 0x8A1C54, 0x8A1C70, 0x8A1CD0
 *
 * What the code does
 * ------------------
 * It looks an entry up in a table by its handle, with a routine the
 * compiler put in line. It calls `sub_252E28` and `sub_24F0E8` and
 * `sub_253048` and writes one field. It tests `p0->f_4c1 != 0`: when it
 * holds, it calls `sub_253048` and writes one field. It calls
 * `sub_24F4F8` and writes five fields. It tests `v1 != 0`: when it holds,
 * it writes one field.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_24F0E8` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_24F4F8` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_252E28` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).  `sub_253048` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  Its last 4 bytes are a `nop` the
 * assembler writes, and the disc has it before the next function: the
 * compiler aligns on eight bytes a label only a branch reaches
 * (`.p2align 3`), the function's section takes that alignment, and its
 * size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads six entries of the TOC, the first time with
 * `lwz r12,0x1D34(r2)`; they do not follow each other.  The compiler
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
 * The locals `l0` and `l1` are in the frame of 288 bytes, above the 112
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
 * * The constant.  `g_10027BC0` is in the read-only data, and 258 entries
 *   of the TOC hold its address: several files name it, so it is declared
 *   `extern`, and the code reads it at run time.  Its extent and its
 *   meaning remain unknown (docs/ABI.md, what a TOC entry holds).
 * * The constant.  `g_10027BE0` is in the read-only data, and 258 entries
 *   of the TOC hold its address: several files name it, so it is declared
 *   `extern`, and the code reads it at run time.  Its extent and its
 *   meaning remain unknown (docs/ABI.md, what a TOC entry holds).
 * * The arguments of `sub_24F0E8`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r8`, `r9` is its own.
 * * The arguments of `sub_24F4F8`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r7` is its own.
 * * The arguments of `sub_253048`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6` is its own.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The routine in line.  `sub_36C578_find` stands for a routine whose
 *   body the compiler copied into its callers, this one among them: the
 *   low half of a handle is an index in a table, and a mask made of the
 *   two differences, not a test, gives 0 when the entry holds another
 *   handle.  Written with a test, or without a routine, the same work
 *   gives other bytes (docs/COMPILER.md, an entry looked up by its
 *   handle).  The disc has no copy of the routine on its own, so its
 *   name, the types of the table and of its entries,
 *   `struct sub_36C578_table` and `struct sub_36C578_item`, and the
 *   fields the code does not reach are not known.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_36C578_l0`, `struct sub_36C578_l1`,
 *   `struct sub_36C578_s0`, `struct sub_36C578_s1`,
 *   `struct sub_36C578_s2`, `struct sub_36C578_s3`,
 *   `struct sub_36C578_s4`, `struct sub_36C578_s5` stand for what a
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_36C578` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_36C578_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_36C578_table {
    struct sub_36C578_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

struct sub_36C578_l0 {
    unsigned int f_0;
    char pad_4[12];
};
struct sub_36C578_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[22];
    unsigned char f_7e;
    char pad_7f[1];
};

struct sub_36C578_s0;
struct sub_36C578_s1;
struct sub_36C578_s2;
struct sub_36C578_s3;
struct sub_36C578_s4;
struct sub_36C578_s5;
struct sub_36C578_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_36C578_s1 {
    unsigned long long f_0;
};
struct sub_36C578_s2 {
    unsigned long long f_0;
};
struct sub_36C578_s3 {
    char pad_0[0x872C];
    char *f_872c;
    char *f_8730;
};
struct sub_36C578_s4 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_36C578_s5 {
    char pad_0[0x14];
    unsigned int f_14;
    char pad_18[0x37C];
    unsigned int f_394;
    char pad_398[0x18];
    unsigned long long f_3b0;
    char pad_3b8[0xDC];
    float f_494;
    char pad_498[0x29];
    unsigned char f_4c1;
};

extern "C" {
extern struct sub_36C578_s1 g_10027BC0[];
extern struct sub_36C578_s2 g_10027BE0[];
extern struct sub_36C578_s3 g_101EFB20[];
extern struct sub_36C578_table g_1064FC80[];
extern struct sub_36C578_s4 g_10731D00[];
extern void sub_24F0E8(struct sub_36C578_l0 *, void *);
extern void sub_24F4F8(unsigned int, int);
extern void sub_252E28(void *, int);
extern void sub_253048(void *, int);
}

static inline char *sub_36C578_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_36C578_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" void sub_36C578(struct sub_36C578_s5 *p0)
{
    struct sub_36C578_l0 l0;
    struct sub_36C578_l1 l1;
    sub_252E28(&l1, 0x28);
    l1.f_0 = p0->f_14;
    l1.f_7e = 1;
    l1.f_64 = 1;
    sub_24F0E8(&l0, &l1);
    char *q0 = (char *)p0 + 0x39C;
    p0->f_394 = l0.f_0;
    sub_253048(q0, 0);
    char *q1 = (char *)p0 + 0x3A8;
    sub_253048(q1, 0);
    char *q2 = (char *)p0 + 0x3A0;
    if (p0->f_4c1 != 0) {
        p0->f_4c1 = 0;
        sub_253048(q2, 0);
    }
    struct sub_36C578_s0 *q3 = (struct sub_36C578_s0 *)((char *)p0 + 0x2AC);
    q3->f_0 = 1;
    q3->f_8 = 1;
    q3->f_4 = g_10731D00->f_b4;
    p0->f_494 = 3.0f;
    sub_24F4F8(p0->f_14, 0);
    char *v0 = g_101EFB20->f_872c;
    g_101EFB20->f_872c = (v0 + 0x1);
    char *v1 =
        sub_36C578_find(((p0->f_3b0 & g_10027BE0->f_0) >> g_10027BC0->f_0));
    if (v1 != 0) {
        char *v2 = g_101EFB20->f_8730;
        g_101EFB20->f_8730 = (v2 + 0x1);
    }
}
