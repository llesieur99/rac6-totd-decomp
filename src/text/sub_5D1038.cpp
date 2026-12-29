/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5D1038`
 * Address  : 0x005D1038
 * Extent   : 0x005D1038 .. 0x005D1078 (64 bytes, 16 instructions)
 * Package  : NPUA80965 v01.00, at 0x005F8FF4 .. 0x005F9034
 *            (the second build; the same source matches there too)
 * Callee   : `sub_5D1EB0`, at 0x005D1EB0 (disc) and 0x005FA310 (package)
 * Callee   : `sub_5D1F70`, at 0x005D1F70 (disc) and 0x005FA3B4 (package)
 * Callee   : `sub_60B440`, at 0x0060B440 (disc) and 0x00631398 (package)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on both builds**.  The 64 bytes at 0x005D1038
 *            on the disc and at 0x005F8FF4 in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of each
 * build:
 *
 *     python tools/verify_bodies.py --tsv gate.tsv sub_5D1038.cpp
 *     disc: match: 64 bytes at 0x5D1038
 *     package: match: 64 bytes at 0x5F8FF4
 *
 * What the code does
 * ------------------
 * It calls `sub_60B440` and passes it nothing. It then calls `sub_5D1F70`
 * and passes it 0. It then calls `sub_5D1EB0` and passes it 0. It returns
 * 1.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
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
 * * The name.  `sub_5D1038` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" {
extern void sub_5D1EB0(int);
extern void sub_5D1F70(int);
extern void sub_60B440(void);
}

extern "C" int sub_5D1038(void)
{
    sub_60B440();
    sub_5D1F70(0);
    sub_5D1EB0(0);
    return 1;
}
