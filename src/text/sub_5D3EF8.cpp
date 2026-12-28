/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with seven tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5D3EF8`
 * Address  : 0x005D3EF8
 * Extent   : 0x005D3EF8 .. 0x005D4048 (336 bytes, 84 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_5E5D48`, at 0x005E5D48 (disc)
 * Callee   : `sub_5E7550`, at 0x005E7550 (disc)
 * Callee   : `sub_5E8138`, at 0x005E8138 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A874C, 0x008A8750 (disc),
 *            the slots of the two TOC entries it reads
 * Global   : `g_106F5818`, at 0x106F5818 (disc)
 * Global   : `g_106F5819`, at 0x106F5819 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 336 bytes at
 *            0x005D3EF8 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5D3EF8.cpp
 *     disc: match: 336 bytes at 0x5D3EF8, and its TOC entries at 0x8A874C,
 *       0x8A8750
 *
 * What the code does
 * ------------------
 * It tests `(v0->f_74 & 0x1000000) == 0`: when it holds, it writes one
 * field, tests again and returns `1`; otherwise it tests again and
 * returns `0`. It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, the first time with
 * `lwz r10,-0x770C(r2)`; they follow each other, but the code first reads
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
 * * The arguments of `sub_5E5D48`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r6`, `r8`, `r9`, `r10` is its own.
 * * The arguments of `sub_5E7550`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r6`, `r8`, `r9`, `r10` is its own.
 * * The arguments of `sub_5E8138`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r8`, `r9`, `r10` is its own.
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
 *   `struct sub_5D3EF8_s0`, `struct sub_5D3EF8_s1`,
 *   `struct sub_5D3EF8_s2`, `struct sub_5D3EF8_s3`,
 *   `struct sub_5D3EF8_s4`, `struct sub_5D3EF8_s5`,
 *   `struct sub_5D3EF8_s6`, `struct sub_5D3EF8_s7` stand for what a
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_5D3EF8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_5D3EF8_s0;
struct sub_5D3EF8_s1;
struct sub_5D3EF8_s2;
struct sub_5D3EF8_s3;
struct sub_5D3EF8_s4;
struct sub_5D3EF8_s5;
struct sub_5D3EF8_s6;
struct sub_5D3EF8_s7;
struct sub_5D3EF8_s0 {
    unsigned char f_0;
};
struct sub_5D3EF8_s1 {
    unsigned char f_0;
};
struct sub_5D3EF8_s2 {
    char pad_0[0xC];
    unsigned char f_c;
};
struct sub_5D3EF8_s3 {
    char pad_0[0xC];
    unsigned char f_c;
};
struct sub_5D3EF8_s4 {
    char pad_0[0x44];
    struct sub_5D3EF8_s3 *f_44;
    char pad_48[0x2C];
    unsigned int f_74;
};
struct sub_5D3EF8_s5 {
    char pad_0[0x8C];
    float f_8c;
};
struct sub_5D3EF8_s6 {
    char pad_0[0x58];
    unsigned int f_58;
};
struct sub_5D3EF8_s7 {
    struct sub_5D3EF8_s6 *f_0;
};

extern "C" {
extern struct sub_5D3EF8_s0 g_106F5818[];
extern struct sub_5D3EF8_s1 g_106F5819[];
extern void sub_5E5D48(void *, int);
extern void sub_5E7550(void *, void *);
extern void sub_5E8138(void *);
}

extern "C" int sub_5D3EF8(struct sub_5D3EF8_s7 *p0)
{
    struct sub_5D3EF8_s4 *v0 = (struct sub_5D3EF8_s4 *)p0->f_0;
    if ((v0->f_74 & 0x1000000) == 0) {
        struct sub_5D3EF8_s2 *v1 = (struct sub_5D3EF8_s2 *)v0->f_44;
        if (v1->f_c != 0) {
            if (g_106F5818->f_0 == 0) {
                sub_5E8138(v0);
            } else {
                sub_5E5D48(v0, 1);
            }
        } else {
            if (g_106F5819->f_0 == 0) {
                sub_5E8138(v0);
            } else {
                sub_5E5D48(v0, 1);
            }
        }
        p0->f_0 = 0;
        return 1;
    } else {
        struct sub_5D3EF8_s3 *v2 = v0->f_44;
        if (v2->f_c != 0) {
            if (g_106F5818->f_0 == 0) {
                v0->f_74 = ((v0->f_74 & -0x200701) | 0x100000);
                struct sub_5D3EF8_s5 *v3 = (struct sub_5D3EF8_s5 *)p0->f_0;
                v3->f_8c = 0.0f;
                struct sub_5D3EF8_s6 *v4 = p0->f_0;
                sub_5E7550(v4, ((char *)v4 + v4->f_58));
            } else {
                sub_5E5D48(v0, 0);
            }
        } else {
            if (g_106F5819->f_0 == 0) {
                v0->f_74 = ((v0->f_74 & -0x200701) | 0x100000);
                struct sub_5D3EF8_s5 *v5 = (struct sub_5D3EF8_s5 *)p0->f_0;
                v5->f_8c = 0.0f;
                struct sub_5D3EF8_s6 *v6 = p0->f_0;
                sub_5E7550(v6, ((char *)v6 + v6->f_58));
            } else {
                sub_5E5D48(v0, 0);
            }
        }
        return 0;
    }
}
