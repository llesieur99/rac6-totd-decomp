/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0066EAC8
 * Extent   : 0x0066EAC8 .. 0x0066EB44 (124 bytes, 31 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_668730`, at 0x00668730 (disc)
 * Callee   : `sub_668BF8`, at 0x00668BF8 (disc)
 * Callee   : `sub_669F58`, at 0x00669F58 (disc)
 * Callee   : `sub_66A160`, at 0x0066A160 (disc)
 * Callee   : `sub_66DAD0`, at 0x0066DAD0 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A9EFC (disc), the TOC entry it reads
 * Strings  : 0x1002AE10 (disc), the file's string literals
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 124 bytes at
 *            0x0066EAC8 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008A9EFC and the linked strings are
 *            the disc's bytes at 0x1002AE10.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_66EAC8.c
 *     disc: match: 124 bytes at 0x66EAC8, and its TOC entries at 0x8A9EFC,
 *       and its strings at 0x1002AE10
 *
 * What the code does
 * ------------------
 * It calls `sub_66DAD0` and passes it three arguments: its first
 * argument; 1; and 5. It then calls `sub_668BF8` and passes it three
 * arguments: its first argument; the string `"next"`; and 4. It then
 * calls `sub_669F58` and passes it two arguments: its first argument and
 * -0x2711. It then calls `sub_66A160` and passes it two arguments: its
 * first argument and 1. It then calls `sub_668730` and passes it its
 * first argument. It returns 3.
 *
 * The extent
 * ----------
 * A frame and five calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r4,-0x5F60(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds the address of a string is
 * relocated to the literal of the source, which the compiler writes with
 * the file's other strings, each on eight bytes, in the order of their
 * first use; the link places them at 0x1002AE10, the `Strings` line, and
 * the gate compares their bytes with the disc's.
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_66EAC8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_668730(int);
extern void sub_668BF8(int, char *, int);
extern void sub_669F58(int, int);
extern void sub_66A160(int, int);
extern void sub_66DAD0(int, int, int);

int sub_66EAC8(int p0)
{
    sub_66DAD0(p0, 1, 5);
    sub_668BF8(p0, "next", 4);
    sub_669F58(p0, -0x2711);
    sub_66A160(p0, 1);
    sub_668730(p0);
    return 3;
}
