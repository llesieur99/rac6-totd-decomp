/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls seven functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_58560`
 * Address  : 0x00058560
 * Extent   : 0x00058560 .. 0x000586A8 (328 bytes, 82 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Callee   : `sub_109C0`, at 0x000109C0 (disc)
 * Callee   : `sub_10C00`, at 0x00010C00 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_12DA0`, at 0x00012DA0 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_13CA0`, at 0x00013CA0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x0088A350, 0x0088A354, 0x0088A358 (disc),
 *            the slots of the three TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 328 bytes at
 *            0x00058560 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_58560.cpp
 *     disc: match: 328 bytes at 0x58560, and its TOC entries at 0x88A350,
 *       0x88A354, 0x88A358
 *
 * What the code does
 * ------------------
 * It tests `v0 != 0`: when it holds, it calls `sub_103E0`. It calls
 * `sub_10C00` and `sub_109C0`. It tests `r1 != 0 && r0 != -1`: when it
 * holds, it calls `sub_10C00` and `sub_13CA0`. It calls `sub_137E0` and
 * `sub_11070` and `sub_12DA0`.
 *
 * The extent
 * ----------
 * A frame and seven calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  Its last 4 bytes are a `nop` the assembler writes, and the
 * disc has it before the next function: the compiler aligns on eight
 * bytes a label only a branch reaches (`.p2align 3`), the function's
 * section takes that alignment, and its size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads three entries of the TOC, the first time with
 * `lfs f31,-0x5BE8(r2)`; they follow each other, but the code first reads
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
 * The frame
 * ---------
 * The locals `l0` and `l1` are in the frame of 288 bytes, above the 112
 * bytes it starts with - the link area and the parameter area of the
 * calls it makes - and below the registers it saves; the size of the
 * frame is the compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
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
 * * The arguments of `sub_10C00`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5` is its own.
 * * The arguments of `sub_11070`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_58560_l1`, `struct sub_58560_s0`, `struct sub_58560_s1`,
 *   `struct sub_58560_s2`, `struct sub_58560_s3`, `struct sub_58560_s4`,
 *   `struct sub_58560_s5` stand for what a pointer points to: only the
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
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_58560` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_58560_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[24];
};

struct sub_58560_s0;
struct sub_58560_s1;
struct sub_58560_s2;
struct sub_58560_s3;
struct sub_58560_s4;
struct sub_58560_s5;
struct sub_58560_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_58560_s1 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_58560_s2 {
    char pad_0[0x54];
    struct sub_58560_s0 *f_54;
};
struct sub_58560_s3 {
    char pad_0[0x54];
    struct sub_58560_s1 *f_54;
};
struct sub_58560_s4 {
    char pad_0[0x14];
    struct sub_58560_s3 *f_14;
};
struct sub_58560_s5 {
    char pad_0[0x10];
    struct sub_58560_s4 *f_10;
    char pad_14[0x7F];
    unsigned char f_93;
};

extern "C" {
extern void sub_103E0(void *, int);
extern unsigned char sub_109C0(unsigned int, int);
extern int sub_10C00(unsigned int, int);
extern void sub_11070(void *, void *);
extern void sub_12DA0(void *, void *, float, float, float);
extern void sub_137E0(void *, int);
extern void sub_13CA0(void *, void *, float);
}

extern "C" void sub_58560(struct sub_58560_s5 *p0)
{
    char l0[16];
    struct sub_58560_l1 l1;
    unsigned char v0 = p0->f_93;
    char *q0 = (char *)p0 + 0x20;
    if (v0 != 0) {
        sub_103E0(q0, 0);
    }
    struct sub_58560_s4 *v1 = p0->f_10;
    unsigned int v2 = (unsigned int)v1->f_14;
    int r0 = sub_10C00(v2, 0);
    unsigned int v3 = (unsigned int)v1->f_14;
    unsigned char r1 = sub_109C0(v3, 0);
    if (r1 != 0 && r0 != -1) {
        unsigned int v4 = (unsigned int)v1->f_14;
        int r2 = sub_10C00(v4, 0);
        struct sub_58560_s2 *v5 = (struct sub_58560_s2 *)v1->f_14;
        struct sub_58560_s0 *v6 = v5->f_54;
        unsigned int v7 = v6->f_40;
        sub_13CA0(v5, (void *)((r2 << 5) + v7), 0.05f);
    }
    sub_137E0(&l1, 0x17);
    unsigned int v8 = (unsigned int)v1->f_14;
    l1.f_0 = v8;
    l1.f_64 = 1;
    sub_11070(l0, &l1);
    struct sub_58560_s3 *v9 = v1->f_14;
    struct sub_58560_s1 *v10 = v9->f_54;
    char *v11 = v10->f_40;
    char *q1 = v11 + 0x480;
    sub_12DA0(v9, q1, 0.0f, 0.5f, 0.05f);
}
