/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An accessor: it returns the address of a global.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_62B958`
 * Address  : 0x0062B958
 * Extent   : 0x0062B958 .. 0x0062B960 (8 bytes, 2 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A9480 (disc), the TOC entry it reads
 * Global   : `g_10721C00`, at 0x10721C00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 8 bytes at
 *            0x0062B958 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A9480.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entry
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so is the entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_62B958.cpp
 *     disc: match: 8 bytes at 0x62B958, and its TOC entries at 0x8A9480
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor, and so is the function that
 * begins right after the return: the extent is bounded on both sides.
 *
 * The TOC
 * -------
 * The function reads the TOC: `lwz r3, -0x69DC(r2)` at the start, with a
 * displacement of -0x69DC from r2.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  The compiler writes one
 * four-byte entry (`.tc32`) for the file, the link puts it at the slot,
 * and the SDK's linker computes the displacement from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entry are compared too: the entry is the address of the global, placed
 * at its disc address by the link, and the disc's entry holds the same
 * address.
 *
 * What the code does
 * ------------------
 * It returns the address of the global at 0x10721C00, in the writable
 * data segment; the TOC holds that address, at 0x8A9480.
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
 * * The types.  The global's type is not known: it is reached as
 *   bytes, and no structure is invented for it.  The result is a
 *   pointer; `char *` is written, and any pointer gives the same bytes.
 * * The global's name.  `g_10721C00` is an alias: its address on the disc.
 * * The level.  `-O1` gives the same bytes: a leaf this small does not
 *   show the level of its file.  `-O2` is written, the level of most of
 *   the accepted bodies.
 * * The name.  `sub_62B958` is an alias: it says the place on the disc, the
 *   target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" {
extern char g_10721C00[];
}

extern "C" char *sub_62B958(void)
{
    return g_10721C00;
}
