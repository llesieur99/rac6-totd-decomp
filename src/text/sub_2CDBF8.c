/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An accessor: it returns the address of a global.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x002CDBF8
 * Extent   : 0x002CDBF8 .. 0x002CDC00 (8 bytes, 2 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x0089F07C (disc), the TOC entry it reads
 * Global   : `g_101F8264`, at 0x101F8264 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 8 bytes at
 *            0x002CDBF8 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x0089F07C.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entry
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so is the entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_2CDBF8.c
 *     disc: match: 8 bytes at 0x2CDBF8, and its TOC entries at 0x89F07C
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor, and so is the function that
 * begins right after the return: the extent is bounded on both sides.
 *
 * The TOC
 * -------
 * The function reads the TOC: `lwz r3, -0xEA4(r2)` at the start, with a
 * displacement of -0xEA4 from r2.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  The compiler writes one
 * four-byte entry (`.tc32`) for the file, the link puts it at the slot,
 * and the SDK's linker computes the displacement from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entry are compared too: the entry is the address of the global, placed
 * at its disc address by the link, and the disc's entry holds the same
 * address.
 *
 * What the code does
 * ------------------
 * It returns the address of the global at 0x101F8264, in the writable
 * data segment; the TOC holds that address, at 0x89F07C.
 *
 * What is still a hypothesis
 * --------------------------
 * * The types.  The global's type is not known: it is reached as
 *   bytes, and no structure is invented for it.  The result is a
 *   pointer; `char *` is written, and any pointer gives the same bytes.
 * * The global's name.  `g_101F8264` is an alias: its address on the disc.
 * * The level.  `-O1` gives the same bytes: a leaf this small does not
 *   show the level of its file.  `-O2` is written, the level of most of
 *   the accepted bodies.
 * * The name.  `sub_2CDBF8` is an alias: it says the place on the disc, the
 *   target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern char g_101F8264[];

char *sub_2CDBF8(void)
{
    return g_101F8264;
}
