/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with no tests: it writes 15 fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_7C248`
 * Address  : 0x0007C248
 * Extent   : 0x0007C248 .. 0x0007C2CC (132 bytes, 33 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x0088B138 (disc), the first of the two TOC entries it reads
 * Global   : `g_1064FB00`, at 0x1064FB00 (disc)
 * Global   : `g_1065A480`, at 0x1065A480 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 132 bytes at
 *            0x0007C248 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x0088B138.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entries
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7C248.cpp
 *     disc: match: 132 bytes at 0x7C248, and its TOC entries at 0x88B138
 *
 * What the code does
 * ------------------
 * It writes 15 fields.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends with the last of
 * its blocks, after the code of every test, and every byte of it is
 * compared.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r5,-0x4E00(r2)`.  The base is the module descriptor's for this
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
 *   `struct sub_7C248_s0`, `struct sub_7C248_s1`, `struct sub_7C248_s2`
 *   stand for what a pointer points to: only the fields the code reaches
 *   are written, at their offsets, named by them, with padding between
 *   them; the rest of the layout is unknown.  The code reaches the fields
 *   through the structure because the compiler then keeps each field's
 *   offset in the load or store that uses it, as the disc does; a byte
 *   pointer plus an offset makes it compute the address apart when the
 *   code reaches the same field twice.
 * * The globals.  Their types are not known: a global the code reaches by
 *   fields is declared as an array of the structure the code reaches,
 *   which places its first field at the global's address; `g_` and the
 *   address on the disc make their aliases.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_7C248` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_7C248_s0;
struct sub_7C248_s1;
struct sub_7C248_s2;
struct sub_7C248_s0 {
    char pad_0[0x74];
    float f_74;
};
struct sub_7C248_s1 {
    char pad_0[0x30];
    float f_30;
    float f_34;
    float f_38;
    char pad_3c[0x8];
    unsigned int f_44;
    char pad_48[0x8];
    float f_50;
    float f_54;
    float f_58;
    char pad_5c[0xF];
    unsigned char f_6b;
    char pad_6c[0x4];
    float f_70;
    float f_74;
    float f_78;
    float f_7c;
    float f_80;
    unsigned int f_84;
};
struct sub_7C248_s2 {
    char pad_0[0x84];
    float f_84;
    unsigned int f_88;
    unsigned char f_8c;
    char pad_8d[0x3];
    float f_90;
    float f_94;
    float f_98;
    unsigned int f_9c;
    float f_a0;
    float f_a4;
    float f_a8;
    float f_ac;
    float f_b0;
    float f_b4;
    float f_b8;
    float f_bc;
};

extern "C" {
extern struct sub_7C248_s0 g_1064FB00[];
extern struct sub_7C248_s1 g_1065A480[];
}

extern "C" void sub_7C248(struct sub_7C248_s2 *p0)
{
    p0->f_84 = g_1064FB00->f_74;
    p0->f_88 = g_1065A480->f_44;
    p0->f_8c = g_1065A480->f_6b;
    p0->f_90 = g_1065A480->f_70;
    p0->f_94 = g_1065A480->f_74;
    p0->f_98 = g_1065A480->f_80;
    p0->f_9c = g_1065A480->f_84;
    p0->f_a0 = g_1065A480->f_78;
    p0->f_a4 = g_1065A480->f_7c;
    p0->f_a8 = g_1065A480->f_50;
    p0->f_ac = g_1065A480->f_54;
    p0->f_b0 = g_1065A480->f_58;
    p0->f_b4 = g_1065A480->f_30;
    p0->f_b8 = g_1065A480->f_34;
    p0->f_bc = g_1065A480->f_38;
}
