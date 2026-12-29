/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls six functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_219A70`
 * Address  : 0x00219A70
 * Extent   : 0x00219A70 .. 0x00219B3C (204 bytes, 51 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_10750`, at 0x00010750 (disc)
 * Callee   : `sub_11EA0`, at 0x00011EA0 (disc)
 * Callee   : `sub_13140`, at 0x00013140 (disc)
 * Callee   : `sub_1E0DE8`, at 0x001E0DE8 (disc)
 * Callee   : `sub_1E3F30`, at 0x001E3F30 (disc)
 * Callee   : `sub_2265E0`, at 0x002265E0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x00896A28 (disc), the first of the three TOC entries it reads
 * Global   : `g_10063B30`, at 0x10063B30 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 204 bytes at
 *            0x00219A70 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x00896A28.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_219A70.cpp
 *     disc: match: 204 bytes at 0x219A70, and its TOC entries at 0x896A28
 *
 * What the code does
 * ------------------
 * It calls `sub_2265E0` and `sub_1E0DE8` and `sub_13140` and `sub_10750`
 * and `sub_11EA0` and `sub_1E3F30` and writes three fields. It tests
 * `r5 != 0`: when it holds, it writes one field.
 *
 * The extent
 * ----------
 * A frame and six calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads three entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lfs f1,0x6AF8(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes three four-byte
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
 * * The arguments of `sub_11EA0`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r9` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_219A70_s0`, `struct sub_219A70_s1`,
 *   `struct sub_219A70_s2`, `struct sub_219A70_s3`,
 *   `struct sub_219A70_s4`, `struct sub_219A70_s5`,
 *   `struct sub_219A70_s6` stand for what a pointer points to: only the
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
 * * The name.  `sub_219A70` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_219A70_s0;
struct sub_219A70_s1;
struct sub_219A70_s2;
struct sub_219A70_s3;
struct sub_219A70_s4;
struct sub_219A70_s5;
struct sub_219A70_s6;
struct sub_219A70_s0 {
    char pad_0[0x40];
    struct sub_219A70_s2 *f_40;
};
struct sub_219A70_s1 {
    unsigned char f_0;
};
struct sub_219A70_s2 {
    char pad_0[0x85];
    unsigned char f_85;
};
struct sub_219A70_s3 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_219A70_s4 {
    char pad_0[0x54];
    struct sub_219A70_s3 *f_54;
};
struct sub_219A70_s5 {
    char pad_0[0x14];
    struct sub_219A70_s4 *f_14;
    char pad_18[0x1758];
    unsigned char f_1770;
};
struct sub_219A70_s6 {
    char pad_0[0x14];
    struct sub_219A70_s5 *f_14;
    char pad_18[0x2D];
    unsigned char f_45;
};

extern "C" {
extern struct sub_219A70_s1 g_10063B30[];
extern void sub_10750(void *, unsigned int, float, float);
extern void sub_11EA0(void *);
extern void sub_13140(void *);
extern char *sub_1E0DE8(void *);
extern char *sub_1E3F30(void *);
extern void sub_2265E0(void *);
}

extern "C" void sub_219A70(struct sub_219A70_s6 *p0)
{
    sub_2265E0(p0);
    (p0->f_14)->f_1770 = 0;
    p0->f_45 = 1;
    char *r1 = sub_1E0DE8(p0->f_14);
    sub_13140(((r1 + 0x10000) + 0x7F2C));
    sub_10750((p0->f_14)->f_14, (((p0->f_14)->f_14)->f_54)->f_40, 0.0f, 1.0f);
    g_10063B30->f_0 = 0;
    char *q0 = (char *)p0->f_14 + 0x1E00;
    sub_11EA0(q0);
    struct sub_219A70_s0 *r5 = (struct sub_219A70_s0 *)(sub_1E3F30(p0->f_14));
    if (r5 != 0) {
        (r5->f_40)->f_85 = 0;
    }
}
