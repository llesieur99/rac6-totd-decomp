/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls seven functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_451400`
 * Address  : 0x00451400
 * Extent   : 0x00451400 .. 0x00451568 (360 bytes, 90 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_251018`, at 0x00251018 (disc)
 * Callee   : `sub_3C3118`, at 0x003C3118 (disc)
 * Callee   : `sub_44D138`, at 0x0044D138 (disc)
 * Callee   : `sub_4930C0`, at 0x004930C0 (disc)
 * Callee   : `sub_494348`, at 0x00494348 (disc)
 * Callee   : `sub_49DE38`, at 0x0049DE38 (disc)
 * Callee   : `sub_4A7170`, at 0x004A7170 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A5958, 0x008A595C, 0x008A5960 (disc),
 *            the slots of the three TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 360 bytes at
 *            0x00451400 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_451400.cpp
 *     disc: match: 360 bytes at 0x451400, and its TOC entries at 0x8A5958,
 *       0x8A595C, 0x8A5960
 *
 * What the code does
 * ------------------
 * It calls `sub_3C3118` and `sub_44D138` and writes one field. It tests
 * `v1->f_50 != 0xFFFF`: when it holds, it calls `sub_4A7170` and
 * `sub_49DE38`. It calls `sub_251018` and `sub_4930C0` and `sub_494348`
 * and writes three fields.
 *
 * The extent
 * ----------
 * A frame and seven calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_251018` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads three entries of the TOC, the first time with
 * `lfs f1,0x5A40(r2)`; they follow each other, but the code first reads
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
 * entries are compared too: an entry that holds a constant is the
 * constant itself, so the literal of the source is checked bit for bit.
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
 * * The arguments of `sub_4930C0`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r7`, `r8`, `r9`, `r10` is its own.
 * * The arguments of `sub_4A7170`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_451400_s0`, `struct sub_451400_s1`,
 *   `struct sub_451400_s10`, `struct sub_451400_s2`,
 *   `struct sub_451400_s3`, `struct sub_451400_s4`,
 *   `struct sub_451400_s5`, `struct sub_451400_s6`,
 *   `struct sub_451400_s7`, `struct sub_451400_s8`,
 *   `struct sub_451400_s9` stand for what a pointer points to: only the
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
 * * The name.  `sub_451400` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_451400_s0;
struct sub_451400_s1;
struct sub_451400_s10;
struct sub_451400_s2;
struct sub_451400_s3;
struct sub_451400_s4;
struct sub_451400_s5;
struct sub_451400_s6;
struct sub_451400_s7;
struct sub_451400_s8;
struct sub_451400_s9;
struct sub_451400_s0 {
    unsigned char f_0;
};
struct sub_451400_s1 {
    char pad_0[0x68];
    unsigned int f_68;
};
struct sub_451400_s10 {
    char pad_0[0x14];
    struct sub_451400_s8 *f_14;
    char pad_18[0x114];
    unsigned char f_12c;
};
struct sub_451400_s2 {
    char pad_0[0x6C];
    struct sub_451400_s0 *f_6c;
};
struct sub_451400_s3 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_451400_s4 {
    char pad_0[0x118];
    unsigned long long f_118;
};
struct sub_451400_s5 {
    char pad_0[0x50];
    unsigned short f_50;
    char pad_52[0x2];
    struct sub_451400_s9 *f_54;
    char pad_58[0x28];
    unsigned int f_80;
    unsigned int f_84;
    unsigned int f_88;
    char pad_8c[0xC];
    unsigned int f_98;
    char pad_9c[0x34];
    float f_d0;
};
struct sub_451400_s6 {
    char pad_0[0x54];
    struct sub_451400_s1 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_451400_s7 {
    char pad_0[0x54];
    struct sub_451400_s2 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_451400_s8 {
    char pad_0[0x54];
    struct sub_451400_s3 *f_54;
};
struct sub_451400_s9 {
    char pad_0[0x48];
    unsigned int f_48;
    unsigned int f_4c;
};

extern "C" {
extern void sub_251018(void *);
extern void sub_3C3118(void *);
extern void sub_44D138(void *);
extern int sub_4930C0(void *, int, int);
extern void sub_494348(void *, void *, float, float, float);
extern void sub_49DE38(unsigned int,
                       unsigned int,
                       unsigned int,
                       unsigned int,
                       void *,
                       void *,
                       float,
                       unsigned int);
extern void sub_4A7170(unsigned int, unsigned int, unsigned int);
}

extern "C" void sub_451400(struct sub_451400_s10 *p0)
{
    sub_3C3118(p0);
    char *q0 = (char *)p0 + 0xEC;
    sub_44D138(q0);
    struct sub_451400_s4 *v0 = (struct sub_451400_s4 *)p0->f_14;
    v0->f_118 = (v0->f_118 | 1);
    struct sub_451400_s5 *v1 = (struct sub_451400_s5 *)p0->f_14;
    if (v1->f_50 != 0xFFFF) {
        sub_4A7170(v1->f_80, v1->f_84, v1->f_88);
        struct sub_451400_s9 *v2 = v1->f_54;
        char *q1 = (char *)v1 + 0x30;
        sub_49DE38(v1->f_80,
                   v2->f_48,
                   v1->f_88,
                   v2->f_4c,
                   v1,
                   q1,
                   v1->f_d0,
                   v1->f_98);
    }
    sub_251018(p0->f_14);
    struct sub_451400_s6 *v3 = (struct sub_451400_s6 *)p0->f_14;
    struct sub_451400_s1 *v4 = v3->f_54;
    v3->f_118 =
        (((unsigned long long)(((unsigned long long)1 << v4->f_68) - 1) << 1)
                | v3->f_118);
    struct sub_451400_s7 *v5 = (struct sub_451400_s7 *)p0->f_14;
    struct sub_451400_s2 *v6 = v5->f_54;
    struct sub_451400_s0 *v7 = v6->f_6c;
    v5->f_118 = (v5->f_118 & (~((unsigned long long)1 << v7->f_0)));
    struct sub_451400_s8 *v8 = p0->f_14;
    int r5 = sub_4930C0(v8, 0x38, 0);
    struct sub_451400_s3 *v9 = v8->f_54;
    sub_494348(v8, (void *)((r5 << 5) + v9->f_40), 0.0f, 1.0f, 0.05f);
    p0->f_12c = 0;
}
