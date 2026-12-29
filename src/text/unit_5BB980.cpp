/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: `sub_5BB9E0` calls `sub_5BB980`;
 * `sub_5BB9F0` calls `sub_5BB980`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_5BB980`
 * Address  : 0x005BB980
 * Extent   : 0x005BB980 .. 0x005BB9E0 (96 bytes, 24 instructions)
 * Symbol   : `sub_5BB9E0`
 * Address  : 0x005BB9E0
 * Extent   : 0x005BB9E0 .. 0x005BB9F0 (16 bytes, 4 instructions)
 * Symbol   : `sub_5BB9F0`
 * Address  : 0x005BB9F0
 * Extent   : 0x005BB9F0 .. 0x005BBA00 (16 bytes, 4 instructions)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008A82C0, 0x008A82C4, 0x008A82D0 (disc),
 *            the slots of the three TOC entries the file reads
 * Global   : `g_008560F0`, at 0x008560F0 (disc)
 * Global   : `g_00856110`, at 0x00856110 (disc)
 * Global   : `g_1067BF70`, at 0x1067BF70 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 128 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_5BB980.cpp
 *     disc: match: 96 bytes at 0x5BB980, and its TOC entries at 0x8A82C0,
 *       0x8A82C4, 0x8A82D0
 *     disc: match: 16 bytes at 0x5BB9E0, and its TOC entries at 0x8A82C0,
 *       0x8A82C4, 0x8A82D0
 *     disc: match: 16 bytes at 0x5BB9F0, and its TOC entries at 0x8A82C0,
 *       0x8A82C4, 0x8A82D0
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
 * * `sub_5BB980`.  It tests `p0 == 1`: when it holds, it tests again;
 *   otherwise it tests again.
 * * `sub_5BB9E0`.  It calls `sub_5BB980` and passes it two arguments: 0
 *   and -1.
 * * `sub_5BB9F0`.  It calls `sub_5BB980` and passes it two arguments: 1
 *   and -1.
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

struct sub_5BB980_s0;
extern "C" {
void sub_5BB980(int p0, int p1);
void sub_5BB9E0(void);
void sub_5BB9F0(void);
}

struct sub_5BB980_s0 {
    unsigned int f_0;
    unsigned int f_4;
};

extern "C" {
extern char g_008560F0[];
extern char g_00856110[];
extern struct sub_5BB980_s0 g_1067BF70[];
}

extern "C" void sub_5BB980(int p0, int p1)
{
    if (p0 == 1) {
        if (p1 == 0xFFFF) {
            g_1067BF70->f_0 = (unsigned int)g_008560F0;
            g_1067BF70->f_4 = 0;
        }
    } else {
        if (p0 == 0 && p1 == 0xFFFF) {
            g_1067BF70->f_0 = (unsigned int)g_00856110;
        }
    }
}

extern "C" void sub_5BB9E0(void)
{
    sub_5BB980(0, (unsigned short)-1);
}

extern "C" void sub_5BB9F0(void)
{
    sub_5BB980(1, (unsigned short)-1);
}
