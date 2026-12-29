/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_4E4B8` calls `sub_4E418`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_4E418`
 * Address  : 0x0004E418
 * Extent   : 0x0004E418 .. 0x0004E4B8 (160 bytes, 40 instructions)
 * Symbol   : `sub_4E4B8`
 * Address  : 0x0004E4B8
 * Extent   : 0x0004E4B8 .. 0x0004E4C8 (16 bytes, 4 instructions)
 * Callee   : `sub_10D10`, at 0x00010D10 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x0088A148, 0x0088A15C, 0x0088A160, 0x0088A184 (disc),
 *            the slots of the four TOC entries the file reads
 * Global   : `g_101AFF10`, at 0x101AFF10 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 176 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_4E418.cpp
 *     disc: match: 160 bytes at 0x4E418, and its TOC entries at 0x88A148,
 *       0x88A15C, 0x88A160, 0x88A184
 *     disc: match: 16 bytes at 0x4E4B8, and its TOC entries at 0x88A148,
 *       0x88A15C, 0x88A160, 0x88A184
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
 * * `sub_4E418`.  It tests `p0 == 1 && p1 == 0xFFFF`: when it holds, it
 *   calls `sub_10D10` and writes twelve fields.
 * * `sub_4E4B8`.  It calls `sub_4E418` and passes it two arguments: 1 and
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

struct sub_4E418_s0;
extern "C" {
void sub_4E418(int p0, int p1);
void sub_4E4B8(void);
}

struct sub_4E418_s0 {
    char pad_0[0x10];
    float f_10;
    float f_14;
    float f_18;
    float f_1c;
    char pad_20[0x20];
    float f_40;
    float f_44;
    float f_48;
    float f_4c;
    float f_50;
    float f_54;
    float f_58;
    float f_5c;
};

extern "C" {
extern struct sub_4E418_s0 g_101AFF10[];
extern void sub_10D10(unsigned long long);
}

extern "C" void sub_4E418(int p0, int p1)
{
    if (p0 == 1 && p1 == 0xFFFF) {
        sub_10D10(((unsigned long long)(unsigned int)g_101AFF10 + 0x30));
        g_101AFF10->f_40 = 2.0f;
        g_101AFF10->f_44 = 1.0f;
        g_101AFF10->f_48 = 1.0f;
        g_101AFF10->f_4c = 1.0f;
        g_101AFF10->f_50 = 5.0f;
        g_101AFF10->f_54 = 5.0f;
        g_101AFF10->f_58 = 1.0f;
        g_101AFF10->f_5c = 1.0f;
        g_101AFF10->f_10 = 1.0f;
        g_101AFF10->f_14 = 1.0f;
        g_101AFF10->f_18 = 1.0f;
        g_101AFF10->f_1c = 1.0f;
    }
}

extern "C" void sub_4E4B8(void)
{
    sub_4E418(1, (unsigned short)-1);
}
