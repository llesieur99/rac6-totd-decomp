/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_581B8` calls `sub_57DC0`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_57DC0`
 * Address  : 0x00057DC0
 * Extent   : 0x00057DC0 .. 0x00057DE8 (40 bytes, 10 instructions)
 * Symbol   : `sub_581B8`
 * Address  : 0x000581B8
 * Extent   : 0x000581B8 .. 0x00058220 (104 bytes, 26 instructions)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x0088A314, 0x0088A31C, 0x0088A328 (disc),
 *            the slots of the three TOC entries the file reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-unit-at-a-time -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 144 bytes of
 *            the two functions are reproduced at their addresses, and the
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_57DC0.c
 *     disc: match: 40 bytes at 0x57DC0, and its TOC entries at 0x88A314,
 *       0x88A31C, 0x88A328
 *     disc: match: 104 bytes at 0x581B8, and its TOC entries at 0x88A314,
 *       0x88A31C, 0x88A328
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
 * * `sub_57DC0`.  It reads the pointer at 0x10 of the object its first
 *   argument points to, takes the entry 0x38 bytes into what it points
 *   to, and returns the pointer at 0x0 of that entry when the 32-bit
 *   field at 0x8 of the entry is 1337; otherwise it returns 0.
 * * `sub_581B8`.  It calls `sub_57DC0` and passes it its first argument.
 *   It copies the float field at 0x0 of the object the first call returns
 *   to the float field at 0x14 of the object its first argument points
 *   to. It then calls `sub_11230` and passes it five arguments: the
 *   32-bit field at 0x14 of the object pointed to by the pointer at 0x10
 *   of its first argument; the pointer at 0x40 of the object pointed to
 *   by the pointer at 0x54 of the object pointed to by the pointer at
 *   0x14 of the object pointed to by the pointer at 0x10 of its first
 *   argument, advanced by 0x120; the float constant 0.0; the float
 *   constant 0.75; and the float constant 0.1.
 *
 * The TOC
 * -------
 * The functions read three entries of the TOC; they do not follow each
 * other.  The compiler writes a file's entries in the order of their
 * first use, function after function, so other functions of the game's
 * file read the entries between them first.  The gate compiles the file
 * to the compiler's assembly, gives each entry a section of its own and
 * places it at the slot whose entry holds the same value on the disc, and
 * compares the linked entries with the disc's; each one holds the address
 * of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (both its functions differ).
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
 *   of the functions in it is their order on the disc.  Those other
 *   functions read first the TOC entries that lie between these
 *   functions'; the gate places the file's own entries at their slots.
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

extern void sub_11230(char *, char *, float, float, float);
void *sub_57DC0(const char *object);
void sub_581B8(char *p0);

void *sub_57DC0(const char *object)
{
    const char *entry = *(const char *const *)(object + 0x10) + 0x38;

    if (*(const int *)(entry + 0x8) == 1337)
        return *(void *const *)entry;
    return 0;
}

void sub_581B8(char *p0)
{
    char *r0 = sub_57DC0((const char *)p0);
    char *v0 = *(char *const *)(p0 + 0x10);
    char *v1 = *(char *const *)(v0 + 0x14);
    char *v2 = *(char *const *)(v1 + 0x54);
    char *v3 = *(char *const *)(v2 + 0x40);
    char *q0 = v3 + 0x120;
    *(float *)(p0 + 0x14) = *(const float *)r0;
    sub_11230(v1, q0, 0.0f, 0.75f, 0.1f);
}
