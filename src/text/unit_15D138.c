/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_15D3F0` calls `sub_15D138`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_15D138`
 * Address  : 0x0015D138
 * Extent   : 0x0015D138 .. 0x0015D140 (8 bytes, 2 instructions)
 * Symbol   : `sub_15D3F0`
 * Address  : 0x0015D3F0
 * Extent   : 0x0015D3F0 .. 0x0015D450 (96 bytes, 24 instructions)
 * Callee   : `sub_1C0518`, at 0x001C0518 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-unit-at-a-time -ffunction-sections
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_15D138.c
 *     disc: match: 8 bytes at 0x15D138
 *     disc: match: 96 bytes at 0x15D3F0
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
 * * `sub_15D138`.  It returns the 32-bit value at offset 0x10 of the
 *   object, zero-extended.
 * * `sub_15D3F0`.  It calls `sub_15D138` and passes it its first
 *   argument. It then calls `sub_1C0518` and passes it four arguments:
 *   the float field at 0x74 of its first argument; its second argument;
 *   its third argument; and the float field at 0x70 of its first
 *   argument.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (one of its two functions differs).
 * * The language.  The file is in C, though the game's own files are C++
 *   where these functions lie: the same statements in C++ give other
 *   bytes, and no C++ form that gives the disc's is known
 *   (docs/COMPILER.md, the language of the game's files).
 * * The functions one after the other.  `-fno-unit-at-a-time` is the
 *   file's: the compiler then compiles each function of the file in turn
 *   and does not use what it learns of a routine's code; the same file
 *   without it fails (one of its two functions differs): there the
 *   compiler knows that a routine only reads memory, and its caller reads
 *   before the call what the disc reads after it.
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

extern void sub_1C0518(float, char *, char *, float);
unsigned int sub_15D138(const char *object);
void sub_15D3F0(char *p0, int p1, int p2);

unsigned int sub_15D138(const char *object)
{
    return *(const unsigned int *)(object + 0x10);
}

void sub_15D3F0(char *p0, int p1, int p2)
{
    sub_15D138((const char *)p0);
    sub_1C0518(*(const float *)(p0 + 0x74),
               p1,
               p2,
               *(const float *)(p0 + 0x70));
}
