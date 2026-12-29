/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_7BA08` calls `sub_7B980`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_7B980`
 * Address  : 0x0007B980
 * Extent   : 0x0007B980 .. 0x0007BA08 (136 bytes, 34 instructions)
 * Symbol   : `sub_7BA08`
 * Address  : 0x0007BA08
 * Extent   : 0x0007BA08 .. 0x0007BA18 (16 bytes, 4 instructions)
 * Callee   : `sub_10AE0`, at 0x00010AE0 (disc)
 * Callee   : `sub_10D10`, at 0x00010D10 (disc)
 * Callee   : `sub_12EF0`, at 0x00012EF0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x0088B104 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_101B9E70`, at 0x101B9E70 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 152 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x0088B104.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_7B980.cpp
 *     disc: match: 136 bytes at 0x7B980, and its TOC entries at 0x88B104
 *     disc: match: 16 bytes at 0x7BA08, and its TOC entries at 0x88B104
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
 * and the function is longer.  The pair is the one GCC writes for the
 * static objects of a file: `sub_7B980` constructs them when its
 * arguments are 1 and `0xFFFF` - initialise, at the default priority -,
 * and `sub_7BA08` calls it with those values.
 *
 * What the code does
 * ------------------
 * * `sub_7B980`.  It tests `p0 == 1 && p1 == 0xFFFF`: when it holds, it
 *   calls `sub_10D10` and `sub_12EF0` and `sub_10AE0`.
 * * `sub_7BA08`.  It calls `sub_7B980` and passes it two arguments: 1 and
 *   -1.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x0088B104 on.  The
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
extern char g_101B9E70[];
extern void sub_10AE0(unsigned long long);
extern void sub_10D10(unsigned long long);
extern void sub_12EF0(unsigned long long);
void sub_7B980(int p0, int p1);
void sub_7BA08(void);
}

extern "C" void sub_7B980(int p0, int p1)
{
    if (p0 == 1 && p1 == 0xFFFF) {
        sub_10D10(((unsigned long long)(unsigned int)g_101B9E70 + 0x18));
        sub_12EF0(((unsigned long long)(unsigned int)g_101B9E70 + 8));
        sub_12EF0(((unsigned long long)(unsigned int)g_101B9E70 + 0x20));
        sub_10AE0(((unsigned long long)(unsigned int)g_101B9E70 + 2));
    }
}

extern "C" void sub_7BA08(void)
{
    sub_7B980(1, (unsigned short)-1);
}
