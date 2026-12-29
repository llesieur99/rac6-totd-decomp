/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_117BB0` calls `sub_117B10`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_117B10`
 * Address  : 0x00117B10
 * Extent   : 0x00117B10 .. 0x00117BB0 (160 bytes, 40 instructions)
 * Symbol   : `sub_117BB0`
 * Address  : 0x00117BB0
 * Extent   : 0x00117BB0 .. 0x00117BD4 (36 bytes, 9 instructions)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 196 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_117B10.cpp
 *     disc: match: 160 bytes at 0x117B10
 *     disc: match: 36 bytes at 0x117BB0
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
 * * `sub_117B10`.  It tests `p0->f_14 != 1 || sub_11330(p0->f_4) == 0`:
 *   when it holds, it returns `0`; otherwise it calls a function through
 *   a pointer and `sub_BEE48` and returns `(unsigned char)r2`. It returns
 *   an `int`.
 * * `sub_117BB0`.  It calls `sub_117B10` and passes it its first
 *   argument. It returns the result of the first call.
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
 *   and uses.  A parameter `sub_117BB0` hands unchanged to a routine of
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

struct sub_117B10_s0;
struct sub_117B10_s1;
struct sub_117B10_s2;
extern "C" {
int sub_117B10(struct sub_117B10_s2 *p0);
unsigned char sub_117BB0(struct sub_117B10_s2 *p0);
}

struct sub_117B10_s0 {
    char pad_0[0x58];
    char *f_58;
};
struct sub_117B10_s1 {
    struct sub_117B10_s0 *f_0;
};
struct sub_117B10_s2 {
    char pad_0[0x4];
    unsigned int f_4;
    char pad_8[0x8];
    struct sub_117B10_s1 *f_10;
    unsigned int f_14;
};

extern "C" {
extern unsigned char sub_11330(unsigned int);
extern unsigned char sub_BEE48(void *, int, int);
}

extern "C" int sub_117B10(struct sub_117B10_s2 *p0)
{
    if (p0->f_14 != 1 || sub_11330(p0->f_4) == 0)
        goto e0;
    {
        int r1 = ((int (*)(void *, int))((p0->f_10)->f_0)->f_58)(p0->f_10, 8);
        unsigned char r2 = sub_BEE48(p0->f_10, (int)r1, 1);
        return (unsigned char)r2;
    }
e0:
    return 0;
}

extern "C" unsigned char sub_117BB0(struct sub_117B10_s2 *p0)
{
    unsigned char r0 = sub_117B10(p0);
    return r0;
}
