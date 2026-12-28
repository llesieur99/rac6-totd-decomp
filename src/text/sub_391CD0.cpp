/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls `sub_251B98`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_391CD0`
 * Address  : 0x00391CD0
 * Extent   : 0x00391CD0 .. 0x00391DE0 (272 bytes, 68 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_251B98`, at 0x00251B98 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A26A4, 0x008A26A8, 0x008A26AC, 0x008A26B0,
 *            0x008A26B4 (disc),
 *            the slots of the five TOC entries it reads
 * Global   : `g_10063BE8`, at 0x10063BE8 (disc)
 * Global   : `g_1036B0E0`, at 0x1036B0E0 (disc)
 * Global   : `g_1036B0E8`, at 0x1036B0E8 (disc)
 * Global   : `g_1036B0F8`, at 0x1036B0F8 (disc)
 * Global   : `g_1036B518`, at 0x1036B518 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 272 bytes at
 *            0x00391CD0 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callee at
 * its retail address, its TOC entries at their slots and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_391CD0.cpp
 *     disc: match: 272 bytes at 0x391CD0, and its TOC entries at 0x8A26A4,
 *       0x8A26A8, 0x8A26AC, 0x8A26B0, 0x8A26B4
 *
 * What the code does
 * ------------------
 * It tests `p1->f_4 != 0`: when it holds, it writes one field and tests
 * again. It calls `sub_251B98` and writes four fields.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.  `sub_251B98` is not a function of the game but a TOC-adjusting
 * stub the linker put between the functions: the call goes through it,
 * and the link step writes the TOC restore after the call, as the disc
 * has it (docs/ABI.md, the stub groups and the import stubs).  Its last 4
 * bytes are a `nop` the assembler writes, and the disc has it before the
 * next function: the compiler aligns on eight bytes a label only a branch
 * reaches (`.p2align 3`), the function's section takes that alignment,
 * and its size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads five entries of the TOC, the first time with
 * `lwz r11,0x2784(r2)`; they follow each other, but the code first reads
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
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The arguments of `sub_251B98`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r9` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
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
 *   `struct sub_391CD0_s0`, `struct sub_391CD0_s1`,
 *   `struct sub_391CD0_s2`, `struct sub_391CD0_s3`,
 *   `struct sub_391CD0_s4` stand for what a pointer points to: only the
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_391CD0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_391CD0_s0;
struct sub_391CD0_s1;
struct sub_391CD0_s2;
struct sub_391CD0_s3;
struct sub_391CD0_s4;
struct sub_391CD0_s0 {
    char pad_0[0xA];
    unsigned char f_a;
};
struct sub_391CD0_s1 {
    unsigned long long f_0;
};
struct sub_391CD0_s2 {
    unsigned char f_0;
};
struct sub_391CD0_s3 {
    int f_0;
    int f_4;
    char pad_8[0x4];
    int f_c;
};
struct sub_391CD0_s4 {
    int f_0;
    int f_4;
    char pad_8[0x13F8];
    int f_1400;
};

extern "C" {
extern struct sub_391CD0_s0 g_10063BE8[];
extern struct sub_391CD0_s1 g_1036B0E0[];
extern struct sub_391CD0_s2 g_1036B0E8[];
extern char g_1036B0F8[];
extern char g_1036B518[];
extern void sub_251B98(void *, void *, int);
}

extern "C" void sub_391CD0(struct sub_391CD0_s3 *p0, struct sub_391CD0_s4 *p1)
{
    char *q0 = (char *)p1 + 0x427;
    if (p1->f_4 != 0) {
        g_1036B0E8->f_0 = 1;
        if (p1->f_1400 > p1->f_0) {
            p0->f_0 = -1;
            p0->f_4 = (p1->f_0 - p1->f_1400);
            g_1036B0E0->f_0 = 0;
            return;
        }
    }
    sub_251B98(g_1036B0F8, q0, 0x41F);
    char *q1 = (char *)p1 + 0x8;
    sub_251B98(g_1036B518, q1, 0x41F);
    char *q2 = (char *)p1 + 0x12E0;
    sub_251B98(g_10063BE8, q2, 0xA);
    g_10063BE8->f_a = 0;
    g_1036B0E0->f_0 = (int)p1->f_0;
    p0->f_0 = 1;
    p0->f_c = 0;
}
