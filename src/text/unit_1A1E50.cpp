/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_1A20E0` calls `sub_1A1E50`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_1A1E50`
 * Address  : 0x001A1E50
 * Extent   : 0x001A1E50 .. 0x001A1EE8 (152 bytes, 38 instructions)
 * Symbol   : `sub_1A20E0`
 * Address  : 0x001A20E0
 * Extent   : 0x001A20E0 .. 0x001A2160 (128 bytes, 32 instructions)
 * Callee   : `sub_128C0`, at 0x000128C0 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_BF178`, at 0x000BF178 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x00893FC8, 0x00893FCC, 0x00894018, 0x0089401C (disc),
 *            the slots of the four TOC entries the file reads
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 280 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_1A1E50.cpp
 *     disc: match: 152 bytes at 0x1A1E50, and its TOC entries at 0x893FC8,
 *       0x893FCC, 0x894018, 0x89401C
 *     disc: match: 128 bytes at 0x1A20E0, and its TOC entries at 0x893FC8,
 *       0x893FCC, 0x894018, 0x89401C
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
 * * `sub_1A1E50`.  It looks an entry up in a table by its handle, with a
 *   routine the compiler put in line. It tests `v0 != 0`: when it holds,
 *   it calls `sub_128C0` and writes one field.
 * * `sub_1A20E0`.  It calls `sub_BF178` and `sub_14000`. It tests
 *   `r1 != 0`: when it holds, it calls `sub_1A1E50`.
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
 * * The aliasing rule.  `-fno-strict-aliasing` is the file's: the same
 *   file without it fails (one of its two functions differs).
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

struct sub_1A1E50_s0;
extern "C" {
extern char g_10731DA0[];
extern unsigned char sub_14000(void *, void *, float);
extern void sub_BF178(void *);
void sub_1A1E50(struct sub_1A1E50_s0 *p0);
void sub_1A20E0(char *p0);
}

struct sub_1A1E50_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_1A1E50_table {
    struct sub_1A1E50_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

struct sub_1A1E50_s0 {
    char pad_0[0x14];
    unsigned int f_14;
    char pad_18[0x7D8];
    unsigned int f_7f0;
};

extern "C" {
extern struct sub_1A1E50_table g_1064FC80[];
extern void sub_128C0(unsigned int, void *, float, int);
}

static inline char *sub_1A1E50_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_1A1E50_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" void sub_1A1E50(struct sub_1A1E50_s0 *p0)
{
    char *v0 = sub_1A1E50_find(p0->f_7f0);
    if (v0 != 0) {
        sub_128C0(p0->f_14, v0, 0.05f, 1);
        p0->f_7f0 = 0;
    }
}

extern "C" void sub_1A20E0(char *p0)
{
    sub_BF178(p0);
    char *q0 = p0 + 0x7F4;
    unsigned char r1 = sub_14000(g_10731DA0, q0, 1.0f);
    if (r1 != 0) {
        sub_1A1E50((struct sub_1A1E50_s0 *)p0);
    }
}
