/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls `sub_4F4490`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_3CCF10`
 * Address  : 0x003CCF10
 * Extent   : 0x003CCF10 .. 0x003CCF60 (80 bytes, 20 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_4F4490`, at 0x004F4490 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A3B50 (disc), the TOC entry it reads
 * Function : `sub_3CCF60`, at 0x003CCF60 (disc), its descriptor at 0x00872598
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 80 bytes at
 *            0x003CCF10 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A3B50.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callee at
 * its retail address, its TOC entry at the slot and the TOC base at the
 * disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_3CCF10.cpp
 *     disc: match: 80 bytes at 0x3CCF10, and its TOC entries at 0x8A3B50
 *
 * What the code does
 * ------------------
 * It calls `sub_4F4490` and passes it seven arguments: 97; the address of
 * the function `sub_3CCF60`; the 32-bit field at 0x54 of the object
 * pointed to by the pointer at 0x8 of its first argument; the pointer at
 * 0x8 of its first argument, advanced by 0x30; the float field at 0x20 of
 * its first argument; 0; and 0.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callee is placed at the address the disc's own `bl` names, and the link
 * step applies the SDK's call rule.
 *
 * The TOC ------- The function reads one entry of the TOC, the first time
 * with `lwz r4,0x3C30(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds the address of a function holds
 * its descriptor's - the function's name - and the link places the name
 * at the descriptor the disc has for it, the `Function` line; the gate
 * checks that this descriptor's first word is the function's code and its
 * second a TOC base.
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
 * * The arguments of `sub_4F4490`.  The code hands it seven, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r10` is its own.
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The function whose address the code takes.  Its type is not known:
 *   `void (void)` is written, and the address of a function is the same
 *   whatever its type.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_3CCF10` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" {
extern void sub_3CCF60(void);
extern void sub_4F4490(int, void *, unsigned int, void *, float, int, int);
}

extern "C" void sub_3CCF10(char *p0)
{
    char *v0 = *(char *const *)(p0 + 0x8);
    char *q0 = v0 + 0x30;
    sub_4F4490(0x61,
               (void *)sub_3CCF60,
               *(const unsigned int *)(v0 + 0x54),
               q0,
               *(const float *)(p0 + 0x20),
               0,
               0);
}
