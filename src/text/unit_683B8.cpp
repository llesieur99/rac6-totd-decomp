/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_684A0` calls `sub_683B8`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_683B8`
 * Address  : 0x000683B8
 * Extent   : 0x000683B8 .. 0x000683F0 (56 bytes, 14 instructions)
 * Symbol   : `sub_684A0`
 * Address  : 0x000684A0
 * Extent   : 0x000684A0 .. 0x00068500 (96 bytes, 24 instructions)
 * Callee   : `sub_6EBA8`, at 0x0006EBA8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 152 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_683B8.cpp
 *     disc: match: 56 bytes at 0x683B8
 *     disc: match: 96 bytes at 0x684A0
 *
 * The file
 * --------
 * The call has no `nop` after it, and a call last in a function is a
 * jump: the compiler knew that the callee binds locally, which it does
 * for a function defined in the same file, and then never leaves the
 * linker a TOC to restore.  So the functions are written in one file, in
 * the order of their addresses, each routine declared before the first
 * function that calls it; `-ffunction-sections` puts each in a section of
 * its own, which the gate links at its address.  With the routine
 * declared apart, in a file of its own, the call is followed by a `nop`,
 * and the function is longer.
 *
 * What the code does
 * ------------------
 * * `sub_683B8`.  It runs a round `0x10` times: each round, it tests
 *   again and moves its variable on. It returns a `void *`.
 * * `sub_684A0`.  It calls `sub_683B8` and writes three fields. It tests
 *   `r0 != 0`: when it holds, it calls `sub_6EBA8`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (both its functions differ).
 * * The language.  The file is C++, as the game's own files are where
 *   these functions lie: classes and their destructors are found all
 *   around them, and the source names the executable keeps end in `.cpp`.
 *   The code does not show it: the same statements in C give the same
 *   bytes (docs/COMPILER.md, the language of the game's files).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime; it is not measured on the code.
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  `sub_683B8` returns `void *`: each caller of the file
 *   takes its result as a pointer, and an integer converted to a pointer
 *   in the caller is tested as the integer, on which the compiler lays
 *   out the branch otherwise than the disc.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct sub_684A0_s0;
extern "C" {
void *sub_683B8(char *p0);
void sub_684A0(char *p0);
}

extern "C" void *sub_683B8(char *p0)
{
    char *x1 = ((char *)p0 + 0xC0);
    int i0;
    for (i0 = 0; i0 < 0x10; i0++) {
        if (*(const unsigned int *)(x1 + 0x64) == 3) {
            return (void *)(x1);
        }
        x1 += 0x200;
    }
    return 0;
}

struct sub_684A0_s0 {
    char pad_0[0x78];
    unsigned char f_78;
    unsigned char f_79;
    unsigned char f_7a;
};

extern "C" {
extern void sub_6EBA8(void *, void *);
}

extern "C" void sub_684A0(char *p0)
{
    struct sub_684A0_s0 *q0 = (struct sub_684A0_s0 *)(p0 + 0x2150);
    q0->f_78 = 0;
    q0->f_79 = 0;
    q0->f_7a = 0;
    char *r0 = (char *)(sub_683B8(p0));
    if (r0 != 0) {
        sub_6EBA8(r0, q0);
    }
}
