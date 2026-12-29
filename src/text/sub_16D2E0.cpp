/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls `sub_103E0`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_16D2E0`
 * Address  : 0x0016D2E0
 * Extent   : 0x0016D2E0 .. 0x0016D32C (76 bytes, 19 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 76 bytes at
 *            0x0016D2E0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_16D2E0.cpp
 *     disc: match: 76 bytes at 0x16D2E0
 *
 * What the code does
 * ------------------
 * It copies the float field at 0x4C of its first argument to the float
 * field at 0x214 of the object pointed to by the pointer at 0x550 of the
 * object pointed to by the pointer at 0x10 of its first argument; it
 * copies the float field at 0x50 of its first argument to the float field
 * at 0x218 of the object pointed to by the pointer at 0x550 of the object
 * pointed to by the pointer at 0x10 of its first argument. It calls
 * `sub_103E0` and passes it six arguments: the address 0x20 bytes into
 * its first argument; 0; its third argument; its fourth argument; its
 * fifth argument; and its sixth argument.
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
 * * The name.  `sub_16D2E0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" {
extern void sub_103E0(void *, int, int, int, int, int);
}

extern "C" void sub_16D2E0(char *p0, int p1, int p2, int p3, int p4, int p5)
{
    char *v0 = *(char *const *)(p0 + 0x10);
    float v1 = *(const float *)(p0 + 0x50);
    float v2 = *(const float *)(p0 + 0x4C);
    char *v3 = *(char *const *)(v0 + 0x550);
    char *q0 = p0 + 0x20;
    *(float *)(v3 + 0x214) = v2;
    *(float *)(v3 + 0x218) = v1;
    sub_103E0(q0, 0, p2, p3, p4, p5);
}
