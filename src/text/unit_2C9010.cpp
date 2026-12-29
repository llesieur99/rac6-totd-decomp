/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_2C9118` calls `sub_2C9010`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_2C9010`
 * Address  : 0x002C9010
 * Extent   : 0x002C9010 .. 0x002C9118 (264 bytes, 66 instructions)
 * Symbol   : `sub_2C9118`
 * Address  : 0x002C9118
 * Extent   : 0x002C9118 .. 0x002C91C0 (168 bytes, 42 instructions)
 * Callee   : `sub_24FAB8`, at 0x0024FAB8 (disc)
 * Callee   : `sub_251408`, at 0x00251408 (disc)
 * Callee   : `sub_251C78`, at 0x00251C78 (disc)
 * Callee   : `sub_252288`, at 0x00252288 (disc)
 * Callee   : `sub_252BE8`, at 0x00252BE8 (disc)
 * Callee   : `sub_252CA8`, at 0x00252CA8 (disc)
 * Callee   : `sub_27C108`, at 0x0027C108 (disc)
 * Callee   : `sub_27F3B0`, at 0x0027F3B0 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x0089E830, 0x0089EFA4 (disc),
 *            the slots of the two TOC entries the file reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 432 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries at their slots and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_2C9010.cpp
 *     disc: match: 264 bytes at 0x2C9010, and its TOC entries at 0x89E830,
 *       0x89EFA4
 *     disc: match: 168 bytes at 0x2C9118, and its TOC entries at 0x89E830,
 *       0x89EFA4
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
 * * `sub_2C9010`.  It calls `sub_252CA8`. It tests a condition: when it
 *   holds, it calls `sub_251408`, sets the result to `0` and returns
 *   `rv0`; otherwise it calls `sub_251C78` and `sub_27F3B0`, sets the
 *   result to `0` and returns `rv0`. It returns an `int`.
 * * `sub_2C9118`.  It tests a condition: when it holds, it calls
 *   `sub_2C9010`; otherwise it calls `sub_24FAB8` and `sub_27C108` and
 *   returns `0`. It returns an `int`.
 *
 * The TOC
 * -------
 * The functions read two entries of the TOC; they do not follow each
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
extern void sub_251408(int, const char *, void *);
extern float sub_251C78(int, int, float);
extern int sub_252BE8(int, int, void *);
extern int sub_252CA8(int, int, int, void *);
extern void sub_27F3B0(void *, float);
extern char *sub_24FAB8(int, int, int);
extern int sub_252288(int, int, int, void *);
extern void sub_27C108(void *);
int sub_2C9010(int p0);
int sub_2C9118(int p0);
}

extern "C" int sub_2C9010(int p0)
{
    char l0[16];
    int r0 = sub_252CA8(p0, 1, 0, l0);
    int rv0;
    if (r0 == 0 || sub_252CA8(p0, 2, 0, l0) == 0 || sub_252BE8(p0, 3, l0) == 0)
        goto e0;
    {
        float r4 = sub_251C78(p0, 1, 0.0f);
        float r5 = sub_251C78(p0, 2, 0.0f);
        sub_27F3B0((void *)((long long)r4), r5);
        rv0 = 0;
    }
    return rv0;
e0:
    sub_251408(p0, "#ferror in function 'popup_message'.", l0);
    rv0 = 0;
    return rv0;
}

extern "C" int sub_2C9118(int p0)
{
    unsigned int l0;
    if (sub_252288(p0, 1, 0, &l0) == 0 || sub_252BE8(p0, 2, &l0) == 0)
        goto e0;
    {
        char *r3 = sub_24FAB8(p0, 1, 0);
        sub_27C108(r3);
        return 0;
    }
e0:
    {
        int r1 = sub_2C9010(p0);
        return r1;
    }
}
