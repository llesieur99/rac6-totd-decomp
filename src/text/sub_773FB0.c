/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * It copies a 32-bit field from one object to another.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00773FB0
 * Extent   : 0x00773FB0 .. 0x00773FBC (12 bytes, 3 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            places it at 0x79F3EC by its unique bytes; the package is
 *            not run for this source, and a match there is not claimed
 * Source   : the sibling project's `copy_u32_4f956c.c` (844f53d), renamed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 12 bytes at
 *            0x00773FB0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_773FB0.c
 *     disc: match: 12 bytes at 0x773FB0
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no link step either.  The start is in
 * the module descriptor, and so is the function that begins right after
 * the return: the extent is bounded on both sides.
 *
 * The provenance
 * --------------
 * The code below is the body of `src/text/copy_u32_4f956c.c` of the
 * sibling project rac8-act-decomp (Ratchet & Clank Future: A Crack in
 * Time), at its commit 844f53d, under the same licence, GPL-3.0; only the
 * names are changed - the function's, and the callee's, to this target's
 * aliases.  The sibling proved it with the compiler of its own game (SDK
 * 2.7.0); compiled here with this target's compiler, it gives this
 * function's bytes, and this target's gate is the proof. 1 other file of
 * the sibling gives the same bytes; the first in name order is taken.
 *
 * What is still a hypothesis
 * --------------------------
 * * The form and the types.  They are the sibling project's: the bytes
 *   show how the arguments are used, not what they are, and several
 *   forms give the same bytes.
 * * The level.  `-O1` gives the same bytes: a function this small does not
 *   show the level of its file.  `-O2` is written, the level of most of
 *   the accepted bodies.
 * * The name.  `sub_773FB0` is an alias: it says the place on the disc, the
 *   target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

void sub_773FB0(void *p, void *q)
{
    *(unsigned int *)((char *)p + 0) = *(unsigned int *)((char *)q + 0);
}
