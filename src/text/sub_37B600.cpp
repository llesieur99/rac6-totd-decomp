/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls seven functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_37B600`
 * Address  : 0x0037B600
 * Extent   : 0x0037B600 .. 0x0037B848 (584 bytes, 146 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Callee   : `sub_253048`, at 0x00253048 (disc)
 * Callee   : `sub_376428`, at 0x00376428 (disc)
 * Callee   : `sub_3765B8`, at 0x003765B8 (disc)
 * Callee   : `sub_493468`, at 0x00493468 (disc)
 * Callee   : `sub_494348`, at 0x00494348 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A2010, 0x008A2020, 0x008A2028, 0x008A202C,
 *            0x008A2030, 0x008A2034, 0x008A2038, 0x008A203C,
 *            0x008A2040 (disc),
 *            the slots of the nine TOC entries it reads
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_101EFB20`, at 0x101EFB20 (disc)
 * Global   : `g_10330740`, at 0x10330740 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 584 bytes at
 *            0x0037B600 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_37B600.cpp
 *     disc: match: 584 bytes at 0x37B600, and its TOC entries at 0x8A2010,
 *       0x8A2020, 0x8A2028, 0x8A202C, 0x8A2030, 0x8A2034, 0x8A2038, 0x8A203C,
 *       0x8A2040
 *
 * What the code does
 * ------------------
 * It looks an entry up in a table by its handle, with a routine the
 * compiler put in line. It tests `v0 != 0`: when it holds, it calls
 * `sub_3765B8`. It calls `sub_253048` and writes three fields. It tests
 * `(g_101EFB20->f_5548 & 0x8000) != 0`: when it holds, it writes three
 * fields; otherwise it writes three fields. It calls `sub_493468` and
 * `sub_494348` and `sub_252E28` and `sub_24F0E8` and `sub_376428`.
 *
 * The extent
 * ----------
 * A frame and seven calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_24F0E8` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_252E28` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_253048` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads nine entries of the TOC, the first time with
 * `lwz r4,0x2108(r2)`; they do not follow each other.  The compiler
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
 * The local `l1` is in the frame of 288 bytes, above the 112 bytes it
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
 * * The constant.  `g_10027BC0` is in the read-only data, and 258 entries
 *   of the TOC hold its address: several files name it, so it is declared
 *   `extern`, and the code reads it at run time.  Its extent and its
 *   meaning remain unknown (docs/ABI.md, what a TOC entry holds).
 * * The constant.  `g_10027BE0` is in the read-only data, and 258 entries
 *   of the TOC hold its address: several files name it, so it is declared
 *   `extern`, and the code reads it at run time.  Its extent and its
 *   meaning remain unknown (docs/ABI.md, what a TOC entry holds).
 * * The arguments of `sub_3765B8`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r8`, `r9` is its own.
 * * The result of `sub_24F0E8`, which the code ignores.  The routine
 *   returns a value: its own code writes `r3` last, and nothing reads it
 *   before the return (docs/COMPILER.md, an ignored result); the type of
 *   the value is not known.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The routine in line.  `sub_37B600_find` stands for a routine whose
 *   body the compiler copied into its callers, this one among them: the
 *   low half of a handle is an index in a table, and a mask made of the
 *   two differences, not a test, gives 0 when the entry holds another
 *   handle.  Written with a test, or without a routine, the same work
 *   gives other bytes (docs/COMPILER.md, an entry looked up by its
 *   handle).  The disc has no copy of the routine on its own, so its
 *   name, the types of the table and of its entries,
 *   `struct sub_37B600_table` and `struct sub_37B600_item`, and the
 *   fields the code does not reach are not known.
 * * The object returned.  `sub_24F0E8` returns
 *   `struct sub_37B600_handle`, a class of one word with a destructor of
 *   its own.  The caller hands over the address of a slot of its frame as
 *   a hidden first argument, and the compiler gives the slot of such a
 *   class the first place of the frame, as the disc has it; a plain
 *   structure's comes after the locals, in C and in C++.  The destructor
 *   is written empty, for the callers show nothing it does.  A copy
 *   constructor instead gives the same bytes; which the class has, and
 *   its name, are not known (docs/COMPILER.md, a small object returned in
 *   memory).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime, and `-ffunction-sections` places the function; neither is
 *   measured on the code.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_37B600_l1`, `struct sub_37B600_s0`,
 *   `struct sub_37B600_s1`, `struct sub_37B600_s2`,
 *   `struct sub_37B600_s3`, `struct sub_37B600_s4`,
 *   `struct sub_37B600_s5`, `struct sub_37B600_s6`,
 *   `struct sub_37B600_s7`, `struct sub_37B600_s8`,
 *   `struct sub_37B600_s9` stand for what a pointer points to: only the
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops, but
 *   where the program shows that the routine returns one.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_37B600` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_37B600_handle {
    unsigned int f_0;
    ~sub_37B600_handle() {}
};

