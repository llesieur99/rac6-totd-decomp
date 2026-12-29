/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls `sub_4343F8`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_435A58`
 * Address  : 0x00435A58
 * Extent   : 0x00435A58 .. 0x00435AE4 (140 bytes, 35 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_4343F8`, at 0x004343F8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A5208 (disc), the first of the two TOC entries it reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 140 bytes at
 *            0x00435A58 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008A5208.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callee at
 * its retail address, its TOC entries at the slot and the TOC base at the
 * disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_435A58.cpp
 *     disc: match: 140 bytes at 0x435A58, and its TOC entries at 0x8A5208
 *
 * What the code does
 * ------------------
 * It calls `sub_4343F8` and passes it its first argument. It writes six
 * fields, at offsets from 0x0 to 0x118 of three objects.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callee is placed at the address the disc's own `bl` names, and the link
 * step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r6,0x52E8(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes two four-byte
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
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_435A58_s0`, `struct sub_435A58_s1`,
 *   `struct sub_435A58_s2`, `struct sub_435A58_s3`,
 *   `struct sub_435A58_s4` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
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
 * * The name.  `sub_435A58` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_435A58_s0;
struct sub_435A58_s1;
struct sub_435A58_s2;
struct sub_435A58_s3;
struct sub_435A58_s4;
struct sub_435A58_s0 {
    float f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_435A58_s1 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_435A58_s2 {
    char pad_0[0x68];
    unsigned int f_68;
};
struct sub_435A58_s3 {
    char pad_0[0x54];
    struct sub_435A58_s2 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_435A58_s4 {
    char pad_0[0x14];
    struct sub_435A58_s3 *f_14;
    char pad_18[0x58];
    unsigned int f_70;
    float f_74;
};

extern "C" {
extern struct sub_435A58_s1 g_10731D00[];
extern void sub_4343F8(void *);
}

extern "C" void sub_435A58(struct sub_435A58_s4 *p0)
{
    sub_4343F8(p0);
    struct sub_435A58_s3 *v0 = p0->f_14;
    struct sub_435A58_s0 *q0 = (struct sub_435A58_s0 *)((char *)p0 + 0x48);
    struct sub_435A58_s2 *v1 = v0->f_54;
    v0->f_118 =
        (v0->f_118
                & (~((unsigned long long)(((unsigned long long)1 << v1->f_68)
                        - 1) << 1)));
    q0->f_0 = 0.0f;
    q0->f_8 = 1;
    q0->f_4 = g_10731D00->f_b4;
    p0->f_70 = 0;
    p0->f_74 = 1.0f;
}
