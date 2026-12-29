/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_1E1298` calls `sub_1E1120`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_1E1120`
 * Address  : 0x001E1120
 * Extent   : 0x001E1120 .. 0x001E11A8 (136 bytes, 34 instructions)
 * Symbol   : `sub_1E1298`
 * Address  : 0x001E1298
 * Extent   : 0x001E1298 .. 0x001E12B8 (32 bytes, 8 instructions)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008954A8 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 168 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x008954A8.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_1E1120.cpp
 *     disc: match: 136 bytes at 0x1E1120, and its TOC entries at 0x8954A8
 *     disc: match: 32 bytes at 0x1E1298, and its TOC entries at 0x8954A8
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
 * * `sub_1E1120`.  It looks an entry up in a table by its handle, with a
 *   routine the compiler put in line. It tests `v0 != 0`: when it holds,
 *   it returns a value; otherwise it returns `0`. It returns an
 *   `unsigned int`.
 * * `sub_1E1298`.  It tests `*(const unsigned int *)(p0 + 0x54) != -1`:
 *   when it holds, it calls `sub_1E1120` and returns `r0`; otherwise it
 *   returns `0`. It returns an `unsigned int`.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x008954A8 on.  The
 * compiler writes the entries of a file in the order of their first use,
 * and the link lays them one after the other from the slot; the disc's
 * entries follow each other the same way, and each one holds the address
 * of what the code names.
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
unsigned int sub_1E1120(char *p0, unsigned int p1);
unsigned int sub_1E1298(char *p0);
}

struct sub_1E1120_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_1E1120_table {
    struct sub_1E1120_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

struct sub_1E1120_a0 {
    unsigned long long a[1];
};

extern "C" {
extern char g_10027BC0[];
extern char g_10027BE0[];
extern struct sub_1E1120_table g_1064FC80[];
}

static inline char *sub_1E1120_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_1E1120_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" unsigned int sub_1E1120(char *p0, unsigned int p1)
{
    char *v0 =
        sub_1E1120_find(((((struct sub_1E1120_a0 *)(char *)p0)->a[p1 + 4]
                & *(const unsigned long long *)g_10027BE0)
                        >> *(const unsigned long long *)g_10027BC0));
    if (v0 != 0) {
        return *(const unsigned int *)(v0 + 0x40);
    } else {
        return 0;
    }
}

extern "C" unsigned int sub_1E1298(char *p0)
{
    if (*(const unsigned int *)(p0 + 0x54) != -1) {
        unsigned int r0 = sub_1E1120(p0, *(const unsigned int *)(p0 + 0x54));
        return r0;
    } else {
        return 0;
    }
}
