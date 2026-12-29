/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An empty function: it returns at once.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_54F160`
 * Address  : 0x0054F160
 * Extent   : 0x0054F160 .. 0x0054F164 (4 bytes, 1 instruction)
 * Package  : NPUA80965 v01.00, at 0x0058025C .. 0x00580260
 *            (the second build; the same source matches there too)
 * Source   : the code of its twin, `sub_429624.cpp`, renamed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on both builds**.  The 4 bytes at 0x0054F160 on
 *            the disc and at 0x0058025C in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of each build:
 *
 *     python tools/verify_bodies.py --tsv gate.tsv sub_54F160.cpp
 *     disc: match: 4 bytes at 0x54F160
 *     package: match: 4 bytes at 0x58025C
 *
 * The twin
 * --------
 * Its 4 bytes are those of `sub_429624`, accepted before
 * (`src/text/sub_429624.cpp`): the same instruction, and no call and no
 * global that would tie them to an address.  The code below is that
 * file's, with only the function's name changed, and this function's own
 * gate is the proof.
 *
 * What the code does
 * ------------------
 * It returns at once: its one instruction is the return.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no link step either.  The start is in
 * the module descriptor; the extent ends at the return, and every byte of
 * it is compared.  The next function of the catalogue begins 4 bytes
 * later, after a `nop` of padding that the source does not produce and
 * the extent does not claim.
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
 * * The form and the types.  An empty body shows neither: `void (void)`
 *   is written, and a function that takes arguments and ignores them
 *   gives the same bytes.  Which function of the sources it is - a method
 *   with nothing to do, an empty destructor, a hook - the code does not
 *   say; 463 of the accepted bodies are this one instruction.
 * * The level.  `-O1` gives the same bytes: a function this small does
 *   not show the level of its file.  `-O2` is written, the level of most
 *   of the accepted bodies.
 * * The pairing.  A match in the package says only that the function the
 *   pairing places there is empty too; it is the pairing, by its order,
 *   that makes it this function's counterpart.
 * * The name.  `sub_54F160` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" void sub_54F160(void)
{
}
