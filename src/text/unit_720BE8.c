/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_728A28` calls `sub_720BE8`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_720BE8`
 * Address  : 0x00720BE8
 * Extent   : 0x00720BE8 .. 0x00720C24 (60 bytes, 15 instructions)
 * Symbol   : `sub_728A28`
 * Address  : 0x00728A28
 * Extent   : 0x00728A28 .. 0x00728A54 (44 bytes, 11 instructions)
 * Callee   : `sub_73B500`, at 0x0073B500 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -mminimal-toc -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 104 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_720BE8.c
 *     disc: match: 60 bytes at 0x720BE8
 *     disc: match: 44 bytes at 0x728A28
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
 * * `sub_720BE8`.  It tests `v0 != 0`: when it holds, it tests again.
 * * `sub_728A28`.  It calls `sub_720BE8` and passes it two arguments: the
 *   32-bit field at 0x4 of its second argument and its first argument.
 *
 * What is still a hypothesis
 * --------------------------
 * * The compiler.  GCC 4.0.2, the compiler of the SDK's previous
 *   generation, is the file's: the same file compiled with GCC 4.1.1, the
 *   one of the game's own files, fails (docs/COMPILER.md, the second
 *   compiler; one of its two functions differs).
 * * The level.  `-O1` is the file's: the same file at `-O2` fails (both
 *   its functions differ).
 * * The TOC.  `-mminimal-toc` is the file's: the same file without it
 *   fails (both its functions differ).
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

extern void sub_73B500(char *, int);
void sub_720BE8(char *p0, int p1);
void sub_728A28(int p0, char *p1);

void sub_720BE8(char *p0, int p1)
{
    char *v0 = *(char *const *)(p0 + 0xC);
    if (v0 != 0) {
        char *v1 = *(char *const *)(v0 + 0x14);
        if (v1 != 0) {
            sub_73B500(v1, p1);
        }
    }
}

void sub_728A28(int p0, char *p1)
{
    sub_720BE8(*(const unsigned int *)(p1 + 0x4), p0);
}
