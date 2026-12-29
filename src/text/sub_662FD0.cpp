/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter: it writes four fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_662FD0`
 * Address  : 0x00662FD0
 * Extent   : 0x00662FD0 .. 0x00662FF4 (36 bytes, 9 instructions)
 * Package  : NPUA80965 v01.00, at 0x0068BBAC .. 0x0068BBD0
 *            (the second build; the same source matches there too)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on both builds**.  The 36 bytes at 0x00662FD0
 *            on the disc and at 0x0068BBAC in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of each build:
 *
 *     python tools/verify_bodies.py --tsv gate.tsv sub_662FD0.cpp
 *     disc: match: 36 bytes at 0x662FD0
 *     package: match: 36 bytes at 0x68BBAC
 *
 * What the code does
 * ------------------
 * It writes the address 0x104C bytes into its first argument into the
 * 32-bit field at 0x0 of the member 0x1000 bytes into its first argument;
 * it writes its second argument into the 32-bit field at 0x4 of the
 * member 0x1000 bytes into its first argument; it writes -1 into the
 * 32-bit field at 0x44 of the member 0x1000 bytes into its first
 * argument; it writes its first floating point argument into the float
 * field at 0x48 of the member 0x1000 bytes into its first argument.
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
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_662FD0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" void sub_662FD0(char *p0, unsigned int p1, float f0)
{
    char *q0 = p0 + 0x1000;
    *(unsigned int *)(q0 + 0x44) = -1;
    *(unsigned int *)(q0 + 0x4) = p1;
    *(float *)(q0 + 0x48) = f0;
    *(unsigned int *)q0 = (unsigned int)(p0 + 0x104C);
}
