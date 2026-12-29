/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: `sub_65E9A8` calls `sub_65E978`;
 * `sub_65E9B8` calls `sub_65E978`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_65E978`
 * Address  : 0x0065E978
 * Extent   : 0x0065E978 .. 0x0065E9A4 (44 bytes, 11 instructions)
 * Symbol   : `sub_65E9A8`
 * Address  : 0x0065E9A8
 * Extent   : 0x0065E9A8 .. 0x0065E9B8 (16 bytes, 4 instructions)
 * Symbol   : `sub_65E9B8`
 * Address  : 0x0065E9B8
 * Extent   : 0x0065E9B8 .. 0x0065E9C8 (16 bytes, 4 instructions)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008A9C68 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_10724BDC`, at 0x10724BDC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 76 bytes of the
 *            three functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x008A9C68.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_65E978.cpp
 *     disc: match: 44 bytes at 0x65E978, and its TOC entries at 0x8A9C68
 *     disc: match: 16 bytes at 0x65E9A8, and its TOC entries at 0x8A9C68
 *     disc: match: 16 bytes at 0x65E9B8, and its TOC entries at 0x8A9C68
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
 * * `sub_65E978`.  It tests `p0 == 1 && p1 == 0xFFFF`: when it holds, it
 *   writes two fields.
 * * `sub_65E9A8`.  It calls `sub_65E978` and passes it two arguments: 0
 *   and -1.
 * * `sub_65E9B8`.  It calls `sub_65E978` and passes it two arguments: 1
 *   and -1.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x008A9C68 on.  The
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

struct sub_65E978_s0;
extern "C" {
void sub_65E978(int p0, int p1);
void sub_65E9A8(void);
void sub_65E9B8(void);
}

struct sub_65E978_s0 {
    unsigned int f_0;
    unsigned int f_4;
};

extern "C" {
extern struct sub_65E978_s0 g_10724BDC[];
}

extern "C" void sub_65E978(int p0, int p1)
{
    if (p0 == 1 && p1 == 0xFFFF) {
        g_10724BDC->f_0 = 0;
        g_10724BDC->f_4 = 0;
    }
}

extern "C" void sub_65E9A8(void)
{
    sub_65E978(0, (unsigned short)-1);
}

extern "C" void sub_65E9B8(void)
{
    sub_65E978(1, (unsigned short)-1);
}
