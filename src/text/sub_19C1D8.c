/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter: it writes one field.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0019C1D8
 * Extent   : 0x0019C1D8 .. 0x0019C1E8 (16 bytes, 4 instructions)
 * Package  : NPUA80965 v01.00, at 0x001AD628 .. 0x001AD638
 *            (the second build; the same source matches there too)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on both builds**.  The 16 bytes at 0x0019C1D8
 *            on the disc and at 0x001AD628 in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of each build:
 *
 *     python tools/verify_bodies.py --tsv gate.tsv sub_19C1D8.c
 *     disc: match: 16 bytes at 0x19C1D8
 *     package: match: 16 bytes at 0x1AD628
 *
 * What the code does
 * ------------------
 * It sets the bits 0x100 of the 32-bit field at 0xE2C of the object its
 * first argument points to.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no link step either.  The start is in
 * the module descriptor; the extent ends at the return, and every byte of
 * it is compared.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the leaf's values sit
 *   in the registers the renaming pass gives them, and the same source
 *   without the flag fails (docs/COMPILER.md, the link register).
 * * The types.  The widths of the loads and stores are the code's.  A
 *   structure is written only to reach the field: a compound assignment
 *   through a cast computes the address first (`addi`, `clrldi`), and a
 *   member access gives the retail form; its padding is the offset, not a
 *   known layout.
 * * The name.  `sub_19C1D8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct flags {
    char pad[3628];
    unsigned int flags;
};

void sub_19C1D8(struct flags *object)
{
    object->flags |= 0x100;
}
