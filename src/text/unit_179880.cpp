/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_1798C0` calls `sub_179880`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_179880`
 * Address  : 0x00179880
 * Extent   : 0x00179880 .. 0x001798BC (60 bytes, 15 instructions)
 * Symbol   : `sub_1798C0`
 * Address  : 0x001798C0
 * Extent   : 0x001798C0 .. 0x001798D0 (16 bytes, 4 instructions)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x00893108, 0x00893114, 0x00893118 (disc),
 *            the slots of the three TOC entries the file reads
 * Global   : `g_101D3660`, at 0x101D3660 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 76 bytes of the
 *            two functions are reproduced at their addresses, and the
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_179880.cpp
 *     disc: match: 60 bytes at 0x179880, and its TOC entries at 0x893108,
 *       0x893114, 0x893118
 *     disc: match: 16 bytes at 0x1798C0, and its TOC entries at 0x893108,
 *       0x893114, 0x893118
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
 * * `sub_179880`.  It tests `p0 == 1 && p1 == 0xFFFF`: when it holds, it
 *   writes four fields.
 * * `sub_1798C0`.  It calls `sub_179880` and passes it two arguments: 1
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
 *   of the functions in it is their order on the disc.  Those other
 *   functions read first the TOC entries that lie between these
 *   functions'; the gate places the file's own entries at their slots.
 * * The order of the stores.  `sub_179880` writes stores in another order
 *   than the code: the compiler's scheduler moves stores, and the source
 *   writes them in an order that gives the retail one, which need not be
 *   the authors' order.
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

struct sub_179880_s0;
extern "C" {
void sub_179880(int p0, int p1);
void sub_1798C0(void);
}

struct sub_179880_s0 {
    char pad_0[0x70];
    float f_70;
    float f_74;
    unsigned int f_78;
    float f_7c;
};

extern "C" {
extern struct sub_179880_s0 g_101D3660[];
}

extern "C" void sub_179880(int p0, int p1)
{
    if (p0 == 1 && p1 == 0xFFFF) {
        g_101D3660->f_70 = 3.0f;
        g_101D3660->f_78 = 0;
        g_101D3660->f_74 = 1.0f;
        g_101D3660->f_7c = 1.0f;
    }
}

extern "C" void sub_1798C0(void)
{
    sub_179880(1, (unsigned short)-1);
}
