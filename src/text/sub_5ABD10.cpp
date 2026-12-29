/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5ABD10`
 * Address  : 0x005ABD10
 * Extent   : 0x005ABD10 .. 0x005ABD4C (60 bytes, 15 instructions)
 * Package  : NPUA80965 v01.00, at 0x005D5558 .. 0x005D5594
 *            (the second build; the same source matches there too)
 * Callee   : `sub_5AACC8`, at 0x005AACC8 (disc) and 0x005D43D4 (package)
 * Callee   : `sub_5ABA60`, at 0x005ABA60 (disc) and 0x005D5384 (package)
 * Callee   : `sub_5ABC18`, at 0x005ABC18 (disc) and 0x005D54D0 (package)
 * Callee   : `sub_5AC600`, at 0x005AC600 (disc) and 0x005D6108 (package)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on both builds**.  The 60 bytes at 0x005ABD10
 *            on the disc and at 0x005D5558 in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of each
 * build:
 *
 *     python tools/verify_bodies.py --tsv gate.tsv sub_5ABD10.cpp
 *     disc: match: 60 bytes at 0x5ABD10
 *     package: match: 60 bytes at 0x5D5558
 *
 * What the code does
 * ------------------
 * It calls `sub_5AACC8`, `sub_5AC600`, `sub_5ABA60` and `sub_5ABC18` in
 * turn, with no argument.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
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
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_5ABD10` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" {
extern void sub_5AACC8(void);
extern void sub_5ABA60(void);
extern void sub_5ABC18(void);
extern void sub_5AC600(void);
}

extern "C" void sub_5ABD10(void)
{
    sub_5AACC8();
    sub_5AC600();
    sub_5ABA60();
    sub_5ABC18();
}
