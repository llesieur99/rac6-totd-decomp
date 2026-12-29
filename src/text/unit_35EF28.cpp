/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: `sub_35EFD0` calls `sub_35EF28`;
 * `sub_35EFE0` calls `sub_35EF28`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_35EF28`
 * Address  : 0x0035EF28
 * Extent   : 0x0035EF28 .. 0x0035EFD0 (168 bytes, 42 instructions)
 * Symbol   : `sub_35EFD0`
 * Address  : 0x0035EFD0
 * Extent   : 0x0035EFD0 .. 0x0035EFE0 (16 bytes, 4 instructions)
 * Symbol   : `sub_35EFE0`
 * Address  : 0x0035EFE0
 * Extent   : 0x0035EFE0 .. 0x0035EFF0 (16 bytes, 4 instructions)
 * Callee   : `sub_24F368`, at 0x0024F368 (disc)
 * Callee   : `sub_251398`, at 0x00251398 (disc)
 * Callee   : `sub_3634E8`, at 0x003634E8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008A19B8 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_10330730`, at 0x10330730 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 200 bytes of
 *            the three functions are reproduced at their addresses, and
 *            the linked TOC entries hold what the disc's hold from
 *            0x008A19B8.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_35EF28.cpp
 *     disc: match: 168 bytes at 0x35EF28, and its TOC entries at 0x8A19B8
 *     disc: match: 16 bytes at 0x35EFD0, and its TOC entries at 0x8A19B8
 *     disc: match: 16 bytes at 0x35EFE0, and its TOC entries at 0x8A19B8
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
 * * `sub_35EF28`.  It tests `p0 == 1 && p1 == 0xFFFF`: when it holds, it
 *   calls `sub_251398` and `sub_3634E8`. It tests
 *   `p0 == 0 && p1 == 0xFFFF`: when it holds, it calls `sub_24F368`.
 * * `sub_35EFD0`.  It calls `sub_35EF28` and passes it two arguments: 0
 *   and -1.
 * * `sub_35EFE0`.  It calls `sub_35EF28` and passes it two arguments: 1
 *   and -1.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x008A19B8 on.  The
 * compiler writes the entries of a file in the order of their first use,
 * and the link lays them one after the other from the slot; the disc's
 * entries follow each other the same way, and each one holds the address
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
extern char g_10330730[];
extern void sub_24F368(unsigned long long);
extern void sub_251398(unsigned long long);
extern void sub_3634E8(unsigned long long);
void sub_35EF28(int p0, int p1);
void sub_35EFD0(void);
void sub_35EFE0(void);
}

extern "C" void sub_35EF28(int p0, int p1)
{
    if (p0 == 1 && p1 == 0xFFFF) {
        sub_251398(((unsigned long long)(unsigned int)g_10330730));
        sub_3634E8(((unsigned long long)(unsigned int)g_10330730 + 0x10));
    }
    if (p0 == 0 && p1 == 0xFFFF) {
        sub_24F368(((unsigned long long)(unsigned int)g_10330730 + 0x10));
    }
}

extern "C" void sub_35EFD0(void)
{
    sub_35EF28(0, (unsigned short)-1);
}

extern "C" void sub_35EFE0(void)
{
    sub_35EF28(1, (unsigned short)-1);
}
