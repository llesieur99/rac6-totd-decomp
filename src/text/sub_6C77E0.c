/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls `sub_83968C`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006C77E0
 * Extent   : 0x006C77E0 .. 0x006C7828 (72 bytes, 18 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_83968C`, at 0x0083968C (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AA8A0 (disc), the first of the two TOC entries it reads
 * Function : `sub_6C7E00`, at 0x006C7E00 (disc), its descriptor at 0x0087FCE8
 * Strings  : 0x1002C868 (disc), the file's string literals
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 72 bytes at
 *            0x006C77E0 are reproduced, the linked TOC entries hold what
 *            the disc's hold at 0x008AA8A0 and the linked strings are the
 *            disc's bytes at 0x1002C868.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callee at
 * its retail address, its TOC entries at the slot and the TOC base at the
 * disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6C77E0.c
 *     disc: match: 72 bytes at 0x6C77E0, and its TOC entries at 0x8AA8A0,
 *       and its strings at 0x1002C868
 *
 * What the code does
 * ------------------
 * It calls `sub_83968C` and passes it seven arguments: the address 0x8
 * bytes into its first argument; the address of the function
 * `sub_6C7E00`; its first argument; 0x3E9; 0x4000; 0; and the string
 * `"Auto Load Thread"`.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callee is placed at the address the disc's own `bl` names, and the link
 * step applies the SDK's call rule.  `sub_83968C` is not a function of
 * the game but the import stub of a system library's function: the call
 * goes through it, and the link step writes the TOC restore after the
 * call, as the disc has it (docs/ABI.md, the stub groups and the import
 * stubs).
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r9,-0x55B8(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes two four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a function
 * holds its descriptor's - in C, the function's name - and the link
 * places the name at the descriptor the disc has for it, the `Function`
 * line; the gate checks that this descriptor's first word is the
 * function's code and its second a TOC base; an entry that holds the
 * address of a string is relocated to the literal of the source, which
 * the compiler writes with the file's other strings, each on eight bytes,
 * in the order of their first use; the link places them at 0x1002C868,
 * the `Strings` line, and the gate compares their bytes with the disc's.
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
 * * The function whose address the code takes.  Its type is not known:
 *   `void (void)` is written, and the address of a function is the same
 *   whatever its type.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_6C77E0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_6C7E00(void);
extern void sub_83968C(char *, char *, char *, int, int, int, char *);

void sub_6C77E0(char *p0)
{
    char *q0 = p0 + 0x8;
    sub_83968C(q0, sub_6C7E00, p0, 0x3E9, 0x4000, 0, "Auto Load Thread");
}
