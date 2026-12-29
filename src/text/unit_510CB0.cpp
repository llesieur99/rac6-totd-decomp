/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_510D18` calls `sub_510CB0`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_510CB0`
 * Address  : 0x00510CB0
 * Extent   : 0x00510CB0 .. 0x00510D18 (104 bytes, 26 instructions)
 * Symbol   : `sub_510D18`
 * Address  : 0x00510D18
 * Extent   : 0x00510D18 .. 0x00510D28 (16 bytes, 4 instructions)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008A74C8 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_1064FA00`, at 0x1064FA00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 120 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x008A74C8.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_510CB0.cpp
 *     disc: match: 104 bytes at 0x510CB0, and its TOC entries at 0x8A74C8
 *     disc: match: 16 bytes at 0x510D18, and its TOC entries at 0x8A74C8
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
 * static objects of a file: `sub_510CB0` constructs them when its
 * arguments are 1 and `0xFFFF` - initialise, at the default priority -,
 * and `sub_510D18` calls it with those values.
 *
 * What the code does
 * ------------------
 * * `sub_510CB0`.  It tests `p0 == 1 && p1 == 0xFFFF`: when it holds, it
 *   writes 16 fields.
 * * `sub_510D18`.  It calls `sub_510CB0` and passes it two arguments: 1
 *   and -1.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x008A74C8 on.  The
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

struct sub_510CB0_s0;
extern "C" {
void sub_510CB0(int p0, int p1);
void sub_510D18(void);
}

struct sub_510CB0_s0 {
    unsigned int f_0;
    unsigned int f_4;
    unsigned int f_8;
    unsigned int f_c;
    unsigned int f_10;
    int f_14;
    unsigned int f_18;
    unsigned int f_1c;
    unsigned int f_20;
    unsigned int f_24;
    unsigned int f_28;
    unsigned int f_2c;
    unsigned int f_30;
    unsigned int f_34;
    unsigned int f_38;
    float f_3c;
};

extern "C" {
extern struct sub_510CB0_s0 g_1064FA00[];
}

extern "C" void sub_510CB0(int p0, int p1)
{
    if (p0 == 1 && p1 == 0xFFFF) {
        g_1064FA00->f_0 = 0;
        g_1064FA00->f_4 = 0;
        g_1064FA00->f_8 = 0;
        g_1064FA00->f_c = 0;
        g_1064FA00->f_10 = 0;
        g_1064FA00->f_14 = 0;
        g_1064FA00->f_18 = 0;
        g_1064FA00->f_1c = 0;
        g_1064FA00->f_20 = 0;
        g_1064FA00->f_24 = 0;
        g_1064FA00->f_28 = 0;
        g_1064FA00->f_2c = 0;
        g_1064FA00->f_30 = 0;
        g_1064FA00->f_34 = 0;
        g_1064FA00->f_38 = 0;
        g_1064FA00->f_3c = 1.0f;
    }
}

extern "C" void sub_510D18(void)
{
    sub_510CB0(1, (unsigned short)-1);
}
