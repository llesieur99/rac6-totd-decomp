/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with four tests: it writes 16 fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_535020`
 * Address  : 0x00535020
 * Extent   : 0x00535020 .. 0x00535114 (244 bytes, 61 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A7790 (disc), the first of the three TOC entries it reads
 * Global   : `g_1064F530`, at 0x1064F530 (disc)
 * Global   : `g_10650930`, at 0x10650930 (disc)
 * Global   : `g_10650AFC`, at 0x10650AFC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 244 bytes at
 *            0x00535020 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008A7790.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entries
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_535020.cpp
 *     disc: match: 244 bytes at 0x535020, and its TOC entries at 0x8A7790
 *
 * What the code does
 * ------------------
 * It writes six fields. It tests `v0 != 0`: when it holds, it writes one
 * field. It writes two fields. It tests `v3 != 0`: when it holds, it
 * writes one field. It writes two fields. It tests `v5 != 0`: when it
 * holds, it writes one field. It writes two fields. It tests `v7 != 0`:
 * when it holds, it writes one field.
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
 * The function reads three entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r10,0x7870(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes three four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address.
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
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_535020_s0`, `struct sub_535020_s1`,
 *   `struct sub_535020_s2` stand for what a pointer points to: only the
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
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_535020` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_535020_s0;
struct sub_535020_s1;
struct sub_535020_s2;
struct sub_535020_s0 {
    char pad_0[0x74];
    unsigned int f_74;
};
struct sub_535020_s1 {
    char pad_0[0x4];
    unsigned int f_4;
    unsigned int f_8;
    unsigned int f_c;
    unsigned int f_10;
    unsigned int f_14;
    unsigned int f_18;
    unsigned int f_1c;
    unsigned int f_20;
    unsigned int f_24;
    unsigned int f_28;
    char pad_2c[0x4];
    unsigned int f_30;
    char pad_34[0x8];
    unsigned int f_3c;
};
struct sub_535020_s2 {
    unsigned int f_0;
};

extern "C" {
extern struct sub_535020_s0 g_1064F530[];
extern struct sub_535020_s1 g_10650930[];
extern struct sub_535020_s2 g_10650AFC[];
}

extern "C" void sub_535020(void)
{
    unsigned int v0 = g_10650930->f_c;
    unsigned int v1 = g_1064F530->f_74;
    g_10650930->f_30 = v1;
    g_10650930->f_3c = 0;
    g_10650930->f_8 = 0;
    g_10650930->f_4 = 0;
    g_10650930->f_1c = v0;
    g_10650930->f_c = 0;
    if (v0 != 0) {
        unsigned int v2 = g_10650AFC->f_0;
        *(unsigned long long *)((((v0 << 4) + v2) - 0x10)) = 0;
    }
    unsigned int v3 = g_10650930->f_10;
    g_10650930->f_10 = 0;
    g_10650930->f_20 = v3;
    if (v3 != 0) {
        unsigned int v4 = g_10650AFC->f_0;
        *(unsigned long long *)((((v3 << 4) + v4) - 0x10)) = 0;
    }
    unsigned int v5 = g_10650930->f_14;
    g_10650930->f_14 = 0;
    g_10650930->f_24 = v5;
    if (v5 != 0) {
        unsigned int v6 = g_10650AFC->f_0;
        *(unsigned long long *)((((v5 << 4) + v6) - 0x10)) = 0;
    }
    unsigned int v7 = g_10650930->f_18;
    g_10650930->f_18 = 0;
    g_10650930->f_28 = v7;
    if (v7 != 0) {
        unsigned int v8 = g_10650AFC->f_0;
        *(unsigned long long *)((((v7 << 4) + v8) - 0x10)) = 0;
    }
}
