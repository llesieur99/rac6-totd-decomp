/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_4DE00`
 * Address  : 0x0004DE00
 * Extent   : 0x0004DE00 .. 0x0004DF28 (296 bytes, 74 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_10350`, at 0x00010350 (disc)
 * Callee   : `sub_116A0`, at 0x000116A0 (disc)
 * Callee   : `sub_11A10`, at 0x00011A10 (disc)
 * Callee   : `sub_11B70`, at 0x00011B70 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x0088A148, 0x0088A160 (disc),
 *            the slots of the two TOC entries it reads
 * Global   : `g_101AFF10`, at 0x101AFF10 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 296 bytes at
 *            0x0004DE00 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_4DE00.cpp
 *     disc: match: 296 bytes at 0x4DE00, and its TOC entries at 0x88A148,
 *       0x88A160
 *
 * What the code does
 * ------------------
 * It calls `sub_11B70`. It tests `r0->f_50 != 0xFFFF`: when it holds, it
 * calls `sub_10350` and tests again. It calls `sub_116A0` and `sub_11A10`
 * and writes three fields. It returns an `unsigned int`.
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
 * The function reads two entries of the TOC, the first time with
 * `lfs f1,-0x5DD8(r2)`; they do not follow each other.  The compiler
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
 * * The arguments of `sub_10350`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The arguments of `sub_116A0`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r8`, `r10` is its own.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_4DE00_s0`, `struct sub_4DE00_s1`, `struct sub_4DE00_s2`,
 *   `struct sub_4DE00_s3`, `struct sub_4DE00_s4` stand for what a pointer
 *   points to: only the fields the code reaches are written, at their
 *   offsets, named by them, with padding between them; the rest of the
 *   layout is unknown.  The code reaches the fields through the structure
 *   because the compiler then keeps each field's offset in the load or
 *   store that uses it, as the disc does; a byte pointer plus an offset
 *   makes it compute the address apart when the code reaches the same
 *   field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_4DE00` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_4DE00_s0;
struct sub_4DE00_s1;
struct sub_4DE00_s2;
struct sub_4DE00_s3;
struct sub_4DE00_s4;
struct sub_4DE00_s0 {
    char pad_0[0x40];
    unsigned int f_40;
    char pad_44[0xC];
    unsigned short f_50;
    char pad_52[0x12];
    unsigned int f_64;
    char pad_68[0x18];
    struct sub_4DE00_s2 *f_80;
    char pad_84[0x4];
    struct sub_4DE00_s3 *f_88;
    char pad_8c[0x44];
    float f_d0;
    char pad_d4[0x6C];
    unsigned long long f_140;
    unsigned long long f_148;
};
struct sub_4DE00_s1 {
    char pad_0[0x10];
    unsigned long long f_10;
    unsigned long long f_18;
};
struct sub_4DE00_s2 {
    char pad_0[0x79];
    unsigned char f_79;
};
struct sub_4DE00_s3 {
    char pad_0[0x79];
    unsigned char f_79;
};
struct sub_4DE00_s4 {
    char pad_0[0xD0];
    float f_d0;
};

extern "C" {
extern struct sub_4DE00_s1 g_101AFF10[];
extern void sub_10350(void *, void *);
extern void sub_116A0(void *, int);
extern void sub_11A10(unsigned int, void *);
extern char *sub_11B70(int, int, void *, void *, float);
}

extern "C" unsigned int sub_4DE00(int p0,
                                  int p1,
                                  char *p2,
                                  struct sub_4DE00_s4 *p3)
{
    char *q0 = (char *)p3 + 0x30;
    struct sub_4DE00_s0 *r0 =
        (struct sub_4DE00_s0 *)(sub_11B70(p1, 0x170, q0, p3, 1.0f));
    if (r0->f_50 != 0xFFFF) {
        struct sub_4DE00_s2 *v0 = r0->f_80;
        struct sub_4DE00_s3 *v1 = r0->f_88;
        sub_10350(v0, v1);
        if (v0 != 0) {
            v0->f_79 = (v0->f_79 & 0xFFFFFFF7);
        }
        if (v1 != 0) {
            v1->f_79 = (v1->f_79 & 0xFFFFFFF7);
        }
    }
    sub_116A0(r0, 0);
    char *q1 = p2 + 0x1;
    r0->f_d0 = p3->f_d0;
    sub_11A10(r0->f_40, q1);
    unsigned long long t1 = g_101AFF10->f_18;
    r0->f_140 = g_101AFF10->f_10;
    r0->f_148 = t1;
    return r0->f_64;
}
