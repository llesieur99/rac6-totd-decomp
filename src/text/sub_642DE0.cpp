/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_642DE0`
 * Address  : 0x00642DE0
 * Extent   : 0x00642DE0 .. 0x00642EA0 (192 bytes, 48 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_5B23C0`, at 0x005B23C0 (disc)
 * Callee   : `sub_5B2588`, at 0x005B2588 (disc)
 * Callee   : `sub_5F4998`, at 0x005F4998 (disc)
 * Callee   : `sub_5F67A0`, at 0x005F67A0 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A9A04, 0x008A9A08 (disc),
 *            the slots of the two TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 192 bytes at
 *            0x00642DE0 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_642DE0.cpp
 *     disc: match: 192 bytes at 0x642DE0, and its TOC entries at 0x8A9A04,
 *       0x8A9A08
 *
 * What the code does
 * ------------------
 * It calls `sub_5B23C0` and `sub_5F4998` and `sub_5F67A0` and
 * `sub_5B2588` and writes one field.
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
 * `lfs f1,-0x6454(r2)`; they follow each other, but the code first reads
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
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_642DE0_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_642DE0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_642DE0_s0;
struct sub_642DE0_s0 {
    char pad_0[0x8];
    unsigned int f_8;
    char pad_c[0x14];
    unsigned int f_20;
};

extern "C" {
extern void sub_5B23C0(unsigned int, float);
extern void sub_5B2588(unsigned int, int, float, float, float);
extern char *sub_5F4998(int);
extern unsigned int sub_5F67A0(void *,
                               int,
                               void *,
                               int,
                               int,
                               void *,
                               int,
                               int,
                               int,
                               int);
}

extern "C" void sub_642DE0(struct sub_642DE0_s0 *p0,
                           int p1,
                           float f0,
                           float f1)
{
    sub_5B23C0(p0->f_20, f0);
    unsigned int v0 = p0->f_8;
    char *r1 = sub_5F4998(1);
    unsigned int r2 =
        sub_5F67A0(r1,
                   (int)p1,
                   (void *)v0,
                   0,
                   0,
                   (void *)(-1),
                   0,
                   -1,
                   0,
                   0xFF);
    p0->f_20 = r2;
    sub_5B2588(r2, 0, 0.0f, 1.0f, f1);
}
