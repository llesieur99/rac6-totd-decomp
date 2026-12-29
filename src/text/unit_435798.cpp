/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_4357C0` calls `sub_435798`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_435798`
 * Address  : 0x00435798
 * Extent   : 0x00435798 .. 0x004357C0 (40 bytes, 10 instructions)
 * Symbol   : `sub_4357C0`
 * Address  : 0x004357C0
 * Extent   : 0x004357C0 .. 0x00435848 (136 bytes, 34 instructions)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008A51F0 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 176 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x008A51F0.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_435798.cpp
 *     disc: match: 40 bytes at 0x435798, and its TOC entries at 0x8A51F0
 *     disc: match: 136 bytes at 0x4357C0, and its TOC entries at 0x8A51F0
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
 * * `sub_435798`.  It tests `*(const unsigned int *)(p0 + 0x48) == 1`:
 *   when it holds, it returns `1`; otherwise it returns `0`. It returns a
 *   `bool`.
 * * `sub_4357C0`.  It looks an entry up in a table by its handle, with a
 *   routine the compiler put in line. It tests `(p1 + 0x1) > 1`: when it
 *   holds, it calls `sub_435798` and returns `r0`; otherwise it returns
 *   `0`. It returns an `int`.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x008A51F0 on.  The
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
 *   and uses.  `sub_435798` returns `void *`: each caller of the file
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

struct sub_4357C0_s0;
extern "C" {
bool sub_435798(char *p0);
int sub_4357C0(int p0, unsigned int p1);
}

extern "C" bool sub_435798(char *p0)
{
    if (*(const unsigned int *)(p0 + 0x48) == 1) {
        return 1;
    } else {
        return 0;
    }
}

struct sub_4357C0_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_4357C0_table {
    struct sub_4357C0_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

struct sub_4357C0_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};

extern "C" {
extern struct sub_4357C0_table g_1064FC80[];
}

static inline char *sub_4357C0_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_4357C0_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" int sub_4357C0(int p0, unsigned int p1)
{
    if ((p1 + 0x1) > 1) {
        struct sub_4357C0_s0 *v0 =
            (struct sub_4357C0_s0 *)(sub_4357C0_find(p1));
        int r0 = sub_435798((char *)v0->f_40);
        return r0;
    } else {
        return 0;
    }
}
