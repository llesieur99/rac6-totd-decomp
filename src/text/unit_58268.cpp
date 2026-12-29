/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_58448` calls `sub_58268`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_58268`
 * Address  : 0x00058268
 * Extent   : 0x00058268 .. 0x000582E4 (124 bytes, 31 instructions)
 * Symbol   : `sub_58448`
 * Address  : 0x00058448
 * Extent   : 0x00058448 .. 0x0005849C (84 bytes, 21 instructions)
 * Callee   : `sub_13330`, at 0x00013330 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x0088A32C, 0x0088A330, 0x0088A334, 0x0088A34C (disc),
 *            the slots of the four TOC entries the file reads
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10650288`, at 0x10650288 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 208 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_58268.cpp
 *     disc: match: 124 bytes at 0x58268, and its TOC entries at 0x88A32C,
 *       0x88A330, 0x88A334, 0x88A34C
 *     disc: match: 84 bytes at 0x58448, and its TOC entries at 0x88A32C,
 *       0x88A330, 0x88A334, 0x88A34C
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
 * * `sub_58268`.  It looks an entry up in a table by its handle, with a
 *   routine the compiler put in line. It tests `v0 != 0`: when it holds,
 *   it returns a value; otherwise it returns `0`. It returns a `void *`.
 * * `sub_58448`.  It calls `sub_58268`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_13330` and writes one field.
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
 *   of the functions in it is their order on the disc.  Those other
 *   functions read first the TOC entries that lie between these
 *   functions'; the gate places the file's own entries at their slots.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  `sub_58268` returns `void *`: each caller of the file
 *   takes its result as a pointer, and an integer converted to a pointer
 *   in the caller is tested as the integer, on which the compiler lays
 *   out the branch otherwise than the disc.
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
extern char g_10650288[];
extern void sub_13330(void *);
void *sub_58268(char *p0);
void sub_58448(char *p0);
}

struct sub_58268_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_58268_table {
    struct sub_58268_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

extern "C" {
extern char g_10027BC0[];
extern char g_10027BE0[];
extern struct sub_58268_table g_1064FC80[];
}

static inline char *sub_58268_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_58268_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" void *sub_58268(char *p0)
{
    char *v0 =
        sub_58268_find(((*(const unsigned long long *)((char *)p0 + 0x80)
                & *(const unsigned long long *)g_10027BE0)
                        >> *(const unsigned long long *)g_10027BC0));
    if (v0 != 0) {
        return (void *)(*(const unsigned int *)(v0 + 0x40));
    } else {
        return 0;
    }
}

extern "C" void sub_58448(char *p0)
{
    char *r0 = (char *)(sub_58268(p0));
    if (r0 != 0) {
        sub_13330(r0);
        *(unsigned long long *)(p0 + 0x80) =
            *(const unsigned long long *)g_10650288;
    }
}
