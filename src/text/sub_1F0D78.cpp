/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An accessor with a switch and one test: it returns a value it reads or
 * computes.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_1F0D78`
 * Address  : 0x001F0D78
 * Extent   : 0x001F0D78 .. 0x001F0E08 (144 bytes, 36 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00895854, 0x00895858, 0x0089585C, 0x00895860,
 *            0x00895864, 0x00895868, 0x0089586C, 0x00895870 (disc),
 *            the slots of the eight TOC entries it reads
 * Global   : `g_00840B00`, at 0x00840B00 (disc)
 * Global   : `g_101EFB20`, at 0x101EFB20 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 144 bytes at
 *            0x001F0D78 are reproduced, the linked TOC entries hold what
 *            the disc's hold at their slots and the linked strings are
 *            the disc's bytes at the addresses the entries hold.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entries
 * at their slots and the TOC base at the disc's; the code is compared
 * with the disc's bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_1F0D78.cpp
 *     disc: match: 144 bytes at 0x1F0D78, and its TOC entries at 0x895854,
 *       0x895858, 0x89585C, 0x895860, 0x895864, 0x895868, 0x89586C, 0x895870,
 *       and its strings at 0x100006C8, 0x100006D8, 0x100006E8, 0x10000700,
 *       0x10000710
 *
 * What the code does
 * ------------------
 * It tests `p0 == 0`: when it holds, it switches on a value. It returns
 * an `unsigned int`.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends with the last of
 * its blocks, after the code of every test, and every byte of it is
 * compared.
 *
 * The TOC
 * -------
 * The function reads eight entries of the TOC, the first time with
 * `lwz r9,0x5920(r2)`; they follow each other, but the code first reads
 * them in another order than the disc lays them.  The compiler writes a
 * file's entries in the order of their first use, so another function of
 * the game's file reads one of them first, or the compiler's order of
 * their first use is not the code's.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * each slot is the base plus a displacement of the code, the `Slots`
 * line.  The gate compiles the file to the compiler's assembly, gives
 * each entry (`.tc32`) a section of its own, and links each at the slot
 * of the `Slots` line that holds its value on the disc, one slot each;
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a jump
 * table is relocated to the table, which the compiler writes in the code
 * after the jump that reads it, so its words are among the bytes
 * compared; an entry that holds the address of a global is relocated to
 * the global, which the link places at its disc address; an entry that
 * holds the address of a string is relocated to the literal of the
 * source; the gate gives each literal (what a label of `.rodata` opens) a
 * section of its own too, the link places it at the address the disc's
 * entry at the slot holds, and the gate compares its bytes with the
 * disc's there.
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
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The arrays.  The code adds a sign-extended index to a base and keeps
 *   a displacement in the access: the element of an array member, which
 *   GCC adds to its base in 64 bits, where a pointer plus an integer is
 *   summed on 32 bits and extended again (`clrldi`).
 *   `struct sub_1F0D78_a0`, `struct sub_1F0D78_a1` stand for what holds
 *   the array: GCC keeps the part of a member's offset that is a multiple
 *   of 16 with the index and the rest in the displacement, so the offsets
 *   are chosen to give the disc's split (docs/COMPILER.md, an element of
 *   an array member); the array's length, and the layout around it, are
 *   not known, and `[1]` is written.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_1F0D78_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The `switch`.  The values each case holds are the code's.  The order
 *   of the cases is one that gives the disc's layout of the blocks; the
 *   values are plain numbers here, and the names the authors had for them
 *   are not known.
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
 * * The name.  `sub_1F0D78` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_1F0D78_a0 {
    char *f_0;
    char pad_4[0xC];
};
struct sub_1F0D78_a1 {
    char pad_0[0xC];
    struct sub_1F0D78_a0 a[1];
};

struct sub_1F0D78_s0;
struct sub_1F0D78_s0 {
    char pad_0[0x458];
    unsigned int f_458;
};

extern "C" {
extern struct sub_1F0D78_a1 g_00840B00;
extern struct sub_1F0D78_s0 g_101EFB20[];
}

extern "C" unsigned int sub_1F0D78(int p0)
{
    if (p0 == 0) {
        switch (g_101EFB20->f_458) {
        case 0:
            return (unsigned int)("ARMOR_NONE");
        case 1:
            return (unsigned int)("ARMOR_DURAFIBER");
        case 2:
            return (unsigned int)("ARMOR_HYPERPLATE");
        case 3:
            return (unsigned int)("ARMOR_TETRAMESH");
        case 4:
            return (unsigned int)("ARMOR_QUANTONIUM");
        }
    }
    return (unsigned int)(g_00840B00.a[p0].f_0);
}
