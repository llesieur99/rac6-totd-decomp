/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls `sub_3B1C48` and `sub_44D810`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_45A1A8`
 * Address  : 0x0045A1A8
 * Extent   : 0x0045A1A8 .. 0x0045A290 (232 bytes, 58 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_3B1C48`, at 0x003B1C48 (disc)
 * Callee   : `sub_44D810`, at 0x0044D810 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A5C54 (disc), the first of the four TOC entries it reads
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 232 bytes at
 *            0x0045A1A8 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008A5C54.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_45A1A8.cpp
 *     disc: match: 232 bytes at 0x45A1A8, and its TOC entries at 0x8A5C54
 *
 * What the code does
 * ------------------
 * It calls `sub_3B1C48` and `sub_44D810` and writes seven fields.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads four entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r28,0x5D34(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes four four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address;
 * an entry that holds a constant is the constant itself, so the literal
 * of the source is checked bit for bit.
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
 * * The arguments of `sub_3B1C48`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r6`, `r7` is its own.
 * * The arguments of `sub_44D810`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r8`, `r9`, `r10` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_45A1A8_s0`, `struct sub_45A1A8_s1`,
 *   `struct sub_45A1A8_s2`, `struct sub_45A1A8_s3` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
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
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_45A1A8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_45A1A8_s0;
struct sub_45A1A8_s1;
struct sub_45A1A8_s2;
struct sub_45A1A8_s3;
struct sub_45A1A8_s0 {
    unsigned int f_0;
};
struct sub_45A1A8_s1 {
    char pad_0[0x10];
    unsigned int f_10;
};
struct sub_45A1A8_s2 {
    char pad_0[0x54];
    struct sub_45A1A8_s1 *f_54;
};
struct sub_45A1A8_s3 {
    char pad_0[0x14];
    struct sub_45A1A8_s2 *f_14;
    char pad_18[0x118];
    unsigned int f_130;
    float f_134;
    char pad_138[0x4];
    float f_13c;
    unsigned char f_140;
};

extern "C" {
extern struct sub_45A1A8_s0 g_106755B0[];
extern void sub_3B1C48(void *);
extern void sub_44D810(void *, int);
}

extern "C" void sub_45A1A8(struct sub_45A1A8_s3 *p0)
{
    struct sub_45A1A8_s2 *v0 = p0->f_14;
    struct sub_45A1A8_s1 *v1 = v0->f_54;
    unsigned int v2 = v1->f_10;
    v1->f_10 = (v2 | 2);
    sub_3B1C48(p0);
    char *q0 = (char *)p0 + 0x138;
    unsigned int v3 = g_106755B0->f_0;
    g_106755B0->f_0 = ((((v3 * 0x343FD) + 0x270000) - 0x613D) >> 1);
    p0->f_130 = 1;
    p0->f_134 =
        ((((float)((((v3 * 0x343FD) + 0x270000) - 0x613D) >> 8)
                * 5.9604645e-08f) * 3.0f) + 3.0f);
    sub_44D810(q0, 4);
    p0->f_13c = 0.1f;
    unsigned int v4 = g_106755B0->f_0;
    g_106755B0->f_0 = ((((v4 * 0x343FD) + 0x270000) - 0x613D) >> 1);
    p0->f_140 = (((((v4 * 0x343FD) + 0x270000) - 0x613D) >> 0x10) & 1);
}
