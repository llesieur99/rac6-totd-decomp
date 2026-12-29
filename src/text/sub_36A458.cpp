/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter: it writes two fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_36A458`
 * Address  : 0x0036A458
 * Extent   : 0x0036A458 .. 0x0036A47C (36 bytes, 9 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A1C24 (disc), the TOC entry it reads
 * Global   : `g_10330740`, at 0x10330740 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 36 bytes at
 *            0x0036A458 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A1C24.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entry
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so is the entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_36A458.cpp
 *     disc: match: 36 bytes at 0x36A458, and its TOC entries at 0x8A1C24
 *
 * What the code does
 * ------------------
 * It writes a value computed from its second argument and the 32-bit
 * field at 0x128 of the global `g_10330740` into the 32-bit field at
 * 0x128 of the global `g_10330740`; it writes a value computed from its
 * second argument and the 32-bit field at 0x420 of the object pointed to
 * by the pointer at 0x30 of its first argument into the 32-bit field at
 * 0x420 of the object pointed to by the pointer at 0x30 of its first
 * argument.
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
 * `lwz r11,0x1D04(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds the address of a global is
 * relocated to the global, which the link places at its disc address.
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
 *   `struct sub_36A458_s0`, `struct sub_36A458_s1`,
 *   `struct sub_36A458_s2` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_36A458` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_36A458_s0;
struct sub_36A458_s1;
struct sub_36A458_s2;
struct sub_36A458_s0 {
    char pad_0[0x128];
    unsigned int f_128;
};
struct sub_36A458_s1 {
    char pad_0[0x420];
    unsigned int f_420;
};
struct sub_36A458_s2 {
    char pad_0[0x30];
    struct sub_36A458_s1 *f_30;
};

extern "C" {
extern struct sub_36A458_s0 g_10330740[];
}

extern "C" void sub_36A458(struct sub_36A458_s2 *p0, int p1)
{
    unsigned int t0 = p1;
    t0 += g_10330740->f_128;
    g_10330740->f_128 = t0;
    struct sub_36A458_s1 *v0 = p0->f_30;
    v0->f_420 = (p1 + v0->f_420);
}
