/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with two tests: it writes one field.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_366E78`
 * Address  : 0x00366E78
 * Extent   : 0x00366E78 .. 0x00366F08 (144 bytes, 36 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A1B84 (disc), the first of the three TOC entries it reads
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 144 bytes at
 *            0x00366E78 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008A1B84.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entries
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_366E78.cpp
 *     disc: match: 144 bytes at 0x366E78, and its TOC entries at 0x8A1B84
 *
 * What the code does
 * ------------------
 * It looks an entry up in a table by its handle, with a routine the
 * compiler put in line. It tests `v0 != 0`: when it holds, it tests
 * again. It writes one field. It returns an `int`.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends with the last of
 * its blocks, after the code of every test, and every byte of it is
 * compared.  Its last 4 bytes are a `nop` the assembler writes, and the
 * disc has it before the next function: the compiler aligns on eight
 * bytes a label only a branch reaches (`.p2align 3`), the function's
 * section takes that alignment, and its size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads three entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r11,0x1C64(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes three four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the leaf's values sit
 *   in the registers the renaming pass gives them, and the same source
 *   without the flag fails (docs/COMPILER.md, the link register).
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
 * * The constant.  `g_10027BC0` is in the read-only data, and 258 entries
 *   of the TOC hold its address: several files name it, so it is declared
 *   `extern`, and the code reads it at run time.  Its extent and its
 *   meaning remain unknown (docs/ABI.md, what a TOC entry holds).
 * * The constant.  `g_10027BE0` is in the read-only data, and 258 entries
 *   of the TOC hold its address: several files name it, so it is declared
 *   `extern`, and the code reads it at run time.  Its extent and its
 *   meaning remain unknown (docs/ABI.md, what a TOC entry holds).
 * * The routine in line.  `sub_366E78_find` stands for a routine whose
 *   body the compiler copied into its callers, this one among them: the
 *   low half of a handle is an index in a table, and a mask made of the
 *   two differences, not a test, gives 0 when the entry holds another
 *   handle.  Written with a test, or without a routine, the same work
 *   gives other bytes (docs/COMPILER.md, an entry looked up by its
 *   handle).  The disc has no copy of the routine on its own, so its
 *   name, the types of the table and of its entries,
 *   `struct sub_366E78_table` and `struct sub_366E78_item`, and the
 *   fields the code does not reach are not known.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_366E78_s0`, `struct sub_366E78_s1`,
 *   `struct sub_366E78_s2`, `struct sub_366E78_s3` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The globals.  Their types are not known: a global the code reaches by
 *   fields is declared as an array of the structure the code reaches,
 *   which places its first field at the global's address; `g_` and the
 *   address on the disc make their aliases.
 * * The name.  `sub_366E78` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_366E78_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_366E78_table {
    struct sub_366E78_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

struct sub_366E78_s0;
struct sub_366E78_s1;
struct sub_366E78_s2;
struct sub_366E78_s3;
struct sub_366E78_s0 {
    unsigned long long f_0;
};
struct sub_366E78_s1 {
    unsigned long long f_0;
};
struct sub_366E78_s2 {
    char pad_0[0xDA8];
    unsigned long long f_da8;
};
struct sub_366E78_s3 {
    char pad_0[0x48];
    unsigned long long f_48;
};

extern "C" {
extern struct sub_366E78_s0 g_10027BC0[];
extern struct sub_366E78_s1 g_10027BE0[];
extern struct sub_366E78_table g_1064FC80[];
}

static inline char *sub_366E78_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_366E78_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" int sub_366E78(struct sub_366E78_s2 *p0, struct sub_366E78_s3 *p1)
{
    char *v0 =
        sub_366E78_find(((p0->f_da8 & g_10027BE0->f_0) >> g_10027BC0->f_0));
    if (v0 != 0) {
        if (p1 != (struct sub_366E78_s3 *)v0) {
            return 0;
        }
    }
    p0->f_da8 = p1->f_48;
    return 1;
}
