/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_13F940` calls `sub_13F878`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_13F878`
 * Address  : 0x0013F878
 * Extent   : 0x0013F878 .. 0x0013F940 (200 bytes, 50 instructions)
 * Symbol   : `sub_13F940`
 * Address  : 0x0013F940
 * Extent   : 0x0013F940 .. 0x0013F964 (36 bytes, 9 instructions)
 * Callee   : `sub_11A50`, at 0x00011A50 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Callee   : `sub_C6DE0`, at 0x000C6DE0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 236 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_13F878.cpp
 *     disc: match: 200 bytes at 0x13F878
 *     disc: match: 36 bytes at 0x13F940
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
 * * `sub_13F878`.  It calls `sub_11A50` and `sub_C6DE0`. It tests several
 *   conditions as one: when it holds, it returns `0`. It calls a function
 *   through a pointer and `sub_BEE48`. It returns an `int`.
 * * `sub_13F940`.  It calls `sub_13F878` and passes it its first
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
 *   and uses.  A parameter `sub_13F940` hands unchanged to a routine of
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

struct sub_13F878_s0;
struct sub_13F878_s1;
struct sub_13F878_s2;
extern "C" {
int sub_13F878(struct sub_13F878_s2 *p0);
unsigned char sub_13F940(struct sub_13F878_s2 *p0);
}

struct sub_13F878_s0 {
    char pad_0[0x58];
    char *f_58;
};
struct sub_13F878_s1 {
    struct sub_13F878_s0 *f_0;
};
struct sub_13F878_s2 {
    char pad_0[0x10];
    struct sub_13F878_s1 *f_10;
};

extern "C" {
extern char *sub_11A50(unsigned int, int);
extern unsigned char sub_BEE48(unsigned int, int, int);
extern unsigned char sub_C6DE0(void *, int);
}

extern "C" int sub_13F878(struct sub_13F878_s2 *p0)
{
    char *r0 = sub_11A50((unsigned int)p0->f_10, 0xE3);
    if (r0 != 0 && sub_C6DE0(r0, 1) == 0) {
        return 0;
    }
    struct sub_13F878_s1 *v0 = p0->f_10;
    struct sub_13F878_s0 *v1 = v0->f_0;
    char *v2 = v1->f_58;
    int r2 = ((int (*)(void *, int))v2)(v0, 8);
    unsigned char r3 = sub_BEE48((unsigned int)p0->f_10, (int)r2, 1);
    return (unsigned char)r3;
}

extern "C" unsigned char sub_13F940(struct sub_13F878_s2 *p0)
{
    unsigned char r0 = sub_13F878(p0);
    return r0;
}
