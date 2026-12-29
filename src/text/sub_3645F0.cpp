/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter: it writes four fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_3645F0`
 * Address  : 0x003645F0
 * Extent   : 0x003645F0 .. 0x00364604 (20 bytes, 5 instructions)
 * Package  : NPUA80965 v01.00, at 0x0038F384 .. 0x0038F398
 *            (the second build; the same source matches there too)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on both builds**.  The 20 bytes at 0x003645F0
 *            on the disc and at 0x0038F384 in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of each build:
 *
 *     python tools/verify_bodies.py --tsv gate.tsv sub_3645F0.cpp
 *     disc: match: 20 bytes at 0x3645F0
 *     package: match: 20 bytes at 0x38F384
 *
 * What the code does
 * ------------------
 * It writes its second floating point argument into the float field at
 * 0x34 of the object its first argument points to; it writes its third
 * floating point argument into the float field at 0x38 of the object its
 * first argument points to; it writes its fourth floating point argument
 * into the float field at 0x3C of the object its first argument points
 * to; it writes its first floating point argument into the float field at
 * 0x58 of the object its first argument points to.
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
 * * The name.  `sub_3645F0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" void sub_3645F0(char *p0, float f0, float f1, float f2, float f3)
{
    *(float *)(p0 + 0x58) = f0;
    *(float *)(p0 + 0x34) = f1;
    *(float *)(p0 + 0x38) = f2;
    *(float *)(p0 + 0x3C) = f3;
}
