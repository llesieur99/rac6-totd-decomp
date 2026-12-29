/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter: it stores a constant in a 32-bit field of an object.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_494BA8`
 * Address  : 0x00494BA8
 * Extent   : 0x00494BA8 .. 0x00494BB4 (12 bytes, 3 instructions)
 * Package  : NPUA80965 v01.00, at 0x004CDB48 .. 0x004CDB54
 *            (the second build; the same source matches there too)
 * Source   : the code of its twin, `sub_747CB4.c`, renamed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on both builds**.  The 12 bytes at 0x00494BA8
 *            on the disc and at 0x004CDB48 in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of each build:
 *
 *     python tools/verify_bodies.py --tsv gate.tsv sub_494BA8.cpp
 *     disc: match: 12 bytes at 0x494BA8
 *     package: match: 12 bytes at 0x4CDB48
 *
 * The twin
 * --------
 * Its 12 bytes are those of `sub_747CB4`, accepted before
 * (`src/text/sub_747CB4.c`): the same instructions, and no call and no
 * global that would tie them to an address.  The code below is that
 * file's, with only the function's name changed, and this function's own
 * gate is the proof.
 *
 * What the code does
 * ------------------
 * It stores the constant 0 in the 32-bit field at offset 0x0 of the
 * object.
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
 * * The types.  `stw` of a constant: a 32-bit integer field.  Its
 *   signedness is not shown by the store.  The object's layout is
 *   unknown, so the field is reached by its offset and no structure is
 *   invented for it.
 * * The level.  `-O1` gives the same bytes: a leaf this small does not
 *   show the level of its file.  `-O2` is written, the level of most of
 *   the accepted bodies.
 * * The name.  `sub_494BA8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" void sub_494BA8(char *object)
{
    *(int *)(object + 0x0) = 0;
}
