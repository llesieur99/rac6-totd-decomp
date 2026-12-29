/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls `sub_252938`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5547B8`
 * Address  : 0x005547B8
 * Extent   : 0x005547B8 .. 0x00554884 (204 bytes, 51 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_252938`, at 0x00252938 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 204 bytes at
 *            0x005547B8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5547B8.cpp
 *     disc: match: 204 bytes at 0x5547B8
 *
 * What the code does
 * ------------------
 * It writes 15 fields, at offsets from 0x0 to 0x64 of the object its
 * first argument points to. It calls `sub_252938` and passes it three
 * arguments: the 32-bit field at 0x28 of its first argument; 0; and 0x80.
 * It writes eleven fields, at offsets from 0x3C to 0x190 of the object
 * its first argument points to.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callee is placed at the address the disc's own `bl` names, and the link
 * step applies the SDK's call rule.  `sub_252938` is not a function of
 * the game but a TOC-adjusting stub the linker put between the functions:
 * the call goes through it, and the link step writes the TOC restore
 * after the call, as the disc has it (docs/ABI.md, the stub groups and
 * the import stubs).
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
 * * The arguments of `sub_252938`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r9` is its own.
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_5547B8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" {
extern void sub_252938(unsigned int, int, int);
}

extern "C" void sub_5547B8(char *p0)
{
    *(unsigned int *)p0 = 0;
    *(unsigned int *)(p0 + 0x4) = 0;
    *(unsigned int *)(p0 + 0x8) = 0;
    *(unsigned int *)(p0 + 0xC) = 0;
    *(unsigned int *)(p0 + 0x14) = 0;
    *(unsigned int *)(p0 + 0x18) = 0;
    *(unsigned int *)(p0 + 0x1C) = 0;
    *(unsigned int *)(p0 + 0x50) = 0;
    *(unsigned int *)(p0 + 0x54) = 0;
    *(unsigned int *)(p0 + 0x58) = 0;
    *(unsigned int *)(p0 + 0x60) = 0;
    *(unsigned int *)(p0 + 0x64) = 0;
    *(unsigned long long *)(p0 + 0x20) = 0;
    *(unsigned int *)(p0 + 0x2C) = -1;
    *(unsigned int *)(p0 + 0x38) = 2;
    sub_252938(*(const unsigned int *)(p0 + 0x28), 0, 0x80);
    *(unsigned long long *)(p0 + 0x78) = -1;
    *(unsigned char *)(p0 + 0x88) = 0;
    *(unsigned int *)(p0 + 0x190) = 0x78;
    *(unsigned int *)(p0 + 0x68) = 0;
    *(unsigned int *)(p0 + 0x6C) = 0;
    *(unsigned int *)(p0 + 0x70) = 0;
    *(unsigned long long *)(p0 + 0x80) = 0;
    *(unsigned int *)(p0 + 0x188) = 0;
    *(unsigned int *)(p0 + 0x18C) = 0;
    *(unsigned int *)(p0 + 0x3C) = 0;
    *(unsigned int *)(p0 + 0x40) = 0;
}
