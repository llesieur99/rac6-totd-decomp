/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_3A290`
 * Address  : 0x0003A290
 * Extent   : 0x0003A290 .. 0x0003A308 (120 bytes, 30 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_10FC0`, at 0x00010FC0 (disc)
 * Callee   : `sub_118A0`, at 0x000118A0 (disc)
 * Callee   : `sub_12790`, at 0x00012790 (disc)
 * Callee   : `sub_12A50`, at 0x00012A50 (disc)
 * Callee   : `sub_12EC0`, at 0x00012EC0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00889E24, 0x00889E28 (disc),
 *            the slots of the two TOC entries it reads
 * Function : `sub_3A308`, at 0x0003A308 (disc), its descriptor at 0x0085ACF0
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 120 bytes at
 *            0x0003A290 are reproduced, the linked TOC entries hold what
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_3A290.cpp
 *     disc: match: 120 bytes at 0x3A290, and its TOC entries at 0x889E24,
 *       0x889E28, and its strings at 0x10006110
 *
 * What the code does
 * ------------------
 * It calls `sub_118A0` and passes it its first argument. It then calls
 * `sub_12A50` and passes it three arguments: its first argument; 0; and
 * 0. It then calls `sub_10FC0` and passes it two arguments: its first
 * argument and 0. It then calls `sub_12EC0` and passes it three
 * arguments: its first argument; the string `"credits_exit"`; and the
 * address of the function `sub_3A308`. It then calls `sub_12790` and
 * passes it its first argument. It returns 1.
 *
 * The extent
 * ----------
 * A frame and five calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC ------- The function reads two entries of the TOC, the first
 * time with `lwz r5,-0x6110(r2)`; they follow each other, but the code
 * first reads them in another order than the disc lays them.  The
 * compiler writes a file's entries in the order of their first use, so
 * another function of the game's file reads one of them first, or the
 * compiler's order of their first use is not the code's.  The base is the
 * module descriptor's for this function - one of the disc's three - and
 * the gate checks it; each slot is the base plus a displacement of the
 * code, the `Slots` line.  The gate compiles the file to the compiler's
 * assembly, gives each entry (`.tc32`) a section of its own, and links
 * each at the slot of the `Slots` line that holds its value on the disc,
 * one slot each; the SDK's linker computes the displacements from the
 * base, which it takes 0x8000 past the start of the output's `.got`.  The
 * bytes of the entries are compared too: an entry that holds the address
 * of a function holds its descriptor's - the function's name - and the
 * link places the name at the descriptor the disc has for it, the
 * `Function` line; the gate checks that this descriptor's first word is
 * the function's code and its second a TOC base; an entry that holds the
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
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The function whose address the code takes.  Its type is not known:
 *   `void (void)` is written, and the address of a function is the same
 *   whatever its type.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_3A290` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" {
extern void sub_3A308(void);
extern void sub_10FC0(int, int);
extern void sub_118A0(int);
extern void sub_12790(int);
extern void sub_12A50(int, int, int);
extern void sub_12EC0(int, const char *, unsigned int);
}

extern "C" int sub_3A290(int p0)
{
    sub_118A0(p0);
    sub_12A50(p0, 0, 0);
    sub_10FC0(p0, 0);
    sub_12EC0(p0, "credits_exit", (unsigned int)sub_3A308);
    sub_12790(p0);
    return 1;
}
