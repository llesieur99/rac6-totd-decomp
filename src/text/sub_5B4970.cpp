/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Returns a constant: a float the TOC holds.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5B4970`
 * Address  : 0x005B4970
 * Extent   : 0x005B4970 .. 0x005B4978 (8 bytes, 2 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A817C (disc), the TOC entry it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 8 bytes at
 *            0x005B4970 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A817C.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entry
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so is the entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5B4970.cpp
 *     disc: match: 8 bytes at 0x5B4970, and its TOC entries at 0x8A817C
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor, and so is the function that
 * begins right after the return: the extent is bounded on both sides.
 *
 * The TOC
 * -------
 * The function reads the TOC: `lfs f1, -0x7CE0(r2)` at the start, with a
 * displacement of -0x7CE0 from r2.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  The compiler writes one
 * four-byte entry (`.tc32`) for the file, the link puts it at the slot,
 * and the SDK's linker computes the displacement from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entry are compared too: the entry is the constant itself, 0x473B8000,
 * so the literal of the source is checked bit for bit.
 *
 * What the code does
 * ------------------
 * It returns the floating point constant 4.8e+04, which the TOC holds at
 * 0x8A817C.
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
 * * The type.  `lfs` loads a single-precision float into f1, the
 *   register of a floating point result.  A `double` function that
 *   returns a constant a float holds exactly gives the same bytes - the
 *   compiler then keeps the constant as a float - so the code does not
 *   tell which; `float` is written.
 * * The level.  `-O1` gives the same bytes: a leaf this small does not
 *   show the level of its file.  `-O2` is written, the level of most of
 *   the accepted bodies.
 * * The name.  `sub_5B4970` is an alias: it says the place on the disc, the
 *   target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" float sub_5B4970(void)
{
    return 4.8e+04f;
}
