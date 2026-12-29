/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_2FE8B8`
 * Address  : 0x002FE8B8
 * Extent   : 0x002FE8B8 .. 0x002FE9B8 (256 bytes, 64 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_2FB8A0`, at 0x002FB8A0 (disc)
 * Callee   : `sub_4930C0`, at 0x004930C0 (disc)
 * Callee   : `sub_494158`, at 0x00494158 (disc)
 * Callee   : `sub_494348`, at 0x00494348 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x0089FE80, 0x0089FE88, 0x0089FE8C, 0x0089FE90 (disc),
 *            the slots of the four TOC entries it reads
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 256 bytes at
 *            0x002FE8B8 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at their slots and the TOC base
 * at the disc's; the code is compared with the disc's bytes, and so are
 * the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_2FE8B8.cpp
 *     disc: match: 256 bytes at 0x2FE8B8, and its TOC entries at 0x89FE80,
 *       0x89FE88, 0x89FE8C, 0x89FE90
 *
 * What the code does
 * ------------------
 * It looks an entry up in a table by its handle, with a routine the
 * compiler put in line. It calls `sub_2FB8A0`. It tests `v0 != 0`: when
 * it holds, it calls `sub_494158` and tests again.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads four entries of the TOC, the first time with
 * `lwz r7,-0xA0(r2)`; they do not follow each other.  The compiler writes
 * a file's entries in the order of their first use, so other functions of
 * the game's file read the entries between them first.  The base is the
 * module descriptor's for this function - one of the disc's three - and
 * the gate checks it; each slot is the base plus a displacement of the
 * code, the `Slots` line.  The gate compiles the file to the compiler's
 * assembly, gives each entry (`.tc32`) a section of its own, and links
 * each at the slot of the `Slots` line that holds its value on the disc,
 * one slot each; the SDK's linker computes the displacements from the
 * base, which it takes 0x8000 past the start of the output's `.got`.  The
 * bytes of the entries are compared too: an entry that holds the address
 * of a global is relocated to the global, which the link places at its
 * disc address; an entry that holds a constant is the constant itself, so
 * the literal of the source is checked bit for bit.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The language.  The file is C++, as the game's own files are where
 *   this function lies: classes and their destructors are found all
 *   around it, and the source names the executable keeps end in `.cpp`.
 *   The code does not show it: the same statements in C give the same
 *   bytes (docs/COMPILER.md, the language of the game's files).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime, and `-ffunction-sections` places the function; neither is
 *   measured on the code.
 * * The arguments of `sub_494158`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r8` is its own.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The routine in line.  `sub_2FE8B8_find` stands for a routine whose
 *   body the compiler copied into its callers, this one among them: the
 *   low half of a handle is an index in a table, and a mask made of the
 *   two differences, not a test, gives 0 when the entry holds another
 *   handle.  Written with a test, or without a routine, the same work
 *   gives other bytes (docs/COMPILER.md, an entry looked up by its
 *   handle).  The disc has no copy of the routine on its own, so its
 *   name, the types of the table and of its entries,
 *   `struct sub_2FE8B8_table` and `struct sub_2FE8B8_item`, and the
 *   fields the code does not reach are not known.
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_2FE8B8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_2FE8B8_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_2FE8B8_table {
    struct sub_2FE8B8_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

extern "C" {
extern struct sub_2FE8B8_table g_1064FC80[];
extern void sub_2FB8A0(void *);
extern int sub_4930C0(void *, void *, int);
extern char *sub_494158(void *);
extern void sub_494348(void *, void *, float, float, float);
}

static inline char *sub_2FE8B8_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_2FE8B8_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" void sub_2FE8B8(char *p0)
{
    sub_2FB8A0(p0);
    char *v0 = sub_2FE8B8_find(*(const unsigned int *)(p0 + 0x63C));
    if (v0 != 0) {
        char *v1 = *(char *const *)(p0 + 0x14);
        char *r1 = sub_494158(v1);
        char *r2 = sub_494158(v0);
        if (r1 != r2) {
            int r3 = sub_4930C0(v0, r1, 0);
            if (r3 != -1) {
                char *v2 = *(char *const *)(v0 + 0x54);
                sub_494348(v0, (void *)((r3 << 5)
                        + *(const unsigned int *)(v2
                                + 0x40)), 0.0f, 1.0f, 0.05f);
            }
        }
    }
}
