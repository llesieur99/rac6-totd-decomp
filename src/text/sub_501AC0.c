/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An accessor with one test: it returns a value it reads or computes.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00501AC0
 * Extent   : 0x00501AC0 .. 0x00501B20 (96 bytes, 24 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A73B8 (disc), the TOC entry it reads
 * Global   : `g_1064F430`, at 0x1064F430 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -mno-sum-in-toc
 * Result   : **byte-exact on the disc**, the target.  The 96 bytes at
 *            0x00501AC0 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A73B8.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entry
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so is the entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_501AC0.c
 *     disc: match: 96 bytes at 0x501AC0, and its TOC entries at 0x8A73B8
 *
 * What the code does
 * ------------------
 * It tests a condition: when it holds, it returns `1`; otherwise it
 * returns `0`. It returns an `int`.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends with the last of
 * its blocks, after the code of every test, and every byte of it is
 * compared.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r11,0x7498(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds the address of a global is
 * relocated to the global, which the link places at its disc address.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the leaf's values sit
 *   in the registers the renaming pass gives them, and the same source
 *   without the flag fails (docs/COMPILER.md, the link register).
 * * The language.  The file is in C, though the game's own files are C++
 *   where this function lies: the same statements in C++ give other
 *   bytes, and no C++ form that gives the disc's is known
 *   (docs/COMPILER.md, the language of the game's files).
 * * The TOC. With `-mno-sum-in-toc`, the entry contains the global's base
 *   and the code adds its offset. The source fails the gate without this
 *   option.
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The tests in one value.  `c0` holds both conditions as one `_Bool`,
 *   which the compiler lays out as the disc does: the side that returns
 *   falls through with a copy of the epilogue of its own.  It lays out a
 *   C++ `if (a && f(a))` so too, and C's `&&` in the `if`, or the tests
 *   as two `if`s, otherwise (docs/COMPILER.md, a test and a call as one
 *   truth value).
 * * The checks in one value.  `c0` holds the failures of the tests as one
 *   `_Bool`, and the code they fail into comes once, at the end, after a
 *   `goto`: the compiler then lays out the failure after the first test
 *   and each later test away from it, as the disc does.  Generated
 *   bindings check their arguments so - in C++,
 *   `if (!a || !b) goto error;`, whose condition is a `bool` -; two
 *   `if`s, or C's `||` in the `if`, put the failure out of the way
 *   (docs/COMPILER.md, checks that fail into one block).
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
 * * The name.  `sub_501AC0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern char g_1064F430[];

int sub_501AC0(int p0)
{
    _Bool c0 =
        !(p0 != (g_1064F430 + 0x21C) && p0 != (g_1064F430 + 0x23C)
                && p0 != (g_1064F430 + 0x25C) && p0 != (g_1064F430 + 0x27C))
                || p0 == (g_1064F430 + 0x29C);
    if (c0)
        goto e0;
    {
        return 0;
    }
e0:
    return 1;
}
