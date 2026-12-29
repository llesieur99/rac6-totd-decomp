/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_42C5C0`
 * Address  : 0x0042C5C0
 * Extent   : 0x0042C5C0 .. 0x0042C858 (664 bytes, 166 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F1B8`, at 0x0024F1B8 (disc)
 * Callee   : `sub_250278`, at 0x00250278 (disc)
 * Callee   : `sub_2521B8`, at 0x002521B8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A4ECC (disc), the first of the two TOC entries it reads
 * Global   : `g_1006385C`, at 0x1006385C (disc)
 * Global   : `g_10369140`, at 0x10369140 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 664 bytes at
 *            0x0042C5C0 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008A4ECC.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_42C5C0.cpp
 *     disc: match: 664 bytes at 0x42C5C0, and its TOC entries at 0x8A4ECC
 *
 * What the code does
 * ------------------
 * It calls `sub_2521B8`. It tests `(r0->f_58 & 0x80) != 0`: when it
 * holds, it calls `sub_250278` and `sub_24F1B8` and writes ten fields;
 * otherwise it calls `sub_250278` and `sub_24F1B8` and writes ten fields.
 * It tests `(r0->f_58 & 0x40) != 0`: when it holds, it calls `sub_250278`
 * and `sub_24F1B8` and writes five fields; otherwise it calls
 * `sub_250278` and `sub_24F1B8` and writes five fields.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_24F1B8` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_250278` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_2521B8` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r31,0x4FAC(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes two four-byte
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
 * * The arguments of `sub_250278`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r6`, `r7`, `r8`, `r9`, `r10` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_42C5C0_s0`, `struct sub_42C5C0_s1`,
 *   `struct sub_42C5C0_s10`, `struct sub_42C5C0_s11`,
 *   `struct sub_42C5C0_s12`, `struct sub_42C5C0_s13`,
 *   `struct sub_42C5C0_s14`, `struct sub_42C5C0_s2`,
 *   `struct sub_42C5C0_s3`, `struct sub_42C5C0_s4`,
 *   `struct sub_42C5C0_s5`, `struct sub_42C5C0_s6`,
 *   `struct sub_42C5C0_s7`, `struct sub_42C5C0_s8`,
 *   `struct sub_42C5C0_s9` stand for what a pointer points to: only the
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
 * * The name.  `sub_42C5C0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_42C5C0_s0;
struct sub_42C5C0_s1;
struct sub_42C5C0_s10;
struct sub_42C5C0_s11;
struct sub_42C5C0_s12;
struct sub_42C5C0_s13;
struct sub_42C5C0_s14;
struct sub_42C5C0_s2;
struct sub_42C5C0_s3;
struct sub_42C5C0_s4;
struct sub_42C5C0_s5;
struct sub_42C5C0_s6;
struct sub_42C5C0_s7;
struct sub_42C5C0_s8;
struct sub_42C5C0_s9;
struct sub_42C5C0_s0 {
    char pad_0[0x58];
    unsigned int f_58;
};
struct sub_42C5C0_s1 {
    char pad_0[0x30];
    float f_30;
    float f_34;
    float f_38;
    char pad_3c[0x20];
    float f_5c;
    float f_60;
};
struct sub_42C5C0_s10 {
    char pad_0[0x30];
    float f_30;
    float f_34;
    float f_38;
};
struct sub_42C5C0_s11 {
    char pad_0[0x30];
    float f_30;
    float f_34;
    float f_38;
};
struct sub_42C5C0_s12 {
    char pad_0[0x30];
    float f_30;
    float f_34;
    float f_38;
};
struct sub_42C5C0_s13 {
    char pad_0[0x30];
    float f_30;
    float f_34;
    float f_38;
};
struct sub_42C5C0_s14 {
    char pad_0[0x30];
    float f_30;
    float f_34;
    float f_38;
};
struct sub_42C5C0_s2 {
    char pad_0[0x30];
    float f_30;
    float f_34;
    float f_38;
    char pad_3c[0x20];
    float f_5c;
    float f_60;
};
struct sub_42C5C0_s3 {
    char pad_0[0x30];
    float f_30;
    float f_34;
    float f_38;
    char pad_3c[0x20];
    float f_5c;
    float f_60;
};
struct sub_42C5C0_s4 {
    char pad_0[0x30];
    float f_30;
    float f_34;
    float f_38;
    char pad_3c[0x20];
    float f_5c;
    float f_60;
};
struct sub_42C5C0_s5 {
    char pad_0[0x30];
    float f_30;
    float f_34;
    float f_38;
    char pad_3c[0x20];
    float f_5c;
    float f_60;
};
struct sub_42C5C0_s6 {
    char pad_0[0x30];
    float f_30;
    float f_34;
    float f_38;
    char pad_3c[0x20];
    float f_5c;
    float f_60;
};
struct sub_42C5C0_s7 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_42C5C0_s8 {
    unsigned int f_0;
    struct sub_42C5C0_s14 *f_4;
    unsigned int f_8;
    struct sub_42C5C0_s9 *f_c;
    struct sub_42C5C0_s10 *f_10;
    struct sub_42C5C0_s11 *f_14;
    unsigned int f_18;
    struct sub_42C5C0_s12 *f_1c;
    struct sub_42C5C0_s13 *f_20;
};
struct sub_42C5C0_s9 {
    char pad_0[0x30];
    float f_30;
    float f_34;
    float f_38;
};

