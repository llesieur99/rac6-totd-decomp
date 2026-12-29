/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_1A4648`
 * Address  : 0x001A4648
 * Extent   : 0x001A4648 .. 0x001A4748 (256 bytes, 64 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_10770`, at 0x00010770 (disc)
 * Callee   : `sub_12980`, at 0x00012980 (disc)
 * Callee   : `sub_13960`, at 0x00013960 (disc)
 * Callee   : `sub_BE418`, at 0x000BE418 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x00894038 (disc), the TOC entry it reads
 * Global   : `g_101D42F0`, at 0x101D42F0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 256 bytes at
 *            0x001A4648 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x00894038.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_1A4648.cpp
 *     disc: match: 256 bytes at 0x1A4648, and its TOC entries at 0x894038
 *
 * What the code does
 * ------------------
 * It tests `p0->f_90c != 0`: when it holds, it calls `sub_13960` and
 * `sub_BE418`, writes four fields and tests again.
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
 * `lwz r12,0x4100(r2)`.  The base is the module descriptor's for this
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
 * * The arguments of `sub_10770`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The arguments of `sub_BE418`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r7`, `r8`, `r10` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_1A4648_s0`, `struct sub_1A4648_s1`,
 *   `struct sub_1A4648_s2`, `struct sub_1A4648_s3`,
 *   `struct sub_1A4648_s4` stand for what a pointer points to: only the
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
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_1A4648` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_1A4648_s0;
struct sub_1A4648_s1;
struct sub_1A4648_s2;
struct sub_1A4648_s3;
struct sub_1A4648_s4;
struct sub_1A4648_s0 {
    char pad_0[0x154];
    float f_154;
    float f_158;
};
struct sub_1A4648_s1 {
    char pad_0[0x214];
    float f_214;
    float f_218;
};
struct sub_1A4648_s2 {
    char pad_0[0x50];
    unsigned short f_50;
    char pad_52[0x2];
    struct sub_1A4648_s3 *f_54;
    char pad_58[0x28];
    unsigned int f_80;
    unsigned int f_84;
    unsigned int f_88;
    char pad_8c[0xC];
    unsigned int f_98;
    char pad_9c[0x34];
    float f_d0;
};
struct sub_1A4648_s3 {
    char pad_0[0x48];
    unsigned int f_48;
    int f_4c;
};
struct sub_1A4648_s4 {
    char pad_0[0x14];
    struct sub_1A4648_s2 *f_14;
    char pad_18[0x538];
    struct sub_1A4648_s1 *f_550;
    char pad_554[0x39C];
    unsigned int f_8f0;
    char pad_8f4[0x18];
    unsigned char f_90c;
};

extern "C" {
extern struct sub_1A4648_s0 g_101D42F0[];
extern void sub_10770(unsigned int, unsigned int, unsigned int);
extern void sub_12980(unsigned int,
                      unsigned int,
                      unsigned int,
                      unsigned int,
                      void *,
                      void *,
                      float,
                      unsigned int);
extern void sub_13960(unsigned int);
extern void sub_BE418(void *);
}

extern "C" void sub_1A4648(struct sub_1A4648_s4 *p0)
{
    if (p0->f_90c != 0) {
        sub_13960((unsigned int)p0->f_14);
        float t1 = g_101D42F0->f_158;
        struct sub_1A4648_s1 *v0 = p0->f_550;
        v0->f_214 = g_101D42F0->f_154;
        v0->f_218 = t1;
        p0->f_90c = 0;
        p0->f_8f0 = (p0->f_8f0 & 0xFFFFFF7F);
        sub_BE418(p0);
        struct sub_1A4648_s2 *v1 = p0->f_14;
        if (v1->f_50 != 0xFFFF) {
            sub_10770(v1->f_80, v1->f_84, v1->f_88);
            struct sub_1A4648_s3 *v2 = v1->f_54;
            char *q0 = (char *)v1 + 0x30;
            sub_12980(v1->f_80,
                      v2->f_48,
                      v1->f_88,
                      v2->f_4c,
                      v1,
                      q0,
                      v1->f_d0,
                      v1->f_98);
        }
    }
}
