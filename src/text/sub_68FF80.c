/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter: it writes one field.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0068FF80
 * Extent   : 0x0068FF80 .. 0x0068FF94 (20 bytes, 5 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 20 bytes at
 *            0x0068FF80 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_68FF80.c
 *     disc: match: 20 bytes at 0x68FF80
 *
 * What the code does
 * ------------------
 * It sets the bits 0x100 of the 32-bit field at 0x68 of the object
 * pointed to by the pointer at 0x14 of its first argument.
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
 * * The name.  `sub_68FF80` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct inner {
    char pad[104];
    unsigned int flags;
};

struct outer {
    char pad[20];
    struct inner *inner;
};

void sub_68FF80(const struct outer *object)
{
    object->inner->flags |= 0x100;
}
