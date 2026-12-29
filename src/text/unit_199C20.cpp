/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_19A418` calls `sub_199C20`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_199C20`
 * Address  : 0x00199C20
 * Extent   : 0x00199C20 .. 0x00199C50 (48 bytes, 12 instructions)
 * Symbol   : `sub_19A418`
 * Address  : 0x0019A418
 * Extent   : 0x0019A418 .. 0x0019A488 (112 bytes, 28 instructions)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 160 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_199C20.cpp
 *     disc: match: 48 bytes at 0x199C20
 *     disc: match: 112 bytes at 0x19A418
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
 * * `sub_199C20`.  It tests a condition: when it holds, it returns `1`;
 *   otherwise it returns `0`. It returns an `int`.
 * * `sub_19A418`.  It tests a condition: when it holds, it returns `0`;
 *   otherwise it calls `sub_BEE48` and returns `(unsigned char)r2`. It
 *   returns an `int`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (both its functions differ).
 * * The language.  The file is C++, as the game's own files are where
 *   these functions lie (docs/COMPILER.md, the language of the game's
 *   files), and the code agrees: the condition of a C++ `if` is a `bool`,
 *   and the compiler lays the tests out as the disc has them; the same
 *   `if` in C gives other bytes.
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
 *   and uses.  A parameter `sub_19A418` hands unchanged to a routine of
 *   the file has the type of the routine's parameter: as an integer, the
 *   compiler would extend it at the call, which the disc does not do.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

extern "C" {
extern unsigned char sub_BEE48(void *, int, int);
int sub_199C20(char *p0, int p1);
int sub_19A418(char *p0);
}

struct sub_199C20_a0 {
    unsigned int f_0;
    char pad_4[0x8];
};
struct sub_199C20_a1 {
    char pad_0[0x10];
    struct sub_199C20_a0 a[1];
};

extern "C" int sub_199C20(char *p0, int p1)
{
    if (((struct sub_199C20_a1 *)p0)->a[p1 + 124].f_0 != 2) {
        return 1;
    } else {
        return 0;
    }
}

extern "C" int sub_19A418(char *p0)
{
    if (sub_199C20(p0, 0) != 0 || sub_199C20(p0, 1) != 0)
        goto e0;
    {
        unsigned char r2 = sub_BEE48(p0, 0x294, 1);
        return (unsigned char)r2;
    }
e0:
    return 0;
}
