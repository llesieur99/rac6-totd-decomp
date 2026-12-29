/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An initialiser: it writes 22 fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_48D6C8`
 * Address  : 0x0048D6C8
 * Extent   : 0x0048D6C8 .. 0x0048D73C (116 bytes, 29 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A6A8C (disc), the TOC entry it reads
 * Strings  : 0x10027650 (disc), the file's string literals
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 116 bytes at
 *            0x0048D6C8 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008A6A8C and the linked strings are
 *            the disc's bytes at 0x10027650.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entry
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so is the entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_48D6C8.cpp
 *     disc: match: 116 bytes at 0x48D6C8, and its TOC entries at 0x8A6A8C,
 *       and its strings at 0x10027650
 *
 * What the code does
 * ------------------
 * It writes 22 fields, at offsets from 0x0 to 0x3C of the object its
 * first argument points to.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends at the return,
 * and every byte of it is compared.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r8,0x6B6C(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds the address of a string is
 * relocated to the literal of the source, which the compiler writes with
 * the file's other strings, each on eight bytes, in the order of their
 * first use; the link places them at 0x10027650, the `Strings` line, and
 * the gate compares their bytes with the disc's.
 *
 * What is still a hypothesis
 * --------------------------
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
 *   `struct sub_48D6C8_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_48D6C8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_48D6C8_s0;
struct sub_48D6C8_s0 {
    unsigned short f_0;
    unsigned short f_2;
    unsigned short f_4;
    unsigned short f_6;
    unsigned int f_8;
    unsigned int f_c;
    float f_10;
    float f_14;
    float f_18;
    unsigned int f_1c;
    unsigned int f_20;
    unsigned int f_24;
    unsigned int f_28;
    unsigned int f_2c;
    unsigned short f_30;
    unsigned short f_32;
    unsigned short f_34;
    unsigned short f_36;
    unsigned short f_38;
    unsigned char f_3a;
    unsigned char f_3b;
    unsigned int f_3c;
};


extern "C" void sub_48D6C8(struct sub_48D6C8_s0 *p0, unsigned int p1, int p2)
{
    p0->f_0 = 0;
    p0->f_2 = 0x18;
    p0->f_4 = p2;
    p0->f_6 = 0;
    p0->f_8 = (unsigned int)("user pose clip");
    p0->f_c = 0;
    p0->f_10 = 0.0f;
    p0->f_14 = 0.0f;
    p0->f_18 = 0.0f;
    p0->f_1c = 0;
    p0->f_20 = 0;
    p0->f_24 = p1;
    p0->f_28 = 0;
    p0->f_2c = 0;
    p0->f_30 = 0;
    p0->f_32 = (p2 << 6);
    p0->f_34 = 0;
    p0->f_36 = 0;
    p0->f_38 = 0;
    p0->f_3a = 0;
    p0->f_3b = 0;
    p0->f_3c = 0;
}
