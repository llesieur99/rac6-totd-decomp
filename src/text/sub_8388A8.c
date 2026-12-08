/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it returns the result of another function as a pointer.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x008388A8
 * Extent   : 0x008388A8 .. 0x008388D0 (40 bytes, 10 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_838770`, at 0x00838770 (disc)
 * Source   : the sibling project's `wrapper_trunc_112144.c` (844f53d),
 *            renamed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 40 bytes at
 *            0x008388A8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_8388A8.c
 *     disc: match: 40 bytes at 0x8388A8
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor, and so is
 * the function that begins right after the return: the extent is bounded
 * on both sides.  The callee is placed at the address the disc's own `bl`
 * names, and the link step applies the SDK's call rule.
 *
 * The provenance
 * --------------
 * The code below is the body of `src/text/wrapper_trunc_112144.c` of the
 * sibling project rac8-act-decomp (Ratchet & Clank Future: A Crack in
 * Time), at its commit 844f53d, under the same licence, GPL-3.0; only the
 * names are changed - the function's, and the callee's, to this target's
 * aliases.  The sibling proved it with the compiler of its own game (SDK
 * 2.7.0); compiled here with this target's compiler, it gives this
 * function's bytes, and this target's gate is the proof. 50 other files
 * of the sibling give the same bytes; the first in name order is taken.
 *
 * What is still a hypothesis
 * --------------------------
 * * The form and the types.  They are the sibling project's: the bytes
 *   show how the arguments are used, not what they are, and several
 *   forms give the same bytes.
 * * The level.  Only `-O2` gives these bytes: the order of the epilogue
 *   is the level's.
 * * The name.  `sub_8388A8` is an alias: it says the place on the disc, the
 *   target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

typedef long long l64;
extern l64 sub_838770(void *);

void *sub_8388A8(void *p)
{
    return (void *)sub_838770(p);
}
