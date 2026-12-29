/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An initialiser: it writes 13 fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_664910`
 * Address  : 0x00664910
 * Extent   : 0x00664910 .. 0x0066494C (60 bytes, 15 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 60 bytes at
 *            0x00664910 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_664910.cpp
 *     disc: match: 60 bytes at 0x664910
 *
 * What the code does
 * ------------------
 * It writes 13 fields, at offsets from 0x180 to 0x1B0 of the object its
 * first argument points to.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no link step either.  The start is in
 * the module descriptor; the extent ends at the return, and every byte of
 * it is compared.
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
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_664910` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" void sub_664910(char *p0)
{
    *(unsigned int *)(p0 + 0x180) = 0;
    *(unsigned int *)(p0 + 0x184) = 0;
    *(unsigned int *)(p0 + 0x188) = 0;
    *(unsigned int *)(p0 + 0x18C) = 0;
    *(unsigned int *)(p0 + 0x190) = 0;
    *(unsigned int *)(p0 + 0x194) = 0;
    *(unsigned int *)(p0 + 0x198) = 0;
    *(unsigned int *)(p0 + 0x19C) = 0;
    *(unsigned int *)(p0 + 0x1A0) = 0;
    *(unsigned int *)(p0 + 0x1A4) = 0;
    *(unsigned int *)(p0 + 0x1A8) = 0;
    *(unsigned int *)(p0 + 0x1AC) = 0;
    *(unsigned int *)(p0 + 0x1B0) = 0;
}
