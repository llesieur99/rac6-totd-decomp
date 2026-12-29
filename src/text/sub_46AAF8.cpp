/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls `sub_466500`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_46AAF8`
 * Address  : 0x0046AAF8
 * Extent   : 0x0046AAF8 .. 0x0046AB2C (52 bytes, 13 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_466500`, at 0x00466500 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 52 bytes at
 *            0x0046AAF8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_46AAF8.cpp
 *     disc: match: 52 bytes at 0x46AAF8
 *
 * What the code does
 * ------------------
 * It calls `sub_466500` and passes it three arguments: the 32-bit field
 * at 0x30 of its first argument; the byte at 0x11 of the object pointed
 * to by the pointer at 0x2C of its first argument; and the 32-bit field
 * at 0xC of the object pointed to by the pointer at 0x2C of its first
 * argument. It returns the result of the first call.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callee is placed at the address the disc's own `bl` names, and the link
 * step applies the SDK's call rule.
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
 * * The arguments of `sub_466500`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_46AAF8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" {
extern unsigned long long sub_466500(unsigned int,
                                     unsigned char,
                                     unsigned int);
}

extern "C" unsigned long long sub_46AAF8(char *p0)
{
    char *v0 = *(char *const *)(p0 + 0x2C);
    unsigned long long r0 =
        sub_466500(*(const unsigned int *)(p0 + 0x30),
                   *(const unsigned char *)(v0 + 0x11),
                   *(const unsigned int *)(v0 + 0xC));
    return r0;
}
