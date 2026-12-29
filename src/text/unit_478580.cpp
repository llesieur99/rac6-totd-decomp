/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_4786C8` calls `sub_478580`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_478580`
 * Address  : 0x00478580
 * Extent   : 0x00478580 .. 0x004786C8 (328 bytes, 82 instructions)
 * Symbol   : `sub_4786C8`
 * Address  : 0x004786C8
 * Extent   : 0x004786C8 .. 0x004786D8 (16 bytes, 4 instructions)
 * Callee   : `sub_251398`, at 0x00251398 (disc)
 * Callee   : `sub_466798`, at 0x00466798 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008A63C0 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_101BEBB0`, at 0x101BEBB0 (disc)
 * Global   : `g_10369EF0`, at 0x10369EF0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 344 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x008A63C0.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_478580.cpp
 *     disc: match: 328 bytes at 0x478580, and its TOC entries at 0x8A63C0
 *     disc: match: 16 bytes at 0x4786C8, and its TOC entries at 0x8A63C0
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
 * * `sub_478580`.  It tests `p0 == 1 && p1 == 0xFFFF`: when it holds, it
 *   calls `sub_251398` and `sub_466798`.
 * * `sub_4786C8`.  It calls `sub_478580` and passes it two arguments: 1
 *   and -1.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x008A63C0 on.  The
 * compiler writes the entries of a file in the order of their first use,
 * and the link lays them one after the other from the slot; the disc's
 * entries follow each other the same way, and each one holds the address
 * of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (one of its two functions differs).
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
extern char g_101BEBB0[];
extern char g_10369EF0[];
extern void sub_251398(unsigned long long);
extern void sub_466798(unsigned long long,
                       int,
                       unsigned long long,
                       int,
                       int,
                       int,
                       int,
                       int,
                       int,
                       int,
                       int,
                       int,
                       int,
                       int,
                       int,
                       int,
                       int,
                       int,
                       int,
                       int,
                       int,
                       int,
                       int,
                       int,
                       int,
                       int,
                       int,
                       int,
                       int,
                       int,
                       int);
void sub_478580(int p0, int p1);
void sub_4786C8(void);
}

extern "C" void sub_478580(int p0, int p1)
{
    if (p0 == 1 && p1 == 0xFFFF) {
        sub_251398(((unsigned long long)(unsigned int)g_10369EF0));
        sub_466798(((unsigned long long)(unsigned int)g_10369EF0 + 8),
                   6,
                   ((unsigned long long)(unsigned int)g_101BEBB0),
                   0x26,
                   4,
                   0x32,
                   4,
                   0x1F9,
                   0x900,
                   0x8000,
                   0,
                   0x55,
                   0,
                   0x30B,
                   0x30D,
                   0x58E,
                   0x1B6,
                   0x63C,
                   0x63C,
                   0x310,
                   0x311,
                   4,
                   2,
                   -1,
                   0x41,
                   0x15B,
                   0,
                   0,
                   -1,
                   -1,
                   -1);
    }
}

extern "C" void sub_4786C8(void)
{
    sub_478580(1, (unsigned short)-1);
}
