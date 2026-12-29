/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: `sub_38DD78` calls `sub_38DCF8`;
 * `sub_38DDD8` calls `sub_38DCF8`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_38DCF8`
 * Address  : 0x0038DCF8
 * Extent   : 0x0038DCF8 .. 0x0038DD78 (128 bytes, 32 instructions)
 * Symbol   : `sub_38DD78`
 * Address  : 0x0038DD78
 * Extent   : 0x0038DD78 .. 0x0038DDD8 (96 bytes, 24 instructions)
 * Symbol   : `sub_38DDD8`
 * Address  : 0x0038DDD8
 * Extent   : 0x0038DDD8 .. 0x0038DE38 (96 bytes, 24 instructions)
 * Callee   : `sub_252938`, at 0x00252938 (disc)
 * Callee   : `sub_510C20`, at 0x00510C20 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 320 bytes of
 *            the three functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_38DCF8.cpp
 *     disc: match: 128 bytes at 0x38DCF8
 *     disc: match: 96 bytes at 0x38DD78
 *     disc: match: 96 bytes at 0x38DDD8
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
 * * `sub_38DCF8`.  It calls `sub_252938` and passes it three arguments: a
 *   value computed from the address 0x10000 bytes into its first
 *   argument; 0; and 0x80. It then calls `sub_252938` and passes it three
 *   arguments: a value computed from the address 0x10000 bytes into its
 *   first argument; 0; and 0x100. It writes a value computed from the
 *   address 0x10000 bytes into its first argument into the 32-bit field
 *   at -0x7E80 of an object; it writes a value computed from the address
 *   0x10000 bytes into its first argument into the 32-bit field at
 *   -0x7E7C of an object.
 * * `sub_38DD78`.  It runs rounds, the first one at once, while
 *   `((p0 + 0x10000) - 0x8000) != x25` holds after the round: each round,
 *   it calls `sub_510C20` and moves its variable on. It calls
 *   `sub_38DCF8`.
 * * `sub_38DDD8`.  It runs rounds, the first one at once, while
 *   `((p0 + 0x10000) - 0x8000) != x25` holds after the round: each round,
 *   it calls `sub_510C20` and moves its variable on. It calls
 *   `sub_38DCF8`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (each of its functions differs).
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
 *   file without it fails (one of its three functions differs).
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
extern char *sub_252938(void *, int, int);
extern void sub_510C20(unsigned int);
void sub_38DCF8(char *p0);
void sub_38DD78(char *p0);
void sub_38DDD8(char *p0);
}

extern "C" void sub_38DCF8(char *p0)
{
    sub_252938((((char *)p0 + 0x10000) - 0x7F00), 0, 0x80);
    sub_252938((((char *)p0 + 0x10000) - 0x8000), 0, 0x100);
    *(unsigned int *)(((char *)p0 + 0x10000) - 0x7E80) =
        (unsigned int)(((char *)p0 + 0x10000) - 0x7F00);
    *(unsigned int *)(((char *)p0 + 0x10000) - 0x7E7C) =
        (unsigned int)(((char *)p0 + 0x10000) - 0x7EC0);
}

extern "C" void sub_38DD78(char *p0)
{
    int x25 = (int)p0;
    do {
        sub_510C20(x25);
        x25 += 0x10;
    } while (((p0 + 0x10000) - 0x8000) != (char *)x25);
    sub_38DCF8(p0);
}

extern "C" void sub_38DDD8(char *p0)
{
    int x25 = (int)p0;
    do {
        sub_510C20(x25);
        x25 += 0x10;
    } while (((p0 + 0x10000) - 0x8000) != (char *)x25);
    sub_38DCF8(p0);
}
