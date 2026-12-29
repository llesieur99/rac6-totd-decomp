/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_7E9A8` calls `sub_7E8F8`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_7E8F8`
 * Address  : 0x0007E8F8
 * Extent   : 0x0007E8F8 .. 0x0007E9A8 (176 bytes, 44 instructions)
 * Symbol   : `sub_7E9A8`
 * Address  : 0x0007E9A8
 * Extent   : 0x0007E9A8 .. 0x0007E9B0 (8 bytes, 2 instructions)
 * Callee   : `sub_10370`, at 0x00010370 (disc)
 * Callee   : `sub_10570`, at 0x00010570 (disc)
 * Callee   : `sub_10A60`, at 0x00010A60 (disc)
 * Callee   : `sub_7B350`, at 0x0007B350 (disc)
 * Callee   : `sub_7D820`, at 0x0007D820 (disc)
 * Callee   : `sub_1E0DE8`, at 0x001E0DE8 (disc)
 * Callee   : `sub_1E0EB0`, at 0x001E0EB0 (disc)
 * Callee   : `sub_2469C0`, at 0x002469C0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 184 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_7E8F8.cpp
 *     disc: match: 176 bytes at 0x7E8F8
 *     disc: match: 8 bytes at 0x7E9A8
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
 * * `sub_7E8F8`.  It calls `sub_7B350` and `sub_7D820` and `sub_10370`.
 *   It runs rounds while `sub_10570(l0) != 0` holds: each round, it calls
 *   `sub_1E0EB0` and `sub_1E0DE8` and `sub_10A60` and tests again.
 * * `sub_7E9A8`.  It calls `sub_7E8F8` and passes it 0.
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
 *   and uses.  A routine of the file a caller hands more arguments than
 *   it reads - `sub_7E8F8` - takes them all: a parameter the code does
 *   not read changes none of its bytes, and C++ does not let a call hand
 *   more arguments than the definition takes.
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
extern void sub_10370(void *);
extern unsigned char sub_10570(void *);
extern void sub_10A60(void *);
extern char *sub_7B350(void);
extern void sub_7D820(void *);
extern char *sub_1E0DE8(void *);
extern char *sub_1E0EB0(void *);
extern void sub_2469C0(void *);
void sub_7E8F8(int p0);
void sub_7E9A8(void);
}

extern "C" void sub_7E8F8(int p0)
{
    char l0[16];
    char *r0 = sub_7B350();
    sub_7D820(r0);
    sub_10370(l0);
    while (sub_10570(l0) != 0) {
        char *r4 = sub_1E0EB0(l0);
        char *r5 = sub_1E0DE8(r4);
        if (r5 != 0) {
            sub_2469C0(((r5 + 0x10000) - 0x3A10));
        }
        sub_10A60(l0);
    }
}

extern "C" void sub_7E9A8(void)
{
    sub_7E8F8(0);
}
