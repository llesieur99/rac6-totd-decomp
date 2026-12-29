/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_3E718` calls `sub_3E688`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_3E688`
 * Address  : 0x0003E688
 * Extent   : 0x0003E688 .. 0x0003E718 (144 bytes, 36 instructions)
 * Symbol   : `sub_3E718`
 * Address  : 0x0003E718
 * Extent   : 0x0003E718 .. 0x0003E728 (16 bytes, 4 instructions)
 * Callee   : `sub_10D10`, at 0x00010D10 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x00889F14, 0x00889F3C, 0x00889F60, 0x00889F64 (disc),
 *            the slots of the four TOC entries the file reads
 * Global   : `g_101AFEB0`, at 0x101AFEB0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 160 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_3E688.cpp
 *     disc: match: 144 bytes at 0x3E688, and its TOC entries at 0x889F14,
 *       0x889F3C, 0x889F60, 0x889F64
 *     disc: match: 16 bytes at 0x3E718, and its TOC entries at 0x889F14,
 *       0x889F3C, 0x889F60, 0x889F64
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
 * * `sub_3E688`.  It tests `p0 == 1 && p1 == 0xFFFF`: when it holds, it
 *   calls `sub_10D10` and writes eight fields.
 * * `sub_3E718`.  It calls `sub_3E688` and passes it two arguments: 1 and
 *   -1.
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
 * * The aliasing rule.  `-fno-strict-aliasing` is the file's: the same
 *   file without it fails (one of its two functions differs).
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

struct sub_3E688_s0;
extern "C" {
void sub_3E688(int p0, int p1);
void sub_3E718(void);
}

struct sub_3E688_s0 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
    char pad_10[0x10];
    float f_20;
    float f_24;
    float f_28;
    float f_2c;
};

extern "C" {
extern struct sub_3E688_s0 g_101AFEB0[];
extern void sub_10D10(unsigned long long);
}

extern "C" void sub_3E688(int p0, int p1)
{
    if (p0 == 1 && p1 == 0xFFFF) {
        sub_10D10(((unsigned long long)(unsigned int)g_101AFEB0 + 0x10));
        g_101AFEB0->f_20 = 0.5f;
        g_101AFEB0->f_24 = 0.5f;
        g_101AFEB0->f_28 = 1.0f;
        g_101AFEB0->f_0 = 2.0f;
        g_101AFEB0->f_2c = 1.0f;
        g_101AFEB0->f_4 = 1.0f;
        g_101AFEB0->f_8 = 1.0f;
        g_101AFEB0->f_c = 1.0f;
    }
}

extern "C" void sub_3E718(void)
{
    sub_3E688(1, (unsigned short)-1);
}
