/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with a loop: it writes one field.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_60EF38`
 * Address  : 0x0060EF38
 * Extent   : 0x0060EF38 .. 0x0060EF80 (72 bytes, 18 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 72 bytes at
 *            0x0060EF38 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_60EF38.cpp
 *     disc: match: 72 bytes at 0x60EF38
 *
 * What the code does
 * ------------------
 * It runs rounds while `v0->f_2 > x2` holds: each round, it writes one
 * field and moves its variables on.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends with the last of
 * its blocks, after the code of every test, and every byte of it is
 * compared.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the leaf's values sit
 *   in the registers the renaming pass gives them, and the same source
 *   without the flag fails (docs/COMPILER.md, the link register).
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
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_60EF38_s0`, `struct sub_60EF38_s1`,
 *   `struct sub_60EF38_s2` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The loop.  Its form - `for` when it counts down the count register,
 *   `while` when its test comes first, `do` ... `while` when the first
 *   round runs at once - and the width and signedness of its test are the
 *   code's, and give the disc's layout of the blocks.  Its variables are
 *   the values a round hands to the next, named by their order (`x`); the
 *   authors may have walked the same values another way - an index rather
 *   than a pointer, a count kept apart - that gives the same bytes.
 * * The name.  `sub_60EF38` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_60EF38_s0;
struct sub_60EF38_s1;
struct sub_60EF38_s2;
struct sub_60EF38_s0 {
    unsigned short f_0;
    unsigned short f_2;
};
struct sub_60EF38_s1 {
    char pad_0[0x74];
    struct sub_60EF38_s0 *f_74;
};
struct sub_60EF38_s2 {
    char pad_0[0xA];
    unsigned char f_a;
    char pad_b[0x45];
};

extern "C" void sub_60EF38(struct sub_60EF38_s1 *p0, unsigned char p1)
{
    struct sub_60EF38_s0 *v0 = p0->f_74;
    unsigned int x2 = 0;
    struct sub_60EF38_s2 *x3 =
        (struct sub_60EF38_s2 *)((v0->f_0 & 0xFFFF) + (char *)v0);
    while (v0->f_2 > x2) {
        x3->f_a = p1;
        x2++;
        x3++;
    }
}
