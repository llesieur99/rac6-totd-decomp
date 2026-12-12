/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of 21 calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0066E3A8
 * Extent   : 0x0066E3A8 .. 0x0066E544 (412 bytes, 103 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_668BF8`, at 0x00668BF8 (disc)
 * Callee   : `sub_668E50`, at 0x00668E50 (disc)
 * Callee   : `sub_6690D0`, at 0x006690D0 (disc)
 * Callee   : `sub_6698E0`, at 0x006698E0 (disc)
 * Callee   : `sub_669B08`, at 0x00669B08 (disc)
 * Callee   : `sub_669C20`, at 0x00669C20 (disc)
 * Callee   : `sub_66A160`, at 0x0066A160 (disc)
 * Callee   : `sub_66A308`, at 0x0066A308 (disc)
 * Callee   : `sub_66B738`, at 0x0066B738 (disc)
 * Callee   : `sub_66BE88`, at 0x0066BE88 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A9EC0, 0x008A9EC4, 0x008A9EC8, 0x008A9ECC,
 *            0x008A9ED0, 0x008A9ED4, 0x008A9ED8, 0x008A9EDC,
 *            0x008A9EE0, 0x008A9EE4, 0x008A9EE8 (disc),
 *            the slots of the eleven TOC entries it reads
 * Global   : `g_00840D48`, at 0x00840D48 (disc)
 * Global   : `g_00840D78`, at 0x00840D78 (disc)
 * Function : `sub_66F828`, at 0x0066F828 (disc), its descriptor at 0x0087DF40
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 412 bytes at
 *            0x0066E3A8 are reproduced, the linked TOC entries hold what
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_66E3A8.c
 *     disc: match: 412 bytes at 0x66E3A8, and its TOC entries at 0x8A9EC0,
 *       0x8A9EC4, 0x8A9EC8, 0x8A9ECC, 0x8A9ED0, 0x8A9ED4, 0x8A9ED8, 0x8A9EDC,
 *       0x8A9EE0, 0x8A9EE4, 0x8A9EE8, and its strings at 0x1001BC68,
 *       0x1001BDC8, 0x1002AC50, 0x1002AC70, 0x1002ADC8, 0x1002ADD0,
 *       0x1002ADE0, 0x1002ADF0
 *
 * What the code does
 * ------------------
 * It calls `sub_668BF8` and passes it three arguments: its first
 * argument; the string `"_G"`; and 2. It then calls `sub_66A160` and
 * passes it two arguments: its first argument and -0x2711. It then calls
 * `sub_66BE88` and passes it four arguments: its first argument; 0; the
 * address of the global `g_00840D78`; and 0. It then calls `sub_668BF8`
 * and passes it three arguments: its first argument; the string
 * `"_VERSION"`; and 8. It then calls `sub_668BF8` and passes it three
 * arguments: its first argument; the string `"Lua 5.0.2"`; and 9. It then
 * calls `sub_669B08` and passes it two arguments: its first argument and
 * -3. It then calls `sub_668BF8` and passes it three arguments: its first
 * argument; the string `"newproxy"`; and 8. It then calls `sub_6690D0`
 * and passes it its first argument. It then calls `sub_66A160` and passes
 * it two arguments: its first argument and -1. It then calls `sub_6698E0`
 * and passes it two arguments: its first argument and -2. It then calls
 * `sub_668BF8` and passes it three arguments: its first argument; the
 * string `"__mode"`; and 6. It then calls `sub_668BF8` and passes it
 * three arguments: its first argument; the string `"k"`; and 1. It then
 * calls `sub_669B08` and passes it two arguments: its first argument and
 * -3. It then calls `sub_668E50` and passes it three arguments: its first
 * argument; the address of the function `sub_66F828`; and 1. It then
 * calls `sub_669B08` and passes it two arguments: its first argument and
 * -3. It then calls `sub_669B08` and passes it two arguments: its first
 * argument and -1. It then calls `sub_66BE88` and passes it four
 * arguments: its first argument; the string `"coroutine"`; the address of
 * the global `g_00840D48`; and 0. It then calls `sub_6690D0` and passes
 * it its first argument. It then calls `sub_66B738` and passes it two
 * arguments: its first argument and the string `"_LOADED"`. It then calls
 * `sub_66A308` and passes it two arguments: its first argument and -2. It
 * then calls `sub_669C20` and passes it two arguments: its first argument
 * and -0x2711. It returns 0.
 *
 * The extent
 * ----------
 * A frame and 21 calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads eleven entries of the TOC, the first time with
 * `lwz r4,-0x5F9C(r2)`; they follow each other, but the code first reads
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
 * an entry that holds the address of a function holds its descriptor's -
 * in C, the function's name - and the link places the name at the
 * descriptor the disc has for it, the `Function` line; the gate checks
 * that this descriptor's first word is the function's code and its second
 * a TOC base; an entry that holds the address of a string is relocated to
 * the literal of the source; the gate gives each literal (what a label of
 * `.rodata` opens) a section of its own too, the link places it at the
 * address the disc's entry at the slot holds, and the gate compares its
 * bytes with the disc's there.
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
 * * The globals.  Their types are not known: each is reached as bytes,
 *   and no structure is invented for any.  `g_` and the address on the
 *   disc make their aliases.
 * * The function whose address the code takes.  Its type is not known:
 *   `void (void)` is written, and the address of a function is the same
 *   whatever its type.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_66E3A8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern char g_00840D48[];
extern char g_00840D78[];
extern void sub_66F828(void);
extern void sub_668BF8(int, char *, int);
extern void sub_668E50(int, char *, int);
extern void sub_6690D0(int);
extern void sub_6698E0(int, int);
extern void sub_669B08(int, int);
extern void sub_669C20(int, int);
extern void sub_66A160(int, int);
extern void sub_66A308(int, int);
extern void sub_66B738(int, char *);
extern void sub_66BE88(int, char *, char *, int);

int sub_66E3A8(int p0)
{
    sub_668BF8(p0, "_G", 2);
    sub_66A160(p0, -0x2711);
    sub_66BE88(p0, 0, g_00840D78, 0);
    sub_668BF8(p0, "_VERSION", 8);
    sub_668BF8(p0, "Lua 5.0.2", 9);
    sub_669B08(p0, -3);
    sub_668BF8(p0, "newproxy", 8);
    sub_6690D0(p0);
    sub_66A160(p0, -1);
    sub_6698E0(p0, -2);
    sub_668BF8(p0, "__mode", 6);
    sub_668BF8(p0, "k", 1);
    sub_669B08(p0, -3);
    sub_668E50(p0, sub_66F828, 1);
    sub_669B08(p0, -3);
    sub_669B08(p0, -1);
    sub_66BE88(p0, "coroutine", g_00840D48, 0);
    sub_6690D0(p0);
    sub_66B738(p0, "_LOADED");
    sub_66A308(p0, -2);
    sub_669C20(p0, -0x2711);
    return 0;
}
