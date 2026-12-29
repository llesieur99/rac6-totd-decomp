/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5F9AA0`
 * Address  : 0x005F9AA0
 * Extent   : 0x005F9AA0 .. 0x005F9B30 (144 bytes, 36 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_5D34F0`, at 0x005D34F0 (disc)
 * Callee   : `sub_5D3760`, at 0x005D3760 (disc)
 * Callee   : `sub_5D3CB0`, at 0x005D3CB0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 144 bytes at
 *            0x005F9AA0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5F9AA0.cpp
 *     disc: match: 144 bytes at 0x5F9AA0
 *
 * What the code does
 * ------------------
 * It calls `sub_5D34F0`. It tests `p2 != 0`: when it holds, it calls
 * `sub_5D3760`. It tests `p3 != 0`: when it holds, it calls `sub_5D3CB0`.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The frame
 * ---------
 * The local `l0` is in the frame of 160 bytes, above the 112 bytes it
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
 * * The two halfwords.  The code hands a callee a word it keeps in its
 *   frame first, or puts together there from two halfwords: the compiler
 *   does so for a structure of two halfwords passed by value.
 *   `struct sub_5F9AA0_halves` stands for that structure, whose name and
 *   fields are not known (docs/COMPILER.md, a structure of two
 *   halfwords).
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
 * * The name.  `sub_5F9AA0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_5F9AA0_halves {
    unsigned short f_0;
    unsigned short f_2;
};

extern "C" {
extern char *sub_5D34F0(struct sub_5F9AA0_halves);
extern void sub_5D3760(void *, void *);
extern void sub_5D3CB0(void *, void *);
}

extern "C" void sub_5F9AA0(int p0, unsigned int p1, char *p2, char *p3)
{
    struct sub_5F9AA0_halves l0;
    l0.f_2 = p1;
    l0.f_0 = (p1 >> 0x10);
    char *r0 = sub_5D34F0(l0);
    if (p2 != 0) {
        sub_5D3760(r0, p2);
    }
    if (p3 != 0) {
        sub_5D3CB0(r0, p3);
    }
}
