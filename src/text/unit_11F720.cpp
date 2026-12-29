/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_11F750` calls `sub_11F720`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_11F720`
 * Address  : 0x0011F720
 * Extent   : 0x0011F720 .. 0x0011F750 (48 bytes, 12 instructions)
 * Symbol   : `sub_11F750`
 * Address  : 0x0011F750
 * Extent   : 0x0011F750 .. 0x0011F754 (4 bytes, 1 instructions)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x00891A78 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 52 bytes of the
 *            two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x00891A78.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_11F720.cpp
 *     disc: match: 48 bytes at 0x11F720, and its TOC entries at 0x891A78
 *     disc: match: 4 bytes at 0x11F750, and its TOC entries at 0x891A78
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
 * * `sub_11F720`.  It writes four fields.
 * * `sub_11F750`.  It forwards its arguments and return value to
 *   `sub_11F720` with a single relative branch.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x00891A78 on.  The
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
 * * The aliasing rule.  `-fno-strict-aliasing` is the file's: the same
 *   file without it fails (one of its two functions differs).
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

struct sub_11F720_s0;
struct sub_11F720_s1;
extern "C" {
void sub_11F720(struct sub_11F720_s1 *p0);
void sub_11F750(struct sub_11F720_s1 *p0);
}

struct sub_11F720_s0 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_11F720_s1 {
    char pad_0[0x30];
    float f_30;
};

extern "C" {
extern struct sub_11F720_s0 g_10731D00[];
}

extern "C" void sub_11F720(struct sub_11F720_s1 *p0)
{
    char *q0 = (char *)p0 + 0x14;
    p0->f_30 = 1.0f;
    *(unsigned int *)q0 = 0;
    *(unsigned char *)(q0 + 0x8) = 1;
    *(float *)(q0 + 0x4) = g_10731D00->f_b4;
}

extern "C" void sub_11F750(struct sub_11F720_s1 *p0)
{
    sub_11F720(p0);
}
