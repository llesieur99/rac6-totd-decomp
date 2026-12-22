/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls five functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006E3E28
 * Extent   : 0x006E3E28 .. 0x006E3E84 (92 bytes, 23 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_70BAD4`, at 0x006E0464 (disc)
 * Callee   : `sub_70BAF8`, at 0x006E0488 (disc)
 * Callee   : `sub_6EFFEC`, at 0x006EFFEC (disc)
 * Callee   : `sub_6F0188`, at 0x006F0188 (disc)
 * Callee   : `sub_6F01F4`, at 0x006F01F4 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AB0C8 (disc), the first of the two TOC entries it reads
 * Function : `sub_6E3F08`, at 0x006E3F08 (disc), its descriptor at 0x00880BD8
 * Function : `sub_6E4C08`, at 0x006E4C08 (disc), its descriptor at 0x00880C98
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 92 bytes at
 *            0x006E3E28 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008AB0C8.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6E3E28.c
 *     disc: match: 92 bytes at 0x6E3E28, and its TOC entries at 0x8AB0C8
 *
 * What the code does
 * ------------------
 * It calls `sub_70BAD4` and `sub_6F0188` and `sub_6F01F4` and
 * `sub_70BAF8` and `sub_6EFFEC`.
 *
 * The extent
 * ----------
 * A frame and five calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r4,-0x4D94(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes two four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a function
 * holds its descriptor's - in C, the function's name - and the link
 * places the name at the descriptor the disc has for it, the `Function`
 * line; the gate checks that this descriptor's first word is the
 * function's code and its second a TOC base.
 *
 * What is still a hypothesis
 * --------------------------
 * * The arguments of `sub_70BAD4`.  The code hands it one, more than the
 *   none its own code reads (docs/ABI.md, a routine's arity): no
 *   instruction reads what the caller wrote in `r3` before the call, and
 *   the compiler keeps no value nothing uses.
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The functions whose address the code takes.  Their types are not
 *   known: `void (void)` is written, and the address of a function is the
 *   same whatever its type.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_6E3E28` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_6E3F08(void);
extern void sub_6E4C08(void);
extern void sub_70BAD4(int);
extern void sub_70BAF8(void);
extern void sub_6EFFEC(void);
extern void sub_6F0188(int, char *);
extern void sub_6F01F4(int, char *);

void sub_6E3E28(void)
{
    sub_70BAD4((-1 & 0xFFFFFF));
    sub_6F0188(0, sub_6E3F08);
    sub_6F01F4(0, sub_6E4C08);
    sub_70BAF8();
    sub_6EFFEC();
}
