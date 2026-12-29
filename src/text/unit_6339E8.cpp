/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_633B70` calls `sub_6339E8`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_6339E8`
 * Address  : 0x006339E8
 * Extent   : 0x006339E8 .. 0x00633B70 (392 bytes, 98 instructions)
 * Symbol   : `sub_633B70`
 * Address  : 0x00633B70
 * Extent   : 0x00633B70 .. 0x00633CE0 (368 bytes, 92 instructions)
 * Callee   : `sub_6A5C68`, at 0x006A5C68 (disc)
 * Callee   : `sub_6A5D50`, at 0x006A5D50 (disc)
 * Callee   : `sub_6A5FC8`, at 0x006A5FC8 (disc)
 * Callee   : `sub_6A6040`, at 0x006A6040 (disc)
 * Callee   : `sub_6A6780`, at 0x006A6780 (disc)
 * Callee   : `sub_6A9E78`, at 0x006A9E78 (disc)
 * Callee   : `sub_6A9EF0`, at 0x006A9EF0 (disc)
 * Callee   : `sub_6BF358`, at 0x006BF358 (disc)
 * Callee   : `sub_6BF4B8`, at 0x006BF4B8 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008A9590, 0x008A95F4, 0x008A95F8 (disc),
 *            the slots of the three TOC entries the file reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 760 bytes of
 *            the two functions are reproduced at their addresses, the
 *            linked TOC entries hold what the disc's hold at their slots
 *            and the linked strings are the disc's bytes at the addresses
 *            the entries hold.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries at their slots and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_6339E8.cpp
 *     disc: match: 392 bytes at 0x6339E8, and its TOC entries at 0x8A9590,
 *       0x8A95F4, 0x8A95F8, and its strings at 0x10029EA0, 0x10029FC8
 *     disc: match: 368 bytes at 0x633B70, and its TOC entries at 0x8A9590,
 *       0x8A95F4, 0x8A95F8, and its strings at 0x10029EA0, 0x10029FC8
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
 * * `sub_6339E8`.  It calls `sub_6A6040`. It tests a condition: when it
 *   holds, it calls `sub_6A6780`, sets the result to `0` and returns
 *   `rv0`; otherwise it calls `sub_6A9EF0` and `sub_6BF358`, sets the
 *   result to `0` and returns `rv0`. It returns an `int`.
 * * `sub_633B70`.  It tests a condition: when it holds, it calls
 *   `sub_6339E8`; otherwise it calls `sub_6A9EF0` and `sub_6A9E78` and
 *   `sub_6BF4B8` and returns `0`. It returns an `int`.
 *
 * The TOC
 * -------
 * The functions read three entries of the TOC; they do not follow each
 * other.  The compiler writes a file's entries in the order of their
 * first use, function after function, so other functions of the game's
 * file read the entries between them first.  The gate compiles the file
 * to the compiler's assembly, gives each entry a section of its own and
 * places it at the slot whose entry holds the same value on the disc, and
 * compares the linked entries with the disc's; each one holds the address
 * of what the code names.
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
 *   of the functions in it is their order on the disc.  Those other
 *   functions read first the TOC entries that lie between these
 *   functions'; the gate places the file's own entries at their slots.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.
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
extern int sub_6A5D50(int, int, int, void *);
extern int sub_6A5FC8(int, int, void *);
extern int sub_6A6040(int, int, const char *, int, void *);
extern void sub_6A6780(int, const char *, void *);
extern float sub_6A9EF0(int, int, float);
extern void sub_6BF358(int, int, int);
extern int sub_6A5C68(int, int, int, void *);
extern char *sub_6A9E78(int, int, int);
extern void sub_6BF4B8(int, int, void *);
int sub_6339E8(int p0);
int sub_633B70(int p0);
}

extern "C" int sub_6339E8(int p0)
{
    char l0[16];
    int r0 = sub_6A6040(p0, 1, "AnarkEffectsConduitInterface", 0, l0);
    int rv0;
    if (r0 == 0 || sub_6A5D50(p0, 2, 0, l0) == 0
            || sub_6A5D50(p0,
                          3,
                          0,
                          l0) == 0 || sub_6A5D50(p0,
                          4,
                          0,
                          l0) == 0 || sub_6A5FC8(p0,
                          5,
                          l0) == 0)
        goto e0;
    {
        float r6 = sub_6A9EF0(p0, 2, 0.0f);
        float r7 = sub_6A9EF0(p0, 3, 0.0f);
        float r8 = sub_6A9EF0(p0, 4, 0.0f);
        sub_6BF358((int)(int)r6, (int)(int)r7, (int)(int)r8);
        rv0 = 0;
    }
    return rv0;
e0:
    sub_6A6780(p0, "#ferror in function 'EffectEventTriggered'.", l0);
    rv0 = 0;
    return rv0;
}

extern "C" int sub_633B70(int p0)
{
    unsigned int l0;
    if (sub_6A6040(p0, 1, "AnarkEffectsConduitInterface", 0, &l0) == 0
            || sub_6A5D50(p0,
                          2,
                          0,
                          &l0) == 0 || sub_6A5D50(p0,
                          3,
                          0,
                          &l0) == 0 || sub_6A5C68(p0,
                          4,
                          0,
                          &l0) == 0 || sub_6A5FC8(p0,
                          5,
                          &l0) == 0)
        goto e0;
    {
        float r6 = sub_6A9EF0(p0, 2, 0.0f);
        float r7 = sub_6A9EF0(p0, 3, 0.0f);
        char *r8 = sub_6A9E78(p0, 4, 0);
        sub_6BF4B8((int)(int)r6, (int)(int)r7, r8);
        return 0;
    }
e0:
    {
        int r1 = sub_6339E8(p0);
        return r1;
    }
}