struct sub_37B600_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_37B600_table {
    struct sub_37B600_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

struct sub_37B600_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[24];
} __attribute__((aligned(16)));

struct sub_37B600_s0;
struct sub_37B600_s1;
struct sub_37B600_s2;
struct sub_37B600_s3;
struct sub_37B600_s4;
struct sub_37B600_s5;
struct sub_37B600_s6;
struct sub_37B600_s7;
struct sub_37B600_s8;
struct sub_37B600_s9;
struct sub_37B600_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_37B600_s1 {
    unsigned long long f_0;
};
struct sub_37B600_s2 {
    unsigned long long f_0;
};
struct sub_37B600_s3 {
    char pad_0[0x5548];
    unsigned long long f_5548;
};
struct sub_37B600_s4 {
    char pad_0[0x140];
    unsigned int f_140;
    unsigned int f_144;
    unsigned int f_148;
};
struct sub_37B600_s5 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_37B600_s6 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_37B600_s7 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_37B600_s8 {
    char pad_0[0x54];
    struct sub_37B600_s6 *f_54;
};
struct sub_37B600_s9 {
    char pad_0[0x14];
    struct sub_37B600_s8 *f_14;
    char pad_18[0x3C8];
    unsigned long long f_3e0;
};

extern "C" {
extern struct sub_37B600_s1 g_10027BC0[];
extern struct sub_37B600_s2 g_10027BE0[];
extern struct sub_37B600_s3 g_101EFB20[];
extern struct sub_37B600_s4 g_10330740[];
extern struct sub_37B600_table g_1064FC80[];
extern struct sub_37B600_s5 g_10731D00[];
extern struct sub_37B600_handle sub_24F0E8(void *);
extern void sub_252E28(void *, int);
extern void sub_253048(void *, int);
extern void sub_376428(void *);
extern void sub_3765B8(unsigned int);
extern void sub_493468(unsigned int, int, float);
extern void sub_494348(void *, void *, float, float, float);
}

static inline char *sub_37B600_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_37B600_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" void sub_37B600(struct sub_37B600_s9 *p0)
{
    struct sub_37B600_l1 l1;
    struct sub_37B600_s7 *v0 =
        (struct sub_37B600_s7 *)(sub_37B600_find(((p0->f_3e0
                & g_10027BE0->f_0) >> g_10027BC0->f_0)));
    if (v0 != 0) {
        sub_3765B8(v0->f_40);
    }
    char *q0 = (char *)p0 + 0x44A;
    sub_253048(q0, 0);
    char *q1 = (char *)p0 + 0x446;
    sub_253048(q1, 0);
    struct sub_37B600_s0 *q2 = (struct sub_37B600_s0 *)((char *)p0 + 0x3D4);
    q2->f_0 = 6;
    q2->f_8 = 1;
    q2->f_4 = g_10731D00->f_b4;
    if ((g_101EFB20->f_5548 & 0x8000) != 0) {
        g_10330740->f_144 = -1;
        g_10330740->f_148 = -1;
        g_10330740->f_140 = -1;
    } else {
        g_10330740->f_144 = 0x269;
        g_10330740->f_148 = 0x10C;
        g_10330740->f_140 = 0xE;
    }
    sub_493468((unsigned int)p0->f_14, 0, 0.05f);
    sub_493468((unsigned int)p0->f_14, 1, 0.05f);
    sub_493468((unsigned int)p0->f_14, 2, 0.05f);
    sub_493468((unsigned int)p0->f_14, 3, 0.05f);
    sub_493468((unsigned int)p0->f_14, 4, 0.05f);
    sub_493468((unsigned int)p0->f_14, 5, 0.05f);
    sub_493468((unsigned int)p0->f_14, 6, 0.05f);
    struct sub_37B600_s8 *v1 = p0->f_14;
    struct sub_37B600_s6 *v2 = v1->f_54;
    char *v3 = v2->f_40;
    char *q3 = v3 + 0x1A0;
    sub_494348(v1, q3, 0.0f, 1.0f, 0.05f);
    sub_252E28(&l1, 0x28);
    l1.f_0 = (unsigned int)p0->f_14;
    l1.f_64 = 1;
    sub_24F0E8(&l1);
    sub_376428(p0);
}
