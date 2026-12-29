/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls a function through a pointer.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_3A2658`
 * Address  : 0x003A2658
 * Extent   : 0x003A2658 .. 0x003A2708 (176 bytes, 44 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 176 bytes at
 *            0x003A2658 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_3A2658.cpp
 *     disc: match: 176 bytes at 0x3A2658
 *
 * What the code does
 * ------------------
 * It calls a function through a pointer. It tests a condition: when it
 * holds, it sets the result to `0` and returns `rv0`; otherwise it sets
 * the result to `1` and returns `rv0`. It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  A call through a pointer owes
 * nothing to the link step: the pointer is the address of the function's
 * descriptor, `bctrl` jumps to the address in its first word with its
 * second in `r2`, the callee's TOC, and the caller's TOC waits in its
 * save slot at `0x28(r1)`, where the compiler stores it before the call
 * and loads it back after (docs/ABI.md).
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
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The tests in one value.  `c0` holds the tests as one `bool`, which
 *   the compiler lays out as the disc does; the same tests written in the
 *   `if` give other bytes (docs/COMPILER.md, a test and a call as one
 *   truth value).
 * * The checks in one value.  `c0` holds the failures of the tests as one
 *   `bool`, and the code they fail into comes once, at the end, after a
 *   `goto`: the compiler then lays out the failure after the first test
 *   and each later test away from it, as the disc does.  The same tests
 *   written in the `if` give other bytes here (docs/COMPILER.md, checks
 *   that fail into one block).
 * * The result.  A variable holds the value each side gives, and one
 *   `return` hands it on: on the disc, the sides' values meet before the
 *   return.
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
 * * The name.  `sub_3A2658` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" int sub_3A2658(char *p0)
{
    char *v0 = *(char *const *)p0;
    char *v1 = *(char *const *)(v0 + 0x4C);
    unsigned char r0 = ((unsigned char (*)(void *))v1)(p0);
    unsigned char rv0;
    bool c0 =
        !(r0 == 0 && *(const unsigned char *)(p0 + 0x35) == 0)
                || *(const unsigned char *)(p0 + 0x1C) == 0;
    if (c0)
        goto e0;
    {
        rv0 = 1;
    }
    return rv0;
e0:
    rv0 = 0;
    return rv0;
}
