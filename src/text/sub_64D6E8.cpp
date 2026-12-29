/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An accessor: it returns a 32-bit field of an object.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_64D6E8`
 * Address  : 0x0064D6E8
 * Extent   : 0x0064D6E8 .. 0x0064D6F0 (8 bytes, 2 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            places it at 0x6749D0 by its repeated bytes, in address
 *            order; the package is not run for this source, and a match
 *            there is not claimed
 * Source   : the sibling project's `load_u32_4c65bc.c` (844f53d), renamed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 8 bytes at
 *            0x0064D6E8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_64D6E8.cpp
 *     disc: match: 8 bytes at 0x64D6E8
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no link step either.  The start is in
 * the module descriptor, and so is the function that begins right after
 * the return: the extent is bounded on both sides.
 *
 * The provenance
 * --------------
 * The code below is the body of `src/text/load_u32_4c65bc.c` of the
 * sibling project rac8-act-decomp (Ratchet & Clank Future: A Crack in
 * Time), at its commit 844f53d, under the same licence, GPL-3.0; only the
 * names are changed - the function's, and the callee's, to this target's
 * aliases.  The sibling proved it with the compiler of its own game (SDK
 * 2.7.0); compiled here with this target's compiler, it gives this
 * function's bytes, and this target's gate is the proof. 4 other files of
 * the sibling give the same bytes; the first in name order is taken.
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
 * * The form and the types.  They are the sibling project's: the bytes
 *   show how the arguments are used, not what they are, and several
 *   forms give the same bytes.
 * * The level.  `-O1` gives the same bytes: a function this small does not
 *   show the level of its file.  `-O2` is written, the level of most of
 *   the accepted bodies.
 * * The name.  `sub_64D6E8` is an alias: it says the place on the disc, the
 *   target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" unsigned int sub_64D6E8(void *p)
{
    return *(unsigned int *)((char *)p + 4);
}
