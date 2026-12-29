/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_45AE20` calls `sub_45AD70`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_45AD70`
 * Address  : 0x0045AD70
 * Extent   : 0x0045AD70 .. 0x0045AE20 (176 bytes, 44 instructions)
 * Symbol   : `sub_45AE20`
 * Address  : 0x0045AE20
 * Extent   : 0x0045AE20 .. 0x0045AE4C (44 bytes, 11 instructions)
 * Callee   : `sub_3A3740`, at 0x003A3740 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008A5C94, 0x008A5CB0, 0x008A5CB4, 0x008A5CB8 (disc),
 *            the slots of the four TOC entries the file reads
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 220 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_45AD70.cpp
 *     disc: match: 176 bytes at 0x45AD70, and its TOC entries at 0x8A5C94,
 *       0x8A5CB0, 0x8A5CB4, 0x8A5CB8
 *     disc: match: 44 bytes at 0x45AE20, and its TOC entries at 0x8A5C94,
 *       0x8A5CB0, 0x8A5CB4, 0x8A5CB8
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
 * * `sub_45AD70`.  It looks an entry up in a table by its handle, with a
 *   routine the compiler put in line. It tests a condition: when it
 *   holds, it calls `sub_3A3740`.
 * * `sub_45AE20`.  It writes 3 into the 32-bit field at 0x15C of the
 *   object its first argument points to; it writes the pointer at 0x130
 *   of its first argument, advanced by 0x-1 into the 32-bit field at
 *   0x164 of the object its first argument points to; it writes the float
 *   constant 1.0 into the float field at 0x168 of the object its first
 *   argument points to. It calls `sub_45AD70` and passes it two
 *   arguments: its first argument and the pointer at 0x130 of its first
 *   argument, advanced by 0x-1.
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

struct sub_45AE20_s0;
extern "C" {
void sub_45AD70(char *p0, unsigned int p1);
void sub_45AE20(struct sub_45AE20_s0 *p0);
}

struct sub_45AD70_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_45AD70_table {
    struct sub_45AD70_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

struct sub_45AD70_a0 {
    char pad_0[0x8];
    unsigned long long a[1];
};

extern "C" {
extern char g_10027BC0[];
extern char g_10027BE0[];
extern struct sub_45AD70_table g_1064FC80[];
extern void sub_3A3740(void *);
}

static inline char *sub_45AD70_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_45AD70_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" void sub_45AD70(char *p0, unsigned int p1)
{
    char *v0 =
        sub_45AD70_find(((((struct sub_45AD70_a0 *)(char *)p0)->a[p1 + 38]
                & *(const unsigned long long *)g_10027BE0)
                        >> *(const unsigned long long *)g_10027BC0));
    if (v0 != 0 && *(const unsigned int *)(v0 + 0x40) != 0) {
        sub_3A3740((void *)(*(const unsigned int *)(v0 + 0x40)));
    }
}

struct sub_45AE20_s0 {
    char pad_0[0x130];
    char *f_130;
    char pad_134[0x28];
    unsigned int f_15c;
    char pad_160[0x4];
    unsigned int f_164;
    float f_168;
};


extern "C" void sub_45AE20(struct sub_45AE20_s0 *p0)
{
    char *v0 = p0->f_130;
    p0->f_15c = 3;
    p0->f_168 = 1.0f;
    char *q0 = v0 - 0x1;
    p0->f_164 = (unsigned int)q0;
    sub_45AD70((char *)p0, (unsigned int)q0);
}
