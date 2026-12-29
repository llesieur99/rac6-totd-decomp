/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: `sub_17ADB0` calls `sub_17AD10`;
 * `sub_17ADB0` calls `sub_17AD60`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_17AD10`
 * Address  : 0x0017AD10
 * Extent   : 0x0017AD10 .. 0x0017AD5C (76 bytes, 19 instructions)
 * Symbol   : `sub_17AD60`
 * Address  : 0x0017AD60
 * Extent   : 0x0017AD60 .. 0x0017ADAC (76 bytes, 19 instructions)
 * Symbol   : `sub_17ADB0`
 * Address  : 0x0017ADB0
 * Extent   : 0x0017ADB0 .. 0x0017ADD0 (32 bytes, 8 instructions)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x00893118, 0x00893124, 0x0089312C, 0x008931AC (disc),
 *            the slots of the four TOC entries the file reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 184 bytes of
 *            the three functions are reproduced at their addresses, and
 *            the linked TOC entries hold what the disc's hold at their
 *            slots.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries at their slots and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_17AD10.cpp
 *     disc: match: 76 bytes at 0x17AD10, and its TOC entries at 0x893118,
 *       0x893124, 0x89312C, 0x8931AC
 *     disc: match: 76 bytes at 0x17AD60, and its TOC entries at 0x893118,
 *       0x893124, 0x89312C, 0x8931AC
 *     disc: match: 32 bytes at 0x17ADB0, and its TOC entries at 0x893118,
 *       0x893124, 0x89312C, 0x8931AC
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
 * * `sub_17AD10`.  It calls `sub_11230` and passes it five arguments: the
 *   32-bit field at 0x14 of its first argument; the pointer at 0x40 of
 *   the object pointed to by the pointer at 0x54 of the object pointed to
 *   by the pointer at 0x14 of its first argument, advanced by 0x1E0; the
 *   float constant 0.0; the float constant 0.7; and the float constant
 *   0.1. It returns 15.
 * * `sub_17AD60`.  It calls `sub_11230` and passes it five arguments: the
 *   32-bit field at 0x14 of its first argument; the pointer at 0x40 of
 *   the object pointed to by the pointer at 0x54 of the object pointed to
 *   by the pointer at 0x14 of its first argument, advanced by 0x40; the
 *   float constant 0.0; the float constant 1.0; and the float constant
 *   0.1. It returns 2.
 * * `sub_17ADB0`.  It tests `*(const unsigned int *)(p0 + 0x804) == 0`:
 *   when it holds, it calls `sub_17AD10`; otherwise it calls
 *   `sub_17AD60`.
 *
 * The TOC
 * -------
 * The functions read four entries of the TOC; they do not follow each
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
 *   it fails (two of its three functions differ).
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

extern "C" {
extern void sub_11230(void *, void *, float, float, float);
int sub_17AD10(char *p0);
int sub_17AD60(char *p0);
void sub_17ADB0(char *p0);
}

extern "C" int sub_17AD10(char *p0)
{
    char *v0 = *(char *const *)(p0 + 0x14);
    char *v1 = *(char *const *)(v0 + 0x54);
    char *v2 = *(char *const *)(v1 + 0x40);
    char *q0 = v2 + 0x1E0;
    sub_11230(v0, q0, 0.0f, 0.7f, 0.1f);
    return 0xF;
}

extern "C" int sub_17AD60(char *p0)
{
    char *v0 = *(char *const *)(p0 + 0x14);
    char *v1 = *(char *const *)(v0 + 0x54);
    char *v2 = *(char *const *)(v1 + 0x40);
    char *q0 = v2 + 0x40;
    sub_11230(v0, q0, 0.0f, 1.0f, 0.1f);
    return 2;
}

extern "C" void sub_17ADB0(char *p0)
{
    if (*(const unsigned int *)(p0 + 0x804) == 0) {
        sub_17AD10(p0);
    } else {
        sub_17AD60(p0);
    }
}
