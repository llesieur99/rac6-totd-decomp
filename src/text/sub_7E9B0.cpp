/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with a loop and one test: it calls eight functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_7E9B0`
 * Address  : 0x0007E9B0
 * Extent   : 0x0007E9B0 .. 0x0007EA88 (216 bytes, 54 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_10370`, at 0x00010370 (disc)
 * Callee   : `sub_10570`, at 0x00010570 (disc)
 * Callee   : `sub_10A60`, at 0x00010A60 (disc)
 * Callee   : `sub_12720`, at 0x00012720 (disc)
 * Callee   : `sub_7B350`, at 0x0007B350 (disc)
 * Callee   : `sub_7DB70`, at 0x0007DB70 (disc)
 * Callee   : `sub_1E0DE8`, at 0x001E0DE8 (disc)
 * Callee   : `sub_1E0EB0`, at 0x001E0EB0 (disc)
 * Callee   : `sub_2468E8`, at 0x002468E8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 216 bytes at
 *            0x0007E9B0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7E9B0.cpp
 *     disc: match: 216 bytes at 0x7E9B0
 *
 * What the code does
 * ------------------
 * It calls `sub_7B350` and `sub_7DB70` and `sub_10370`. It runs rounds
 * while `sub_10570(l0) != 0` holds: each round, it calls `sub_1E0EB0` and
 * `sub_1E0DE8` and `sub_10A60` and tests again.
 *
 * The extent
 * ----------
 * A frame and eight calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The frame
 * ---------
 * The local `l0` is in the frame of 144 bytes, above the 112 bytes it
 * starts with - the link area and the parameter area of the calls it
 * makes - and below the registers it saves; the size of the frame is the
 * compiler's, from the locals' sizes.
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
 * * The loop.  Its form - `for` when it counts down the count register,
 *   `while` when its test comes first, `do` ... `while` when the first
 *   round runs at once - and the width and signedness of its test are the
 *   code's, and give the disc's layout of the blocks.  Its variables are
 *   the values a round hands to the next, named by their order (`x`); the
 *   authors may have walked the same values another way - an index rather
 *   than a pointer, a count kept apart - that gives the same bytes.
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_7E9B0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" {
extern int sub_10370(void *);
extern unsigned char sub_10570(void *);
extern int sub_10A60(void *);
extern void sub_12720(void *);
extern char *sub_7B350(void);
extern void sub_7DB70(void *);
extern char *sub_1E0DE8(void *);
extern char *sub_1E0EB0(void *);
extern void sub_2468E8(void *);
}

extern "C" void sub_7E9B0(void)
{
    char l0[16];
    char *r0 = sub_7B350();
    sub_7DB70(r0);
    int r2 = sub_10370(l0);
    while (sub_10570(l0) != 0) {
        char *r4 = sub_1E0EB0(l0);
        char *r5 = sub_1E0DE8(r4);
        if (r5 != 0) {
            sub_12720(((r5 + 0x10000) + 0x6B90));
            sub_12720(((r5 + 0x10000) + 0x76BC));
            sub_2468E8(((r5 + 0x10000) - 0x3A10));
        }
        int r9 = sub_10A60(l0);
    }
}
