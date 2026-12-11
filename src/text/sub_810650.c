/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00810650
 * Extent   : 0x00810650 .. 0x008106C8 (120 bytes, 30 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_668BF8`, at 0x00668BF8 (disc)
 * Callee   : `sub_668E50`, at 0x00668E50 (disc)
 * Callee   : `sub_669C20`, at 0x00669C20 (disc)
 * Callee   : `sub_66BE88`, at 0x0066BE88 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008ACD98 (disc), the first of the four TOC entries it reads
 * Global   : `g_008415C0`, at 0x008415C0 (disc)
 * Function : `sub_810F68`, at 0x00810F68 (disc), its descriptor at 0x00886F90
 * Strings  : 0x100486B8 (disc), the file's string literals
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 120 bytes at
 *            0x00810650 are reproduced, the linked TOC entries hold what
 *            the disc's hold at 0x008ACD98 and the linked strings are the
 *            disc's bytes at 0x100486B8.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_810650.c
 *     disc: match: 120 bytes at 0x810650, and its TOC entries at 0x8ACD98,
 *       and its strings at 0x100486B8
 *
 * What the code does
 * ------------------
 * It calls `sub_66BE88` and passes it four arguments: its first argument;
 * the string `"debug"`; the address of the global `g_008415C0`; and 0. It
 * then calls `sub_668BF8` and passes it three arguments: its first
 * argument; the string `"_TRACEBACK"`; and 10. It then calls `sub_668E50`
 * and passes it three arguments: its first argument; the address of the
 * function `sub_810F68`; and 0. It then calls `sub_669C20` and passes it
 * two arguments: its first argument and -0x2711. It returns 1.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads four entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r5,-0x30C0(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes four four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address;
 * an entry that holds the address of a function holds its descriptor's -
 * in C, the function's name - and the link places the name at the
 * descriptor the disc has for it, the `Function` line; the gate checks
 * that this descriptor's first word is the function's code and its second
 * a TOC base; an entry that holds the address of a string is relocated to
 * the literal of the source, which the compiler writes with the file's
 * other strings, each on eight bytes, in the order of their first use;
 * the link places them at 0x100486B8, the `Strings` line, and the gate
 * compares their bytes with the disc's.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_810650` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern char g_008415C0[];
extern void sub_810F68(void);
extern void sub_668BF8(int, char *, int);
extern void sub_668E50(int, char *, int);
extern void sub_669C20(int, int);
extern void sub_66BE88(int, char *, char *, int);

int sub_810650(int p0)
{
    sub_66BE88(p0, "debug", g_008415C0, 0);
    sub_668BF8(p0, "_TRACEBACK", 0xA);
    sub_668E50(p0, sub_810F68, 0);
    sub_669C20(p0, -0x2711);
    return 1;
}
