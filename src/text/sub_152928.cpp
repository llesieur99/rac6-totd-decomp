/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter: it writes one field.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_152928`
 * Address  : 0x00152928
 * Extent   : 0x00152928 .. 0x0015293C (20 bytes, 5 instructions)
 * Package  : NPUA80965 v01.00, at 0x0015FA7C .. 0x0015FA90
 *            (the second build; the same source matches there too)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on both builds**.  The 20 bytes at 0x00152928
 *            on the disc and at 0x0015FA7C in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of each build:
 *
 *     python tools/verify_bodies.py --tsv gate.tsv sub_152928.cpp
 *     disc: match: 20 bytes at 0x152928
 *     package: match: 20 bytes at 0x15FA7C
 *
 * What the code does
 * ------------------
 * It sets the bits 0x10 of the 32-bit field at 0xB4 of the object pointed
 * to by the pointer at 0x10 of its first argument.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no link step either.  The start is in
 * the module descriptor; the extent ends at the return, and every byte of
 * it is compared.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the leaf's values sit
 *   in the registers the renaming pass gives them, and the same source
 *   without the flag fails (docs/COMPILER.md, the link register).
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
 * * The types.  The widths of the loads and stores are the code's.  A
 *   structure is written only to reach the field: a compound assignment
 *   through a cast computes the address first (`addi`, `clrldi`), and a
 *   member access gives the retail form; its padding is the offset, not a
 *   known layout.
 * * The name.  `sub_152928` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct inner {
    char pad[180];
    unsigned int flags;
};

struct outer {
    char pad[16];
    struct inner *inner;
};

extern "C" void sub_152928(const struct outer *object)
{
    object->inner->flags |= 0x10;
}
