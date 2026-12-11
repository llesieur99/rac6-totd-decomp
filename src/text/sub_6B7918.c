/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls `sub_758774`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006B7918
 * Extent   : 0x006B7918 .. 0x006B7A50 (312 bytes, 78 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_758774`, at 0x00758774 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AA73C (disc), the first of the 15 TOC entries it reads
 * Global   : `g_10731E40`, at 0x10731E40 (disc)
 * Strings  : 0x1002C450 (disc), the file's string literals
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 312 bytes at
 *            0x006B7918 are reproduced, the linked TOC entries hold what
 *            the disc's hold at 0x008AA73C and the linked strings are the
 *            disc's bytes at 0x1002C450.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callee at
 * its retail address, its TOC entries at the slot and the TOC base at the
 * disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6B7918.c
 *     disc: match: 312 bytes at 0x6B7918, and its TOC entries at 0x8AA73C,
 *       and its strings at 0x1002C450
 *
 * What the code does
 * ------------------
 * It tests `p0 == 1 && p1 == 0xFFFF`: when it holds, it calls
 * `sub_758774` and writes 14 fields.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.
 *
 * The TOC
 * -------
 * The function reads 15 entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r3,-0x5720(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes 15 four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address;
 * an entry that holds the address of a string is relocated to the literal
 * of the source, which the compiler writes with the file's other strings,
 * each on eight bytes, in the order of their first use; the link places
 * them at 0x1002C450, the `Strings` line, and the gate compares their
 * bytes with the disc's.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_6B7918_s0` stands for what a pointer points to: only the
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
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_6B7918` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_6B7918_s0;
struct sub_6B7918_s0 {
    unsigned int f_0;
    unsigned int f_4;
    unsigned int f_8;
    unsigned int f_c;
    unsigned int f_10;
    unsigned int f_14;
    unsigned int f_18;
    unsigned int f_1c;
    unsigned int f_20;
    unsigned int f_24;
    unsigned int f_28;
    unsigned int f_2c;
    unsigned int f_30;
    unsigned int f_34;
};

extern struct sub_6B7918_s0 g_10731E40[];
extern unsigned int sub_758774(char *);

void sub_6B7918(int p0, int p1)
{
    if (p0 == 1 && p1 == 0xFFFF) {
        unsigned int r0 = sub_758774("localization_tag");
        g_10731E40->f_0 = r0;
        unsigned int r1 = sub_758774("image_enumeration");
        g_10731E40->f_4 = r1;
        unsigned int r2 = sub_758774("image_has_transparency");
        g_10731E40->f_8 = r2;
        unsigned int r3 = sub_758774("render_sort_key");
        g_10731E40->f_c = r3;
        unsigned int r4 = sub_758774("model_enumeration");
        g_10731E40->f_10 = r4;
        unsigned int r5 = sub_758774("allow_text_on_element");
        g_10731E40->f_14 = r5;
        unsigned int r6 = sub_758774("element_text_okay");
        g_10731E40->f_18 = r6;
        unsigned int r7 = sub_758774("font_type");
        g_10731E40->f_1c = r7;
        unsigned int r8 = sub_758774("bytecode_enumeration");
        g_10731E40->f_20 = r8;
        unsigned int r9 = sub_758774("movie_index");
        g_10731E40->f_24 = r9;
        unsigned int r10 = sub_758774("maskStart");
        g_10731E40->f_28 = r10;
        unsigned int r11 = sub_758774("maskStop");
        g_10731E40->f_2c = r11;
        unsigned int r12 = sub_758774("mirrorText");
        g_10731E40->f_30 = r12;
        unsigned int r13 = sub_758774("bgTexture");
        g_10731E40->f_34 = r13;
    }
}