extern "C" {
extern struct sub_42C5C0_s7 g_1006385C[];
extern struct sub_42C5C0_s8 g_10369140[];
extern char *sub_24F1B8(void *, int);
extern char *sub_250278(unsigned int);
extern char *sub_2521B8(int);
}

extern "C" void sub_42C5C0(void)
{
    struct sub_42C5C0_s0 *r0 = (struct sub_42C5C0_s0 *)(sub_2521B8(0));
    if ((r0->f_58 & 0x80) != 0) {
        char *r1 = sub_250278(g_10369140->f_0);
        struct sub_42C5C0_s3 *r2 = (struct sub_42C5C0_s3 *)(sub_24F1B8(r1, 1));
        r2->f_5c = g_1006385C->f_0;
        r2->f_60 = g_1006385C->f_4;
        r2->f_30 = (g_10369140->f_4)->f_30;
        r2->f_34 = (g_10369140->f_4)->f_34;
        r2->f_38 = (g_10369140->f_4)->f_38;
        char *r3 = sub_250278(g_10369140->f_8);
        struct sub_42C5C0_s4 *r4 = (struct sub_42C5C0_s4 *)(sub_24F1B8(r3, 1));
        r4->f_5c = g_1006385C->f_0;
        r4->f_60 = g_1006385C->f_4;
        r4->f_30 = (g_10369140->f_c)->f_30;
        r4->f_34 = (g_10369140->f_c)->f_34;
        r4->f_38 = (g_10369140->f_c)->f_38;
    } else {
        char *r9 = sub_250278(g_10369140->f_0);
        struct sub_42C5C0_s1 *r10 =
            (struct sub_42C5C0_s1 *)(sub_24F1B8(r9, 1));
        r10->f_5c = g_1006385C->f_8;
        r10->f_60 = g_1006385C->f_c;
        r10->f_30 = (g_10369140->f_10)->f_30;
        r10->f_34 = (g_10369140->f_10)->f_34;
        r10->f_38 = (g_10369140->f_10)->f_38;
        char *r11 = sub_250278(g_10369140->f_8);
        struct sub_42C5C0_s2 *r12 =
            (struct sub_42C5C0_s2 *)(sub_24F1B8(r11, 1));
        r12->f_5c = g_1006385C->f_8;
        r12->f_60 = g_1006385C->f_c;
        r12->f_30 = (g_10369140->f_14)->f_30;
        r12->f_34 = (g_10369140->f_14)->f_34;
        r12->f_38 = (g_10369140->f_14)->f_38;
    }
    if ((r0->f_58 & 0x40) != 0) {
        char *r5 = sub_250278(g_10369140->f_18);
        struct sub_42C5C0_s5 *r6 = (struct sub_42C5C0_s5 *)(sub_24F1B8(r5, 1));
        r6->f_5c = g_1006385C->f_0;
        r6->f_60 = g_1006385C->f_4;
        r6->f_30 = (g_10369140->f_1c)->f_30;
        r6->f_34 = (g_10369140->f_1c)->f_34;
        r6->f_38 = (g_10369140->f_1c)->f_38;
    } else {
        char *r7 = sub_250278(g_10369140->f_18);
        struct sub_42C5C0_s6 *r8 = (struct sub_42C5C0_s6 *)(sub_24F1B8(r7, 1));
        r8->f_5c = g_1006385C->f_8;
        r8->f_60 = g_1006385C->f_c;
        r8->f_30 = (g_10369140->f_20)->f_30;
        r8->f_34 = (g_10369140->f_20)->f_34;
        r8->f_38 = (g_10369140->f_20)->f_38;
    }
}
