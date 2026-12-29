/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: `sub_5AC7B8` calls `sub_5AC708`;
 * `sub_5AC7C8` calls `sub_5AC708`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_5AC708`
 * Address  : 0x005AC708
 * Extent   : 0x005AC708 .. 0x005AC7B8 (176 bytes, 44 instructions)
 * Symbol   : `sub_5AC7B8`
 * Address  : 0x005AC7B8
 * Extent   : 0x005AC7B8 .. 0x005AC7C8 (16 bytes, 4 instructions)
 * Symbol   : `sub_5AC7C8`
 * Address  : 0x005AC7C8
 * Extent   : 0x005AC7C8 .. 0x005AC7D8 (16 bytes, 4 instructions)
 * Callee   : `sub_7E6A40`, at 0x007E6A40 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008A8090, 0x008A8098, 0x008A809C, 0x008A80A0 (disc),
 *            the slots of the four TOC entries the file reads
 * Global   : `g_1067BC00`, at 0x1067BC00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 208 bytes of
 *            the three functions are reproduced at their addresses, and
 *            the linked TOC entries hold what the disc's hold at their
 *            slots.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries at their slots and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_5AC708.cpp
 *     disc: match: 176 bytes at 0x5AC708, and its TOC entries at 0x8A8090,
 *       0x8A8098, 0x8A809C, 0x8A80A0
 *     disc: match: 16 bytes at 0x5AC7B8, and its TOC entries at 0x8A8090,
 *       0x8A8098, 0x8A809C, 0x8A80A0
 *     disc: match: 16 bytes at 0x5AC7C8, and its TOC entries at 0x8A8090,
 *       0x8A8098, 0x8A809C, 0x8A80A0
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
 * * `sub_5AC708`.  It tests `p0 == 1 && p1 == 0xFFFF`: when it holds, it
 *   calls `sub_7E6A40`.
 * * `sub_5AC7B8`.  It calls `sub_5AC708` and passes it two arguments: 0
 *   and -1.
 * * `sub_5AC7C8`.  It calls `sub_5AC708` and passes it two arguments: 1
 *   and -1.
 *
 * The TOC
 * -------
 * The functions read four entries of the TOC; they do not follow each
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
 *   it fails (one of its three functions differs).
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
extern char g_1067BC00[];
extern void sub_7E6A40(unsigned long long,
                       unsigned long long,
                       int,
                       unsigned long long,
                       int);
void sub_5AC708(int p0, int p1);
void sub_5AC7B8(void);
void sub_5AC7C8(void);
}

extern "C" void sub_5AC708(int p0, int p1)
{
    if (p0 == 1 && p1 == 0xFFFF) {
        sub_7E6A40(((unsigned long long)(unsigned int)g_1067BC00),
                   ((unsigned long long)(unsigned int)g_1067BC00 + 0x80),
                   0x80,
                   ((unsigned long long)(unsigned int)"SharedJobList0"),
                   1);
        sub_7E6A40(((unsigned long long)(unsigned int)g_1067BC00 + 0x24),
                   ((unsigned long long)(unsigned int)g_1067BC00 + 0x100),
                   0x80,
                   ((unsigned long long)(unsigned int)"SharedJobList1"),
                   1);
        sub_7E6A40(((unsigned long long)(unsigned int)g_1067BC00 + 0x48),
                   ((unsigned long long)(unsigned int)g_1067BC00 + 0x180),
                   0x80,
                   ((unsigned long long)(unsigned int)"SharedJobList2"),
                   1);
    }
}

extern "C" void sub_5AC7B8(void)
{
    sub_5AC708(0, (unsigned short)-1);
}

extern "C" void sub_5AC7C8(void)
{
    sub_5AC708(1, (unsigned short)-1);
}
