/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: `sub_2CDC00` calls `sub_2CDBF8`;
 * `sub_2CDC30` calls `sub_2CDBF8`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_2CDBF8`
 * Address  : 0x002CDBF8
 * Extent   : 0x002CDBF8 .. 0x002CDC00 (8 bytes, 2 instructions)
 * Symbol   : `sub_2CDC00`
 * Address  : 0x002CDC00
 * Extent   : 0x002CDC00 .. 0x002CDC30 (48 bytes, 12 instructions)
 * Symbol   : `sub_2CDC30`
 * Address  : 0x002CDC30
 * Extent   : 0x002CDC30 .. 0x002CDC60 (48 bytes, 12 instructions)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x0089F07C (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_101B9EE8`, at 0x101B9EE8 (disc)
 * Global   : `g_101F8264`, at 0x101F8264 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 104 bytes of
 *            the three functions are reproduced at their addresses, and
 *            the linked TOC entries hold what the disc's hold from
 *            0x0089F07C.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_2CDBF8.cpp
 *     disc: match: 8 bytes at 0x2CDBF8, and its TOC entries at 0x89F07C
 *     disc: match: 48 bytes at 0x2CDC00, and its TOC entries at 0x89F07C
 *     disc: match: 48 bytes at 0x2CDC30, and its TOC entries at 0x89F07C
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
 * * `sub_2CDBF8`.  It returns the address of the global at 0x101F8264, in
 *   the writable data segment; the TOC holds that address, at 0x89F07C.
 * * `sub_2CDC00`.  It calls `sub_2CDBF8` and writes one field.
 * * `sub_2CDC30`.  It calls `sub_2CDBF8` and writes one field.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x0089F07C on.  The
 * compiler writes the entries of a file in the order of their first use,
 * and the link lays them one after the other from the slot; the disc's
 * entries follow each other the same way, and each one holds the address
 * of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (two of its three functions differ).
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
 *   file without it fails (two of its three functions differ).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  The functions view `g_101B9EE8` through two structs; one
 *   file declares an object once, so its struct has the members of both,
 *   at their offsets.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct sub_2CDC00_s0;
struct sub_2CDC00_s1;
struct sub_2CDC30_s0;
extern "C" {
extern char g_101F8264[];
char *sub_2CDBF8(void);
void sub_2CDC00(void);
void sub_2CDC30(void);
}

extern "C" char *sub_2CDBF8(void)
{
    return g_101F8264;
}

struct sub_2CDC00_s0 {
    char pad_0[0xC];
    float f_c;
};
struct sub_2CDC00_s1 {
    char pad_0[0x10FCC];
    float f_10fcc;
    float f_10fd0;
};

extern "C" {
extern struct sub_2CDC00_s1 g_101B9EE8[];
}

extern "C" void sub_2CDC00(void)
{
    struct sub_2CDC00_s0 *r0 = (struct sub_2CDC00_s0 *)sub_2CDBF8();
    r0->f_c = g_101B9EE8->f_10fd0;
}

struct sub_2CDC30_s0 {
    char pad_0[0x8];
    float f_8;
};

extern "C" {
extern struct sub_2CDC00_s1 g_101B9EE8[];
}

extern "C" void sub_2CDC30(void)
{
    struct sub_2CDC30_s0 *r0 = (struct sub_2CDC30_s0 *)sub_2CDBF8();
    r0->f_8 = g_101B9EE8->f_10fcc;
}
