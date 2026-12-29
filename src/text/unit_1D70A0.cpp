/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_1D71D8` calls `sub_1D70A0`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_1D70A0`
 * Address  : 0x001D70A0
 * Extent   : 0x001D70A0 .. 0x001D71D8 (312 bytes, 78 instructions)
 * Symbol   : `sub_1D71D8`
 * Address  : 0x001D71D8
 * Extent   : 0x001D71D8 .. 0x001D71E8 (16 bytes, 4 instructions)
 * Callee   : `sub_10D10`, at 0x00010D10 (disc)
 * Callee   : `sub_11210`, at 0x00011210 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x00895140 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_101C5FC4`, at 0x101C5FC4 (disc)
 * Global   : `g_101D59C0`, at 0x101D59C0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 328 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x00895140.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_1D70A0.cpp
 *     disc: match: 312 bytes at 0x1D70A0, and its TOC entries at 0x895140
 *     disc: match: 16 bytes at 0x1D71D8, and its TOC entries at 0x895140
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
 * * `sub_1D70A0`.  It tests `p0 == 1 && p1 == 0xFFFF`: when it holds, it
 *   calls `sub_10D10` and `sub_11210`.
 * * `sub_1D71D8`.  It calls `sub_1D70A0` and passes it two arguments: 1
 *   and -1.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x00895140 on.  The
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
extern char g_101C5FC4[];
extern char g_101D59C0[];
extern void sub_10D10(unsigned long long);
extern void sub_11210(unsigned long long,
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
void sub_1D70A0(int p0, int p1);
void sub_1D71D8(void);
}

extern "C" void sub_1D70A0(int p0, int p1)
{
    if (p0 == 1 && p1 == 0xFFFF) {
        sub_10D10(((unsigned long long)(unsigned int)g_101D59C0));
        sub_11210(((unsigned long long)(unsigned int)g_101D59C0 + 8),
                  0x19,
                  ((unsigned long long)(unsigned int)g_101C5FC4),
                  0x83,
                  6,
                  0x83,
                  6,
                  0x161,
                  0x2815,
                  0x800,
                  0x60,
                  0x55,
                  0,
                  0x35,
                  0x35,
                  0x35,
                  0x1B5,
                  0x1B5,
                  0x1B5,
                  0,
                  0,
                  1,
                  2,
                  -1,
                  -1,
                  -1,
                  0,
                  0,
                  -1,
                  -1,
                  -1);
    }
}

extern "C" void sub_1D71D8(void)
{
    sub_1D70A0(1, (unsigned short)-1);
}
