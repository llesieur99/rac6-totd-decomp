/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0038DCF8
 * Extent   : 0x0038DCF8 .. 0x0038DD78 (128 bytes, 32 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_252938`, at 0x00252938 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 128 bytes at
 *            0x0038DCF8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_38DCF8.c
 *     disc: match: 128 bytes at 0x38DCF8
 *
 * What the code does
 * ------------------
 * It calls `sub_252938` and passes it three arguments: a value computed
 * from the address 0x10000 bytes into its first argument; 0; and 0x80. It
 * then calls `sub_252938` and passes it three arguments: a value computed
 * from the address 0x10000 bytes into its first argument; 0; and 0x100.
 * It writes a value computed from the address 0x10000 bytes into its
 * first argument into the 32-bit field at -0x7E80 of an object; it writes
 * a value computed from the address 0x10000 bytes into its first argument
 * into the 32-bit field at -0x7E7C of an object.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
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
 * * The result of `sub_252938`, which the code ignores.  The routine
 *   returns a value: it calls nothing, works on a copy of its first
 *   argument and leaves the argument itself in `r3` (docs/COMPILER.md, an
 *   ignored result); the type of the value is not known.
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops, but
 *   where the program shows that the routine returns one.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_38DCF8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern char *sub_252938(char *, int, int);

void sub_38DCF8(char *p0)
{
    sub_252938(((p0 + 0x10000) - 0x7F00), 0, 0x80);
    sub_252938(((p0 + 0x10000) - 0x8000), 0, 0x100);
    *(unsigned int *)((p0 + 0x10000) - 0x7E80) = ((p0 + 0x10000) - 0x7F00);
    *(unsigned int *)((p0 + 0x10000) - 0x7E7C) = ((p0 + 0x10000) - 0x7EC0);
}
