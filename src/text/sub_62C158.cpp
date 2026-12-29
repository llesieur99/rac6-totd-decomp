/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter: it stores a 32-bit value in a field of an object.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_62C158`
 * Address  : 0x0062C158
 * Extent   : 0x0062C158 .. 0x0062C160 (8 bytes, 2 instructions)
 * Package  : NPUA80965 v01.00, at 0x00653C00 .. 0x00653C08
 *            (the second build; the same source matches there too)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on both builds**.  The 8 bytes at 0x0062C158 on
 *            the disc and at 0x00653C00 in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of each build:
 *
 *     python tools/compare_body.py --elf work/disc/EBOOT.elf \
 *         --object work/gate/sub_62C158.disc.elf --address 0x0062C158
 *     match: 8 bytes at 0x0062C158
 *
 *     python tools/compare_body.py --elf work/eboot/EBOOT.elf \
 *         --object work/gate/sub_62C158.elf --address 0x00653C00
 *     match: 8 bytes at 0x00653C00
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no link step either.  The start is in
 * the module descriptor, and so is the function that begins right after
 * the return: the extent is bounded on both sides.
 *
 * What the code does
 * ------------------
 * It stores its 32-bit argument at offset 0x109C of the object.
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
 * * The types.  `stw` stores the low 32 bits of r4: a 32-bit integer or a
 *   pointer, of either signedness - the store does not tell.
 *   The object's layout is unknown, so the field is reached by its
 *   offset and no structure is invented for it.
 * * The level.  `-O1` gives the same bytes: a leaf this small does not
 *   show the level of its file.  `-O2` is written, the level of most of
 *   the accepted bodies.
 * * The name.  `sub_62C158` is an alias: it says the place on the disc, the
 *   target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" void sub_62C158(char *object, unsigned int value)
{
    *(unsigned int *)(object + 0x109C) = value;
}
