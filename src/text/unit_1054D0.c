/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_1055B0` calls `sub_1054D0`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_1054D0`
 * Address  : 0x001054D0
 * Extent   : 0x001054D0 .. 0x001054F8 (40 bytes, 10 instructions)
 * Symbol   : `sub_1055B0`
 * Address  : 0x001055B0
 * Extent   : 0x001055B0 .. 0x00105624 (116 bytes, 29 instructions)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x00891258, 0x0089125C, 0x00891260 (disc),
 *            the slots of the three TOC entries the file reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-unit-at-a-time -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 156 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_1054D0.c
 *     disc: match: 40 bytes at 0x1054D0, and its TOC entries at 0x891258,
 *       0x89125C, 0x891260
 *     disc: match: 116 bytes at 0x1055B0, and its TOC entries at 0x891258,
 *       0x89125C, 0x891260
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
 * * `sub_1054D0`.  It reads the pointer at 0x10 of the object its first
 *   argument points to, takes the entry 0x68 bytes into what it points
 *   to, and returns the pointer at 0x0 of that entry when the 32-bit
 *   field at 0x8 of the entry is 1394; otherwise it returns 0.
 * * `sub_1055B0`.  It calls `sub_1054D0`. It tests
 *   `*(const unsigned int *)r0 != -1`: when it holds, it calls
 *   `sub_11230`.
 *
 * The TOC
 * -------
 * The functions read three entries of the TOC; they follow each other,
 * but the code first reads them in another order than the disc lays them.
 * The compiler writes a file's entries in the order of their first use,
 * function after function, so another function of the game's file reads
 * one of them first, or the compiler's order of their first use is not
 * the code's.  The gate compiles the file to the compiler's assembly,
 * gives each entry a section of its own and places it at the slot whose
 * entry holds the same value on the disc, and compares the linked entries
 * with the disc's; each one holds the address of what the code names.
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
 *   of the functions in it is their order on the disc.  The disc lays the
 *   file's TOC entries in another order than the one in which its code
 *   first reads them; what put them in that order - another function of
 *   the game's file, or the compiler's order of their first use - is not
 *   known, and the gate places each at its slot.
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
void *sub_1054D0(const char *object);
void sub_1055B0(char *p0);

void *sub_1054D0(const char *object)
{
    const char *entry = *(const char *const *)(object + 0x10) + 0x68;

    if (*(const int *)(entry + 0x8) == 1394)
        return *(void *const *)entry;
    return 0;
}

void sub_1055B0(char *p0)
{
    char *r0 = sub_1054D0((const char *)p0);
    char *v0 = *(char *const *)(p0 + 0x10);
    if (*(const unsigned int *)r0 != -1) {
        char *v1 = *(char *const *)(v0 + 0x14);
        char *v2 = *(char *const *)(v1 + 0x54);
        sub_11230(v1, ((*(const unsigned int *)r0 << 5)
                + *(const unsigned int *)(v2 + 0x40)), 0.0f, 1.0f, 0.1f);
    }
}
