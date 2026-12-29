/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_470A90` calls `sub_470970`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_470970`
 * Address  : 0x00470970
 * Extent   : 0x00470970 .. 0x00470A90 (288 bytes, 72 instructions)
 * Symbol   : `sub_470A90`
 * Address  : 0x00470A90
 * Extent   : 0x00470A90 .. 0x00470AA0 (16 bytes, 4 instructions)
 * Callee   : `sub_466798`, at 0x00466798 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008A60E8 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_101C2250`, at 0x101C2250 (disc)
 * Global   : `g_10369A08`, at 0x10369A08 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 304 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x008A60E8.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_470970.cpp
 *     disc: match: 288 bytes at 0x470970, and its TOC entries at 0x8A60E8
 *     disc: match: 16 bytes at 0x470A90, and its TOC entries at 0x8A60E8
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
 * * `sub_470970`.  It tests `p0 == 1 && p1 == 0xFFFF`: when it holds, it
 *   calls `sub_466798`.
 * * `sub_470A90`.  It calls `sub_470970` and passes it two arguments: 1
 *   and -1.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x008A60E8 on.  The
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
extern char g_101C2250[];
extern char g_10369A08[];
extern void sub_466798(void *,
                       int,
                       void *,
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
void sub_470970(int p0, int p1);
void sub_470A90(void);
}

extern "C" void sub_470970(int p0, int p1)
{
    if (p0 == 1 && p1 == 0xFFFF) {
        sub_466798(g_10369A08,
                   0x11,
                   g_101C2250,
                   0x4C,
                   7,
                   0x4C,
                   7,
                   0x1EE,
                   0x80A,
                   0,
                   0,
                   0x55,
                   0,
                   0x33,
                   0x33,
                   0x33,
                   0x1B3,
                   0x1B3,
                   0x1B3,
                   0xAF,
                   0xB0,
                   3,
                   1,
                   -1,
                   0x4C,
                   0x1BA,
                   0,
                   0,
                   -1,
                   -1,
                   -1);
    }
}

extern "C" void sub_470A90(void)
{
    sub_470970(1, (unsigned short)-1);
}
