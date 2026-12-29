/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5C3E68`
 * Address  : 0x005C3E68
 * Extent   : 0x005C3E68 .. 0x005C3F14 (172 bytes, 43 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_7C1668`, at 0x007C1668 (disc)
 * Callee   : `sub_7C1804`, at 0x007C1804 (disc)
 * Callee   : `sub_7C6524`, at 0x007C6524 (disc)
 * Callee   : `sub_7CFF54`, at 0x007CFF54 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A8474, 0x008A8490 (disc),
 *            the slots of the two TOC entries it reads
 * Global   : `g_10690B00`, at 0x10690B00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 172 bytes at
 *            0x005C3E68 are reproduced, the linked TOC entries hold what
 *            the disc's hold at their slots and the linked strings are
 *            the disc's bytes at the addresses the entries hold.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at their slots and the TOC base
 * at the disc's; the code is compared with the disc's bytes, and so are
 * the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5C3E68.cpp
 *     disc: match: 172 bytes at 0x5C3E68, and its TOC entries at 0x8A8474,
 *       0x8A8490, and its strings at 0x10028F28
 *
 * What the code does
 * ------------------
 * It tests `g_10690B00->f_1 != 0`: when it holds, it calls `sub_7CFF54`
 * and `sub_7C6524` and `sub_7C1804` and `sub_7C1668` and writes two
 * fields.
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
 * The function reads two entries of the TOC, the first time with
 * `lwz r31,-0x79E8(r2)`; they do not follow each other.  The compiler
 * writes a file's entries in the order of their first use, so other
 * functions of the game's file read the entries between them first.  The
 * base is the module descriptor's for this function - one of the disc's
 * three - and the gate checks it; each slot is the base plus a
 * displacement of the code, the `Slots` line.  The gate compiles the file
 * to the compiler's assembly, gives each entry (`.tc32`) a section of its
 * own, and links each at the slot of the `Slots` line that holds its
 * value on the disc, one slot each; the SDK's linker computes the
 * displacements from the base, which it takes 0x8000 past the start of
 * the output's `.got`.  The bytes of the entries are compared too: an
 * entry that holds the address of a global is relocated to the global,
 * which the link places at its disc address; an entry that holds the
 * address of a string is relocated to the literal of the source; the gate
 * gives each literal (what a label of `.rodata` opens) a section of its
 * own too, the link places it at the address the disc's entry at the slot
 * holds, and the gate compares its bytes with the disc's there.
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
 * * The arguments of `sub_7CFF54`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6` is its own.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_5C3E68_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_5C3E68` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_5C3E68_s0;
struct sub_5C3E68_s0 {
    char pad_0[0x1];
    unsigned char f_1;
    char pad_2[0x20A];
    unsigned int f_20c;
    char pad_210[0x4];
    unsigned int f_214;
    unsigned int f_218;
    char pad_21c[0x4];
    unsigned int f_220;
};

extern "C" {
extern struct sub_5C3E68_s0 g_10690B00[];
extern void sub_7C1668(unsigned int, int, int);
extern void sub_7C1804(unsigned int,
                       const char *,
                       void *,
                       const char *,
                       int,
                       unsigned long long);
extern char *sub_7C6524(unsigned int, int, int, int, int, int);
extern void sub_7CFF54(unsigned int, void *);
}

extern "C" void sub_5C3E68(char *p0)
{
    if (g_10690B00->f_1 != 0) {
        g_10690B00->f_1 = 0;
        sub_7CFF54(g_10690B00->f_220, p0);
        char *r1 = sub_7C6524(g_10690B00->f_220, 0, 0, 8, 0x20, 0x20);
        g_10690B00->f_20c = (unsigned int)r1;
        sub_7C1804(g_10690B00->f_214,
                   "/",
                   r1,
                   "/",
                   0,
                   ((unsigned long long)(unsigned int)g_10690B00 + 0x218));
        sub_7C1668(g_10690B00->f_214, (int)g_10690B00->f_218, 0);
    }
}
