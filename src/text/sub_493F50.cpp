/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of six calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_493F50`
 * Address  : 0x00493F50
 * Extent   : 0x00493F50 .. 0x00493FF8 (168 bytes, 42 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_48F4C0`, at 0x0048F4C0 (disc)
 * Callee   : `sub_491CE0`, at 0x00491CE0 (disc)
 * Callee   : `sub_491E58`, at 0x00491E58 (disc)
 * Callee   : `sub_492080`, at 0x00492080 (disc)
 * Callee   : `sub_494F00`, at 0x00494F00 (disc)
 * Callee   : `sub_494F48`, at 0x00494F48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 168 bytes at
 *            0x00493F50 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_493F50.cpp
 *     disc: match: 168 bytes at 0x493F50
 *
 * What the code does
 * ------------------
 * It calls `sub_494F00` and passes it two arguments: the 32-bit field at
 * 0x94 of its first argument and its second argument. It then calls
 * `sub_48F4C0` and passes it the result of the first call. It then calls
 * `sub_494F48` and passes it two arguments: the 32-bit field at 0x94 of
 * its first argument and the result of the second call. It then calls
 * `sub_492080` and passes it two arguments: the 32-bit field at 0x48 of
 * the object the third call returns and its third argument. It then calls
 * `sub_491CE0` and passes it two arguments: its third argument and its
 * first floating point argument. It then calls `sub_491E58` and passes it
 * two arguments: its third argument and its second floating point
 * argument.
 *
 * The extent
 * ----------
 * A frame and six calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_493F50` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" {
extern char *sub_48F4C0(void *);
extern void sub_491CE0(void *, float);
extern void sub_491E58(void *, float);
extern void sub_492080(unsigned int, void *);
extern char *sub_494F00(unsigned int, int);
extern char *sub_494F48(unsigned int, void *);
}

extern "C" void sub_493F50(char *p0, int p1, int p2, float f0, float f1)
{
    unsigned int v0 = *(const unsigned int *)(p0 + 0x94);
    char *r0 = sub_494F00(v0, p1);
    char *r1 = sub_48F4C0(r0);
    char *r2 = sub_494F48(v0, r1);
    unsigned int v1 = *(const unsigned int *)(r2 + 0x48);
    sub_492080(v1, (void *)p2);
    sub_491CE0((void *)p2, f0);
    sub_491E58((void *)p2, f1);
}
