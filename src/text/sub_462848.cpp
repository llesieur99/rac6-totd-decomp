/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_462848`
 * Address  : 0x00462848
 * Extent   : 0x00462848 .. 0x004628D4 (140 bytes, 35 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_4919F0`, at 0x004919F0 (disc)
 * Callee   : `sub_491C08`, at 0x00491C08 (disc)
 * Callee   : `sub_491E38`, at 0x00491E38 (disc)
 * Callee   : `sub_493030`, at 0x00493030 (disc)
 * Callee   : `sub_4931F8`, at 0x004931F8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 140 bytes at
 *            0x00462848 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_462848.cpp
 *     disc: match: 140 bytes at 0x462848
 *
 * What the code does
 * ------------------
 * It calls `sub_4931F8` and passes it two arguments: its second argument
 * and the 32-bit field at 0x3C of its first argument. It then calls
 * `sub_491E38` and passes it the result of the first call. It then calls
 * `sub_4919F0` and passes it the result of the second call. It then calls
 * `sub_493030` and passes it two arguments: its second argument and the
 * 16-bit field at 0x0 of the object the third call returns. It then calls
 * `sub_491C08` and passes it two arguments: the result of the first call
 * and a value computed from the result of the fourth call and the float
 * field at 0x30 of its first argument.
 *
 * The extent
 * ----------
 * A frame and five calls.  The start is in the module descriptor; the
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
 * * The name.  `sub_462848` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" {
extern char *sub_4919F0(void *);
extern void sub_491C08(void *, float);
extern char *sub_491E38(void *);
extern float sub_493030(int, unsigned short);
extern char *sub_4931F8(int, unsigned int);
}

extern "C" void sub_462848(char *p0, int p1)
{
    char *r0 = sub_4931F8(p1, *(const unsigned int *)(p0 + 0x3C));
    char *r1 = sub_491E38(r0);
    char *r2 = sub_4919F0(r1);
    float r3 = sub_493030(p1, *(const unsigned short *)r2);
    sub_491C08(r0, (r3 * *(const float *)(p0 + 0x30)));
}
