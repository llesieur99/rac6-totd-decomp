/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An initialiser: it writes eleven fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006F4D94
 * Extent   : 0x006F4D94 .. 0x006F4DE0 (76 bytes, 19 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AB6C4 (disc), the first of the four TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 76 bytes at
 *            0x006F4D94 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008AB6C4.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entries
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6F4D94.c
 *     disc: match: 76 bytes at 0x6F4D94, and its TOC entries at 0x8AB6C4
 *
 * What the code does
 * ------------------
 * It writes eleven fields, at offsets from 0x0 to 0x2C of the object its
 * first argument points to.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends at the return,
 * and every byte of it is compared.
 *
 * The TOC
 * -------
 * The function reads four entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lfs f11,-0x478C(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes four four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds a constant is the
 * constant itself, so the literal of the source is checked bit for bit.
 *
 * What is still a hypothesis
 * --------------------------
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_6F4D94` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

void sub_6F4D94(char *p0, unsigned int p1, float f0, float f1)
{
    *(unsigned int *)p0 = p1;
    *(float *)(p0 + 0x4) = f0;
    *(float *)(p0 + 0x8) = f1;
    *(float *)(p0 + 0x10) = 0.642f;
    *(float *)(p0 + 0x14) = -0.642f;
    *(unsigned int *)(p0 + 0x18) = 0x3F800000;
    *(unsigned int *)(p0 + 0x1C) = -0x140800000;
    *(float *)(p0 + 0x20) = 1.296148f;
    *(float *)(p0 + 0x28) = -1.296148f;
    *(unsigned int *)(p0 + 0x24) = 0x3FC00000;
    *(unsigned int *)(p0 + 0x2C) = 0x3FC00000;
}
