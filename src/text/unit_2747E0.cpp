/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_274A78` calls `sub_2747E0`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_2747E0`
 * Address  : 0x002747E0
 * Extent   : 0x002747E0 .. 0x00274A78 (664 bytes, 166 instructions)
 * Symbol   : `sub_274A78`
 * Address  : 0x00274A78
 * Extent   : 0x00274A78 .. 0x00274A88 (16 bytes, 4 instructions)
 * Callee   : `sub_274710`, at 0x00274710 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x00898E80 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_101E76C8`, at 0x101E76C8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 680 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x00898E80.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_2747E0.cpp
 *     disc: match: 664 bytes at 0x2747E0, and its TOC entries at 0x898E80
 *     disc: match: 16 bytes at 0x274A78, and its TOC entries at 0x898E80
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
 * * `sub_2747E0`.  It tests `p0 == 1 && (p1 ^ 0xFFFF0000) == -1`: when it
 *   holds, it calls `sub_274710`.
 * * `sub_274A78`.  It calls `sub_2747E0` and passes it two arguments: 1
 *   and -1.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x00898E80 on.  The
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
extern char g_101E76C8[];
extern void sub_274710(unsigned long long, int, int);
void sub_2747E0(int p0, int p1);
void sub_274A78(void);
}

extern "C" void sub_2747E0(int p0, int p1)
{
    if (p0 == 1 && (p1 ^ 0xFFFF0000) == -1) {
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8), 0, 0x3C);
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8 + 0x24),
                   1,
                   0x53);
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8 + 0x48),
                   2,
                   0x52);
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8 + 0x6C),
                   3,
                   0x36);
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8 + 0x90),
                   4,
                   0x38);
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8 + 0xB4),
                   5,
                   0x18);
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8 + 0xD8),
                   6,
                   0x31);
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8 + 0xFC),
                   0x13,
                   0x25);
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8 + 0x120),
                   0x11,
                   0x1B);
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8 + 0x144),
                   0x18,
                   0x27);
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8 + 0x168),
                   0x19,
                   0x37);
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8 + 0x18C),
                   0x1B,
                   0x20);
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8 + 0x1B0),
                   7,
                   0x13);
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8 + 0x1D4),
                   8,
                   0x1F);
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8 + 0x1F8),
                   9,
                   0x30);
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8 + 0x21C),
                   0xA,
                   0x35);
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8 + 0x240),
                   0xB,
                   0x2C);
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8 + 0x264),
                   0xC,
                   0x2B);
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8 + 0x288),
                   0xD,
                   0x2A);
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8 + 0x2AC),
                   0xE,
                   0x32);
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8 + 0x2D0),
                   0x10,
                   0x54);
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8 + 0x2F4),
                   0x12,
                   0x1C);
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8 + 0x318),
                   0x14,
                   0x29);
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8 + 0x33C),
                   0x15,
                   0x22);
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8 + 0x360),
                   0x16,
                   0x39);
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8 + 0x384),
                   0x17,
                   0x3B);
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8 + 0x3A8),
                   0xF,
                   0x34);
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8 + 0x3CC),
                   0x1F,
                   0x1D);
        sub_274710(((unsigned long long)(unsigned int)g_101E76C8 + 0x3F0),
                   0x1E,
                   0x28);
    }
}

extern "C" void sub_274A78(void)
{
    sub_2747E0(1, (unsigned short)-1);
}
