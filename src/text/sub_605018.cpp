/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter: it writes one field.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_605018`
 * Address  : 0x00605018
 * Extent   : 0x00605018 .. 0x00605024 (12 bytes, 3 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A8F80 (disc), the TOC entry it reads
 * Function : `sub_5FBD18`, at 0x005FBD18 (disc), its descriptor at 0x0087A938
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 12 bytes at
 *            0x00605018 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A8F80.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entry
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so is the entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_605018.cpp
 *     disc: match: 12 bytes at 0x605018, and its TOC entries at 0x8A8F80
 *
 * What the code does
 * ------------------
 * It writes the address of the function `sub_5FBD18` into the 32-bit
 * field at 0x194 of the object its first argument points to.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends at the return,
 * and every byte of it is compared.
 *
 * The TOC ------- The function reads one entry of the TOC, the first time
 * with `lwz r0,-0x6EDC(r2)`.  The base is the module descriptor's for
 * this function - one of the disc's three - and the gate checks it; the
 * slot is the base plus the displacement.  The compiler writes one
 * four-byte entry (`.tc32`) for the file, the link lays it from the slot,
 * and the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entry are compared too: an entry that holds the address of a function
 * holds its descriptor's - the function's name - and the link places the
 * name at the descriptor the disc has for it, the `Function` line; the
 * gate checks that this descriptor's first word is the function's code
 * and its second a TOC base.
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
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The function whose address the code takes.  Its type is not known:
 *   `void (void)` is written, and the address of a function is the same
 *   whatever its type.
 * * The name.  `sub_605018` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" {
extern void sub_5FBD18(void);
}

extern "C" void sub_605018(char *p0)
{
    *(unsigned int *)(p0 + 0x194) = (unsigned int)sub_5FBD18;
}
