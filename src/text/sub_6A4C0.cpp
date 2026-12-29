/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls a function through a pointer.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_6A4C0`
 * Address  : 0x0006A4C0
 * Extent   : 0x0006A4C0 .. 0x0006A528 (104 bytes, 26 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 104 bytes at
 *            0x0006A4C0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6A4C0.cpp
 *     disc: match: 104 bytes at 0x6A4C0
 *
 * What the code does
 * ------------------
 * It copies the float field at 0x0 of the member 0x1380 bytes into the
 * object pointed to by the pointer at 0x213C of its second argument to
 * the float field at 0x78 of the object its first argument points to; it
 * copies the float field at 0x4 of the member 0x1380 bytes into the
 * object pointed to by the pointer at 0x213C of its second argument to
 * the float field at 0x7C of the object its first argument points to. It
 * calls the function whose pointer is the 32-bit field at 0x40 of the
 * object pointed to by the pointer at 0x0 of its first argument, and
 * passes it two arguments: its first argument and its second argument.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  A call
 * through a pointer owes nothing to the link step: the pointer is the
 * address of the function's descriptor, `bctrl` jumps to the address in
 * its first word with its second in `r2`, the callee's TOC, and the
 * caller's TOC waits in its save slot at `0x28(r1)`, where the compiler
 * stores it before the call and loads it back after (docs/ABI.md).
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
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
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_6A4C0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" void sub_6A4C0(char *p0, char *p1)
{
    char *q0 = (*(char *const *)(p1 + 0x213C)) + 0x1380;
    *(float *)(p0 + 0x78) = *(const float *)q0;
    *(float *)(p0 + 0x7C) = *(const float *)(q0 + 0x4);
    ((void (*)(void *, void *))*(char *const *)((*(char *const *)p0)
            + 0x40))(p0, p1);
}
