/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_4F32A0` calls `sub_4F3250`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_4F3250`
 * Address  : 0x004F3250
 * Extent   : 0x004F3250 .. 0x004F32A0 (80 bytes, 20 instructions)
 * Symbol   : `sub_4F32A0`
 * Address  : 0x004F32A0
 * Extent   : 0x004F32A0 .. 0x004F32B0 (16 bytes, 4 instructions)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008A7250, 0x008A7254, 0x008A7258 (disc),
 *            the slots of the three TOC entries the file reads
 * Global   : `g_100AE9A8`, at 0x100AE9A8 (disc)
 * Global   : `g_100D5BD0`, at 0x100D5BD0 (disc)
 * Global   : `g_10617B40`, at 0x10617B40 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 96 bytes of the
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_4F3250.cpp
 *     disc: match: 80 bytes at 0x4F3250, and its TOC entries at 0x8A7250,
 *       0x8A7254, 0x8A7258
 *     disc: match: 16 bytes at 0x4F32A0, and its TOC entries at 0x8A7250,
 *       0x8A7254, 0x8A7258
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
 * static objects of a file: `sub_4F3250` constructs them when its
 * arguments are 1 and `0xFFFF` - initialise, at the default priority -,
 * and `sub_4F32A0` calls it with those values.
 *
 * What the code does
 * ------------------
 * * `sub_4F3250`.  It tests `p0 == 1 && p1 == 0xFFFF`: when it holds, it
 *   writes six fields.
 * * `sub_4F32A0`.  It calls `sub_4F3250` and passes it two arguments: 1
 *   and -1.
 *
 * The TOC
 * -------
 * The functions read three entries of the TOC; they follow each other,
 * but the code first reads them in another order than the disc lays them.
 * The compiler writes a file's entries in the order of their first use,
 * function after function, so another function of the game's file reads
 * one of them first, or the compiler's order of their first use is not
 * the code's.  The gate compiles the file to the compiler's assembly,
 * gives each entry a section of its own and places it at the slot whose
 * entry holds the same value on the disc, and compares the linked entries
 * with the disc's; each one holds the address of what the code names.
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
 *   of the functions in it is their order on the disc.  The disc lays the
 *   file's TOC entries in another order than the one in which its code
 *   first reads them; what put them in that order - another function of
 *   the game's file, or the compiler's order of their first use - is not
 *   known, and the gate places each at its slot.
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

struct sub_4F3250_s0;
struct sub_4F3250_s1;
struct sub_4F3250_s2;
extern "C" {
void sub_4F3250(int p0, int p1);
void sub_4F32A0(void);
}

struct sub_4F3250_s0 {
    char pad_0[0x154];
    unsigned int f_154;
};
struct sub_4F3250_s1 {
    char pad_0[0x424];
    unsigned int f_424;
    unsigned int f_428;
    unsigned int f_42c;
};
struct sub_4F3250_s2 {
    unsigned int f_0;
    unsigned int f_4;
    unsigned int f_8;
    unsigned int f_c;
    unsigned int f_10;
    unsigned int f_14;
};

extern "C" {
extern struct sub_4F3250_s0 g_100AE9A8[];
extern struct sub_4F3250_s1 g_100D5BD0[];
extern struct sub_4F3250_s2 g_10617B40[];
}

extern "C" void sub_4F3250(int p0, int p1)
{
    if (p0 == 1 && p1 == 0xFFFF) {
        g_10617B40->f_0 = g_100AE9A8->f_154;
        g_10617B40->f_4 = g_100D5BD0->f_424;
        g_10617B40->f_c = g_100D5BD0->f_428;
        g_10617B40->f_8 = g_100AE9A8->f_154;
        g_10617B40->f_10 = g_100AE9A8->f_154;
        g_10617B40->f_14 = g_100D5BD0->f_42c;
    }
}

extern "C" void sub_4F32A0(void)
{
    sub_4F3250(1, (unsigned short)-1);
}
