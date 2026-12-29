/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_CBC40` calls `sub_CBBF0`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_CBBF0`
 * Address  : 0x000CBBF0
 * Extent   : 0x000CBBF0 .. 0x000CBC40 (80 bytes, 20 instructions)
 * Symbol   : `sub_CBC40`
 * Address  : 0x000CBC40
 * Extent   : 0x000CBC40 .. 0x000CBCC4 (132 bytes, 33 instructions)
 * Callee   : `sub_CB688`, at 0x000CB688 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x0089040C, 0x00890410, 0x00890414, 0x00890418 (disc),
 *            the slots of the four TOC entries the file reads
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 212 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_CBBF0.cpp
 *     disc: match: 80 bytes at 0xCBBF0, and its TOC entries at 0x89040C,
 *       0x890410, 0x890414, 0x890418
 *     disc: match: 132 bytes at 0xCBC40, and its TOC entries at 0x89040C,
 *       0x890410, 0x890414, 0x890418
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
 * * `sub_CBBF0`.  It writes a value computed from the 32-bit field at 0x0
 *   of the global `g_106755B0` into the 32-bit field at 0x0 of the global
 *   `g_106755B0`. It returns a value computed from the 32-bit field at
 *   0x0 of the global `g_106755B0`.
 * * `sub_CBC40`.  It calls `sub_CB688`. It runs rounds, the first one at
 *   once, while `again0` holds after the round: each round, it calls
 *   `sub_CBBF0`, writes two fields and moves its variable on.
 *
 * The TOC
 * -------
 * The functions read four entries of the TOC; they follow each other, but
 * the code first reads them in another order than the disc lays them.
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
 *   of the functions in it is their order on the disc.  The disc lays the
 *   file's TOC entries in another order than the one in which its code
 *   first reads them; what put them in that order - another function of
 *   the game's file, or the compiler's order of their first use - is not
 *   known, and the gate places each at its slot.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  A routine of the file a caller hands more arguments than
 *   it reads - `sub_CBBF0` - takes them all: a parameter the code does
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
extern char g_106755B0[];
extern int sub_CB688(void *);
float sub_CBBF0(char *p0);
void sub_CBC40(char *p0);
}

extern "C" float sub_CBBF0(char *p0)
{
    unsigned int v0 = *(const unsigned int *)g_106755B0;
    *(unsigned int *)g_106755B0 =
        ((((v0 * 0x343FD) + 0x270000) - 0x613D) >> 1);
    return ((((float)((((v0 * 0x343FD) + 0x270000) - 0x613D) >> 8)
            * 5.9604645e-08f) * 1.5f) + 0.5f);
}

extern "C" void sub_CBC40(char *p0)
{
    int r0 = sub_CB688(p0);
    int x26 = 0;
    bool again0;
    do {
        *(unsigned int *)((p0 + x26) + 0xA4) = 0;
        float r1 = sub_CBBF0(p0);
        *(float *)((p0 + x26) + 0xAC) = r1;
        again0 = x26 != 4;
        x26 += 4;
    } while (again0);
}
