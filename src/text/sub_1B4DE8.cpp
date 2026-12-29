/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_1B4DE8`
 * Address  : 0x001B4DE8
 * Extent   : 0x001B4DE8 .. 0x001B4E7C (148 bytes, 37 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_11840`, at 0x00011840 (disc)
 * Callee   : `sub_1B5E88`, at 0x001B5E88 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x00894680 (disc), the first of the three TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 148 bytes at
 *            0x001B4DE8 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x00894680.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_1B4DE8.cpp
 *     disc: match: 148 bytes at 0x1B4DE8, and its TOC entries at 0x894680
 *
 * What the code does
 * ------------------
 * It calls `sub_1B5E88` and `sub_11840` and `sub_11230` and writes three
 * fields.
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
 * The function reads three entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lfs f1,0x4750(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes three four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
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
 * * The arguments of `sub_1B5E88`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r8`, `r10` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_1B4DE8_s0`, `struct sub_1B4DE8_s1`,
 *   `struct sub_1B4DE8_s2` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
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
 * * The name.  `sub_1B4DE8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_1B4DE8_s0;
struct sub_1B4DE8_s1;
struct sub_1B4DE8_s2;
struct sub_1B4DE8_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_1B4DE8_s1 {
    char pad_0[0x54];
    struct sub_1B4DE8_s0 *f_54;
};
struct sub_1B4DE8_s2 {
    char pad_0[0x14];
    struct sub_1B4DE8_s1 *f_14;
    char pad_18[0x9C];
    unsigned int f_b4;
    char pad_b8[0x8D8];
    unsigned int f_990;
    unsigned char f_994;
};

extern "C" {
extern void sub_11230(void *, void *, float, float, float);
extern int sub_11840(void *, int, int);
extern void sub_1B5E88(void *);
}

extern "C" void sub_1B4DE8(struct sub_1B4DE8_s2 *p0)
{
    p0->f_b4 = (p0->f_b4 & 0xFFFFFFFE);
    sub_1B5E88(p0);
    int r1 = sub_11840(p0->f_14, 0x4C, 0);
    sub_11230(p0->f_14,
              (void *)((r1 << 5) + ((p0->f_14)->f_54)->f_40),
              0.0f,
              1.0f,
              0.05f);
    p0->f_990 = -1;
    p0->f_994 = 0;
}
