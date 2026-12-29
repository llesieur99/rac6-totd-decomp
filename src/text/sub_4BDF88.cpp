/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with one test: it writes nine fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_4BDF88`
 * Address  : 0x004BDF88
 * Extent   : 0x004BDF88 .. 0x004BDFF0 (104 bytes, 26 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A6E8C, 0x008A6E90 (disc),
 *            the slots of the two TOC entries it reads
 * Global   : `g_10615900`, at 0x10615900 (disc)
 * Global   : `g_1064F530`, at 0x1064F530 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 104 bytes at
 *            0x004BDF88 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entries
 * at their slots and the TOC base at the disc's; the code is compared
 * with the disc's bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_4BDF88.cpp
 *     disc: match: 104 bytes at 0x4BDF88, and its TOC entries at 0x8A6E8C,
 *       0x8A6E90
 *
 * What the code does
 * ------------------
 * It tests `v0 != 0`: when it holds, it writes seven fields and returns
 * `(1 & 1)`; otherwise it writes two fields and returns `(0 & 1)`. It
 * returns an `unsigned int`.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends with the last of
 * its blocks, after the code of every test, and every byte of it is
 * compared.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, the first time with
 * `lwz r3,0x6F70(r2)`; they follow each other, but the code first reads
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
 * is relocated to the global, which the link places at its disc address.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the leaf's values sit
 *   in the registers the renaming pass gives them, and the same source
 *   without the flag fails (docs/COMPILER.md, the link register).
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
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_4BDF88_s0`, `struct sub_4BDF88_s1`,
 *   `struct sub_4BDF88_s2`, `struct sub_4BDF88_s3` stand for what a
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
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_4BDF88` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_4BDF88_s0;
struct sub_4BDF88_s1;
struct sub_4BDF88_s2;
struct sub_4BDF88_s3;
struct sub_4BDF88_s0 {
    unsigned char f_0;
};
struct sub_4BDF88_s1 {
    char pad_0[0xA4];
    unsigned int f_a4;
};
struct sub_4BDF88_s2 {
    unsigned short f_0;
    unsigned short f_2;
    unsigned int f_4;
    unsigned int f_8;
    unsigned int f_c;
};
struct sub_4BDF88_s3 {
    char pad_0[0x4];
    struct sub_4BDF88_s2 *f_4;
    char pad_8[0x4];
    char *f_c;
};

extern "C" {
extern struct sub_4BDF88_s0 g_10615900[];
extern struct sub_4BDF88_s1 g_1064F530[];
}

extern "C" unsigned int sub_4BDF88(struct sub_4BDF88_s3 *p0,
                                   unsigned int p1,
                                   unsigned int p2,
                                   unsigned int p3,
                                   unsigned short p4,
                                   unsigned short p5)
{
    char *v0 = p0->f_c;
    if (v0 != 0) {
        struct sub_4BDF88_s2 *v1 = p0->f_4;
        p0->f_c = (v0 - 0x1);
        p0->f_4 = (struct sub_4BDF88_s2 *)((char *)v1 + 0x10);
        v1->f_4 = p1;
        v1->f_8 = p2;
        v1->f_c = p3;
        v1->f_0 = p4;
        v1->f_2 = p5;
        return (1 & 1);
    } else {
        g_10615900->f_0 = 1;
        g_1064F530->f_a4 = (g_1064F530->f_a4 | 2);
        return (0 & 1);
    }
}
