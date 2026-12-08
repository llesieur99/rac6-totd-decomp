/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An accessor: it returns a float global.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006D8F98
 * Extent   : 0x006D8F98 .. 0x006D8FA4 (12 bytes, 3 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            places it at 0x704608 only by its order, and the package's
 *            TOC base and slot are not measured: a match in the package
 *            is not claimed
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AADD4 (disc), the TOC entry it reads
 * Global   : `g_100E6CE0`, at 0x100E6CE0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 12 bytes at
 *            0x006D8F98 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008AADD4.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entry
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so is the entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6D8F98.c
 *     disc: match: 12 bytes at 0x6D8F98, and its TOC entries at 0x8AADD4
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor, and so is the function that
 * begins right after the return: the extent is bounded on both sides.
 *
 * The TOC
 * -------
 * The function reads the TOC: `lwz r9, -0x5088(r2)` at the start, with a
 * displacement of -0x5088 from r2.  The base is the module descriptor's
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
 * It returns the float the global at 0x100E6CE0 holds; the TOC holds the
 * global's address, at 0x8AADD4.
 *
 * What is still a hypothesis
 * --------------------------
 * * The types.  `lfs` loads a single-precision float, returned in f1:
 *   the global is a float.  A `double` function returning it gives the
 *   same bytes - `lfs` already widens the value - so the code does not
 *   tell which; `float` is written.
 * * The global's name.  `g_100E6CE0` is an alias: its address on the disc.
 * * The level.  `-O1` gives the same bytes: a leaf this small does not
 *   show the level of its file.  `-O2` is written, the level of most of
 *   the accepted bodies.
 * * The name.  `sub_6D8F98` is an alias: it says the place on the disc, the
 *   target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern float g_100E6CE0;

float sub_6D8F98(void)
{
    return g_100E6CE0;
}
