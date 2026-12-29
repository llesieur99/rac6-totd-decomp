/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_3BEB78`
 * Address  : 0x003BEB78
 * Extent   : 0x003BEB78 .. 0x003BECA0 (296 bytes, 74 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_2513F8`, at 0x002513F8 (disc)
 * Callee   : `sub_2F7830`, at 0x002F7830 (disc)
 * Callee   : `sub_494348`, at 0x00494348 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A378C, 0x008A3790, 0x008A3794, 0x008A3798,
 *            0x008A379C, 0x008A37A0 (disc),
 *            the slots of the six TOC entries it reads
 * Global   : `g_10027BF0`, at 0x10027BF0 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 296 bytes at
 *            0x003BEB78 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_3BEB78.cpp
 *     disc: match: 296 bytes at 0x3BEB78, and its TOC entries at 0x8A378C,
 *       0x8A3790, 0x8A3794, 0x8A3798, 0x8A379C, 0x8A37A0
 *
 * What the code does
 * ------------------
 * It calls `sub_2513F8` and `sub_2F7830` and writes three fields. It
 * tests `r1 != 0`: when it holds, it writes four fields; otherwise it
 * calls `sub_494348` and writes nine fields.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_2513F8` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads six entries of the TOC, the first time with
 * `lwz r27,0x386C(r2)`; they follow each other, but the code first reads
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
 * * The constant.  `g_10027BF0` is in the read-only data, and 15 entries
 *   of the TOC hold its address: several files name it, so it is declared
 *   `extern`, and the code reads it at run time.  Its extent and its
 *   meaning remain unknown (docs/ABI.md, what a TOC entry holds).
 * * The arguments of `sub_2F7830`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_3BEB78_s0`, `struct sub_3BEB78_s1`,
 *   `struct sub_3BEB78_s2`, `struct sub_3BEB78_s3`,
 *   `struct sub_3BEB78_s4`, `struct sub_3BEB78_s5`,
 *   `struct sub_3BEB78_s6` stand for what a pointer points to: only the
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
 * * The name.  `sub_3BEB78` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_3BEB78_s0;
struct sub_3BEB78_s1;
struct sub_3BEB78_s2;
struct sub_3BEB78_s3;
struct sub_3BEB78_s4;
struct sub_3BEB78_s5;
struct sub_3BEB78_s6;
struct sub_3BEB78_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_3BEB78_s1 {
    unsigned long long f_0;
};
struct sub_3BEB78_s2 {
    unsigned int f_0;
};
struct sub_3BEB78_s3 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_3BEB78_s4 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_3BEB78_s5 {
    char pad_0[0x54];
    struct sub_3BEB78_s4 *f_54;
};
struct sub_3BEB78_s6 {
    char pad_0[0x14];
    struct sub_3BEB78_s5 *f_14;
    char pad_18[0x8];
    unsigned int f_20;
    char pad_24[0xA4];
    unsigned int f_c8;
    char pad_cc[0x130];
    unsigned int f_1fc;
    unsigned int f_200;
    char pad_204[0x40];
    float f_244;
    unsigned char f_248;
    unsigned char f_249;
    unsigned char f_24a;
};

extern "C" {
extern struct sub_3BEB78_s1 g_10027BF0[];
extern struct sub_3BEB78_s2 g_106755B0[];
extern struct sub_3BEB78_s3 g_10731D00[];
extern void sub_2513F8(void *);
extern unsigned char sub_2F7830(unsigned int);
extern void sub_494348(void *, void *, float, float, float);
}

extern "C" void sub_3BEB78(struct sub_3BEB78_s6 *p0)
{
    sub_2513F8(p0);
    struct sub_3BEB78_s0 *q0 = (struct sub_3BEB78_s0 *)((char *)p0 + 0x24);
    q0->f_0 = 0;
    q0->f_8 = 1;
    q0->f_4 = g_10731D00->f_b4;
    unsigned char r1 = sub_2F7830((unsigned int)p0->f_14);
    if (r1 != 0) {
        q0->f_8 = 1;
        q0->f_0 = 9;
        q0->f_4 = g_10731D00->f_b4;
        p0->f_248 = 1;
    } else {
        g_106755B0->f_0 = (unsigned int)p0;
        struct sub_3BEB78_s5 *v0 = p0->f_14;
        p0->f_244 = 0.0f;
        p0->f_c8 = (r1 & 0xFF);
        p0->f_248 = (r1 & 0xFF);
        p0->f_1fc = (r1 & 0xFF);
        p0->f_200 = (r1 & 0xFF);
        p0->f_249 = (r1 & 0xFF);
        p0->f_24a = (r1 & 0xFF);
        struct sub_3BEB78_s4 *v1 = v0->f_54;
        char *v2 = v1->f_40;
        char *q1 = v2 + 0x20;
        sub_494348(v0, q1, 0.0f, 1.0f, 0.05f);
        p0->f_20 = g_10027BF0->f_0;
    }
}
