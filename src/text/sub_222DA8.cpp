/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls five functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_222DA8`
 * Address  : 0x00222DA8
 * Extent   : 0x00222DA8 .. 0x00222EE8 (320 bytes, 80 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_111F0`, at 0x000111F0 (disc)
 * Callee   : `sub_11300`, at 0x00011300 (disc)
 * Callee   : `sub_1F15F0`, at 0x001F15F0 (disc)
 * Callee   : `sub_1F1E30`, at 0x001F1E30 (disc)
 * Callee   : `sub_1F3728`, at 0x001F3728 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00896D4C, 0x00896D50 (disc),
 *            the slots of the two TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 320 bytes at
 *            0x00222DA8 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_222DA8.cpp
 *     disc: match: 320 bytes at 0x222DA8, and its TOC entries at 0x896D4C,
 *       0x896D50
 *
 * What the code does ------------------ It calls `sub_111F0` and
 * `sub_11300`. It tests a condition: when it holds, it returns `1`. It
 * calls `sub_1F1E30`. It tests `c0`: when it holds, it returns `1`. It
 * tests `q1->f_44 > 0.0f`: when it holds, it calls `sub_1F15F0` and
 * returns `(unsigned char)r2`; otherwise it returns `0`. It returns an
 * `int`.
 *
 * The extent
 * ----------
 * A frame and five calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, the first time with
 * `lfs f1,0x6E18(r2)`; they follow each other, but the code first reads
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
 * * The arguments of `sub_11300`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4` is its own.
 * * The arguments of `sub_1F15F0`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6` is its own.
 * * The arguments of `sub_1F1E30`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_222DA8_s0`, `struct sub_222DA8_s1` stand for what a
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
 * * The tests in one value.  `c0` holds the tests as one `bool`, which
 *   the compiler lays out as the disc does; the same tests written in the
 *   `if` give other bytes (docs/COMPILER.md, a test and a call as one
 *   truth value).
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_222DA8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_222DA8_s0;
struct sub_222DA8_s1;
struct sub_222DA8_s0 {
    char pad_0[0x3C];
    float f_3c;
    char pad_40[0x4];
    float f_44;
};
struct sub_222DA8_s1 {
    char pad_0[0x10];
    char *f_10;
};

extern "C" {
extern float sub_111F0(void *);
extern int sub_11300(void *);
extern unsigned char sub_1F15F0(unsigned int, int);
extern unsigned char sub_1F1E30(unsigned int, int);
extern unsigned char sub_1F3728(unsigned int, int);
}

extern "C" int sub_222DA8(struct sub_222DA8_s1 *p0)
{
    char *v0 = p0->f_10;
    float r0 = sub_111F0(p0);
    char *q0 = p0->f_10 + 0x14C4;
    int r1 = sub_11300(q0);
    if (r1 == 0x218) {
        if (r0 < 0.3f) {
            if (sub_1F3728((unsigned int)p0->f_10, 1) != 0) {
                return 1;
            }
        }
    }
    struct sub_222DA8_s0 *q1 = (struct sub_222DA8_s0 *)(v0 + 0x12F0);
    bool c1 = q1->f_3c > 0.0f && sub_1F1E30((unsigned int)p0->f_10, 0) != 0;
    if (c1) {
        return 1;
    }
    if (q1->f_44 > 0.0f) {
        unsigned char r2 = sub_1F15F0((unsigned int)p0->f_10, 1);
        return (unsigned char)r2;
    } else {
        return 0;
    }
}
