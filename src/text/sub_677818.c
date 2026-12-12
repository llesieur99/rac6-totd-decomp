/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of seven calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00677818
 * Extent   : 0x00677818 .. 0x006778C4 (172 bytes, 43 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_668750`, at 0x00668750 (disc)
 * Callee   : `sub_668BF8`, at 0x00668BF8 (disc)
 * Callee   : `sub_668E50`, at 0x00668E50 (disc)
 * Callee   : `sub_669C20`, at 0x00669C20 (disc)
 * Callee   : `sub_66BE88`, at 0x0066BE88 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008AA088, 0x008AA08C, 0x008AA090, 0x008AA094,
 *            0x008AA098, 0x008AA09C (disc),
 *            the slots of the six TOC entries it reads
 * Global   : `g_00840E48`, at 0x00840E48 (disc)
 * Function : `sub_6784A0`, at 0x006784A0 (disc), its descriptor at 0x0087E1C8
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 172 bytes at
 *            0x00677818 are reproduced, the linked TOC entries hold what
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_677818.c
 *     disc: match: 172 bytes at 0x677818, and its TOC entries at 0x8AA088,
 *       0x8AA08C, 0x8AA090, 0x8AA094, 0x8AA098, 0x8AA09C, and its strings at
 *       0x1002B400, 0x1002B408, 0x1002B410
 *
 * What the code does
 * ------------------
 * It calls `sub_66BE88` and passes it four arguments: its first argument;
 * the string `"math"`; the address of the global `g_00840E48`; and 0. It
 * then calls `sub_668BF8` and passes it three arguments: its first
 * argument; the string `"pi"`; and 2. It then calls `sub_668750` and
 * passes it two arguments: its first argument and the float constant
 * 3.1415927. It then calls `sub_669C20` and passes it two arguments: its
 * first argument and -3. It then calls `sub_668BF8` and passes it three
 * arguments: its first argument; the string `"__pow"`; and 5. It then
 * calls `sub_668E50` and passes it three arguments: its first argument;
 * the address of the function `sub_6784A0`; and 0. It then calls
 * `sub_669C20` and passes it two arguments: its first argument and
 * -0x2711. It returns 1.
 *
 * The extent
 * ----------
 * A frame and seven calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads six entries of the TOC, the first time with
 * `lwz r5,-0x5DD0(r2)`; they follow each other, but the code first reads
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
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address;
 * an entry that holds a constant is the constant itself, so the literal
 * of the source is checked bit for bit; an entry that holds the address
 * of a function holds its descriptor's - in C, the function's name - and
 * the link places the name at the descriptor the disc has for it, the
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
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
 * * The function whose address the code takes.  Its type is not known:
 *   `void (void)` is written, and the address of a function is the same
 *   whatever its type.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_677818` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern char g_00840E48[];
extern void sub_6784A0(void);
extern void sub_668750(int, float);
extern void sub_668BF8(int, char *, int);
extern void sub_668E50(int, char *, int);
extern void sub_669C20(int, int);
extern void sub_66BE88(int, char *, char *, int);

int sub_677818(int p0)
{
    sub_66BE88(p0, "math", g_00840E48, 0);
    sub_668BF8(p0, "pi", 2);
    sub_668750(p0, 3.1415927f);
    sub_669C20(p0, -3);
    sub_668BF8(p0, "__pow", 5);
    sub_668E50(p0, sub_6784A0, 0);
    sub_669C20(p0, -0x2711);
    return 1;
}
