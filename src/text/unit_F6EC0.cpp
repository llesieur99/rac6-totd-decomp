/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_F6F50` calls `sub_F6EC0`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_F6EC0`
 * Address  : 0x000F6EC0
 * Extent   : 0x000F6EC0 .. 0x000F6F4C (140 bytes, 35 instructions)
 * Symbol   : `sub_F6F50`
 * Address  : 0x000F6F50
 * Extent   : 0x000F6F50 .. 0x000F6F54 (4 bytes, 1 instructions)
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 144 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_F6EC0.cpp
 *     disc: match: 140 bytes at 0xF6EC0
 *     disc: match: 4 bytes at 0xF6F50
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
 * * `sub_F6EC0`.  It calls `sub_103E0` and passes it two arguments: the
 *   address 0x28 bytes into its first argument and 0. It then calls
 *   `sub_103E0` and passes it two arguments: the address 0x34 bytes into
 *   its first argument and 0. It then calls `sub_103E0` and passes it two
 *   arguments: the address 0x38 bytes into its first argument and 0. It
 *   then calls `sub_103E0` and passes it two arguments: the address 0x2C
 *   bytes into its first argument and 0. It then calls `sub_103E0` and
 *   passes it two arguments: the address 0x30 bytes into its first
 *   argument and 0.
 * * `sub_F6F50`.  It forwards its arguments and return value to
 *   `sub_F6EC0` with a single relative branch.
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
extern void sub_103E0(void *, int);
void sub_F6EC0(char *p0);
void sub_F6F50(char *p0);
}

extern "C" void sub_F6EC0(char *p0)
{
    char *q0 = p0 + 0x28;
    sub_103E0(q0, 0);
    char *q1 = p0 + 0x34;
    sub_103E0(q1, 0);
    char *q2 = p0 + 0x38;
    sub_103E0(q2, 0);
    char *q3 = p0 + 0x2C;
    sub_103E0(q3, 0);
    char *q4 = p0 + 0x30;
    sub_103E0(q4, 0);
}

extern "C" void sub_F6F50(char *p0)
{
    sub_F6EC0(p0);
}
