/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with six tests: it calls ten functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_20C9F8`
 * Address  : 0x0020C9F8
 * Extent   : 0x0020C9F8 .. 0x0020CB80 (392 bytes, 98 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_11520`, at 0x00011520 (disc)
 * Callee   : `sub_120F0`, at 0x000120F0 (disc)
 * Callee   : `sub_123A0`, at 0x000123A0 (disc)
 * Callee   : `sub_12C70`, at 0x00012C70 (disc)
 * Callee   : `sub_13200`, at 0x00013200 (disc)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_13860`, at 0x00013860 (disc)
 * Callee   : `sub_13930`, at 0x00013930 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x0089660C, 0x00896610, 0x00896614 (disc),
 *            the slots of the three TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 392 bytes at
 *            0x0020C9F8 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_20C9F8.cpp
 *     disc: match: 392 bytes at 0x20C9F8, and its TOC entries at 0x89660C,
 *       0x896610, 0x896614
 *
 * What the code does
 * ------------------
 * It tests `(p0->f_14 - 0x1) <= 1`: when it holds, it tests again.
 *
 * The extent
 * ----------
 * A frame and ten calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads three entries of the TOC, the first time with
 * `lfs f1,0x66DC(r2)`; they follow each other, but the code first reads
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
 * * The arguments of `sub_10DC0`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r7` is its own.
 * * The arguments of `sub_11520`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r9` is its own.
 * * The arguments of `sub_13860`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r8`, `r10` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_20C9F8_s0`, `struct sub_20C9F8_s1`,
 *   `struct sub_20C9F8_s2`, `struct sub_20C9F8_s3`,
 *   `struct sub_20C9F8_s4`, `struct sub_20C9F8_s5`,
 *   `struct sub_20C9F8_s6`, `struct sub_20C9F8_s7`,
 *   `struct sub_20C9F8_s8` stand for what a pointer points to: only the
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_20C9F8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_20C9F8_s0;
struct sub_20C9F8_s1;
struct sub_20C9F8_s2;
struct sub_20C9F8_s3;
struct sub_20C9F8_s4;
struct sub_20C9F8_s5;
struct sub_20C9F8_s6;
struct sub_20C9F8_s7;
struct sub_20C9F8_s8;
struct sub_20C9F8_s0 {
    char pad_0[0x14];
    char *f_14;
    char pad_18[0x18];
    struct sub_20C9F8_s4 *f_30;
};
struct sub_20C9F8_s1 {
    unsigned short f_0;
};
struct sub_20C9F8_s2 {
    char pad_0[0x10];
    float f_10;
};
struct sub_20C9F8_s3 {
    char pad_0[0x54];
    struct sub_20C9F8_s5 *f_54;
};
struct sub_20C9F8_s4 {
    unsigned int f_0;
};
struct sub_20C9F8_s5 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_20C9F8_s6 {
    char pad_0[0x94];
    unsigned int f_94;
};
struct sub_20C9F8_s7 {
    char pad_0[0x14];
    unsigned int f_14;
    char pad_18[0x28];
    unsigned int f_40;
    char pad_44[0x30];
    unsigned int f_74;
};
struct sub_20C9F8_s8 {
    char pad_0[0x14];
    struct sub_20C9F8_s6 *f_14;
};

extern "C" {
extern int sub_10DC0(unsigned int);
extern void sub_11230(void *, void *, float, float, float);
extern char *sub_11520(void *);
extern char *sub_120F0(void *);
extern char *sub_123A0(void *);
extern char *sub_12C70(void *);
extern char *sub_13200(void *);
extern char *sub_13670(void *);
extern float sub_13860(void *);
extern void sub_13930(unsigned int, void *, void *, unsigned int);
}

extern "C" void sub_20C9F8(struct sub_20C9F8_s7 *p0, struct sub_20C9F8_s8 *p1)
{
    if ((p0->f_14 - 0x1) <= 1) {
        char *q0 = (char *)p1 + 0x1E00;
        if (p0->f_74 == 0) {
            struct sub_20C9F8_s0 *r0 = (struct sub_20C9F8_s0 *)(sub_11520(q0));
            if (r0 != 0 && (r0->f_30)->f_0 == 3) {
                int r1 = sub_10DC0((unsigned int)r0->f_14);
                if (r1 != 3) {
                    struct sub_20C9F8_s6 *v0 = p1->f_14;
                    char *r2 = sub_123A0(v0);
                    char *r3 = sub_120F0(r2);
                    struct sub_20C9F8_s1 *r4 =
                        (struct sub_20C9F8_s1 *)(sub_13200(r3));
                    if (r4->f_0 == p0->f_40) {
                        float r5 = sub_13860(r2);
                        struct sub_20C9F8_s2 *r6 =
                            (struct sub_20C9F8_s2 *)(sub_13670(r3));
                        if (r6->f_10 > r5) {
                            struct sub_20C9F8_s3 *v1 =
                                (struct sub_20C9F8_s3 *)r0->f_14;
                            struct sub_20C9F8_s5 *v2 = v1->f_54;
                            char *v3 = v2->f_40;
                            char *q1 = v3 + 0x60;
                            sub_11230(v1, q1, 0.0f, 1.0f, 0.05f);
                            char *v4 = r0->f_14;
                            char *r8 = sub_12C70(v4);
                            char *r9 = sub_12C70(v0);
                            sub_13930(v0->f_94,
                                      r9,
                                      r8,
                                      (unsigned int)r0->f_14);
                            p0->f_74 = 1;
                        }
                    }
                }
            }
        }
    }
}
