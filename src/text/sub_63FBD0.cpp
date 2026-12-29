/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf: it writes eight fields and returns a value.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_63FBD0`
 * Address  : 0x0063FBD0
 * Extent   : 0x0063FBD0 .. 0x0063FC28 (88 bytes, 22 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A9968 (disc), the first of the two TOC entries it reads
 * Global   : `g_10650288`, at 0x10650288 (disc)
 * Global   : `g_107228E0`, at 0x107228E0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 88 bytes at
 *            0x0063FBD0 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008A9968.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entries
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_63FBD0.cpp
 *     disc: match: 88 bytes at 0x63FBD0, and its TOC entries at 0x8A9968
 *
 * What the code does
 * ------------------
 * It writes eight fields, at offsets from 0x0 to 0x15 of three objects.
 * It returns the 32-bit field at 0x0 of the global `g_107228E0`.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends at the return,
 * and every byte of it is compared.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r11,-0x64F4(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes two four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address.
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
 *   `struct sub_63FBD0_s2`, `struct sub_63FBD0_s3` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The globals.  Their types are not known: each is reached as bytes,
 *   and no structure is invented for any.  `g_` and the address on the
 *   disc make their aliases.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_63FBD0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_63FBD0_s2;
struct sub_63FBD0_s3;
struct sub_63FBD0_s2 {
    unsigned long long f_0;
    unsigned int f_8;
    float f_c;
    char pad_10[0x4];
    unsigned char f_14;
    unsigned char f_15;
};
struct sub_63FBD0_s3 {
    unsigned int f_0;
    char *f_4;
};

extern "C" {
extern unsigned long long g_10650288;
extern struct sub_63FBD0_s2 *g_107228E0;
}

extern "C" char *sub_63FBD0(struct sub_63FBD0_s3 *p0)
{
    struct sub_63FBD0_s2 *v0 = g_107228E0;
    g_107228E0 = (struct sub_63FBD0_s2 *)v0->f_8;
    v0->f_8 = p0->f_0;
    char *v1 = p0->f_4;
    p0->f_0 = (unsigned int)v0;
    p0->f_4 = (v1 + 0x1);
    unsigned long long t0 = g_10650288;
    v0->f_14 = 0;
    v0->f_15 = 0;
    v0->f_0 = t0;
    v0->f_c = 0.0f;
    return (char *)v0;
}
