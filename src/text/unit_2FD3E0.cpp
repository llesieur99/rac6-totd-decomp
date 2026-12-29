/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_2FD410` calls `sub_2FD3E0`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_2FD3E0`
 * Address  : 0x002FD3E0
 * Extent   : 0x002FD3E0 .. 0x002FD40C (44 bytes, 11 instructions)
 * Symbol   : `sub_2FD410`
 * Address  : 0x002FD410
 * Extent   : 0x002FD410 .. 0x002FD458 (72 bytes, 18 instructions)
 * Callee   : `sub_2509C8`, at 0x002509C8 (disc)
 * Callee   : `sub_252C88`, at 0x00252C88 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 116 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_2FD3E0.cpp
 *     disc: match: 44 bytes at 0x2FD3E0
 *     disc: match: 72 bytes at 0x2FD410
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
 * * `sub_2FD3E0`.  It calls `sub_2509C8` and passes it the 32-bit field
 *   at 0x6C4 of its first argument. It returns the result of the first
 *   call.
 * * `sub_2FD410`.  It calls `sub_2FD3E0`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_252C88`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (both its functions differ).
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
extern unsigned char sub_2509C8(unsigned int);
extern void sub_252C88(unsigned int);
unsigned char sub_2FD3E0(char *p0);
void sub_2FD410(char *p0);
}

extern "C" unsigned char sub_2FD3E0(char *p0)
{
    unsigned char r0 = sub_2509C8(*(const unsigned int *)(p0 + 0x6C4));
    return r0;
}

extern "C" void sub_2FD410(char *p0)
{
    unsigned char r0 = sub_2FD3E0(p0);
    if (r0 != 0) {
        sub_252C88(*(const unsigned int *)(p0 + 0x6C4));
    }
}
