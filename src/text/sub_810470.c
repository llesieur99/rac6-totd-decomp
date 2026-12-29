/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An empty function: it returns at once.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00810470
 * Extent   : 0x00810470 .. 0x00810474 (4 bytes, 1 instruction)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            places it at 0x83B86C by a call that names it, and the same
 *            source differs there: a match in the package is not claimed
 * Source   : the code of its twin, `sub_429624.cpp`, renamed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 4 bytes at
 *            0x00810470 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_810470.c
 *     disc: match: 4 bytes at 0x810470
 *
 * The twin
 * --------
 * Its 4 bytes are those of `sub_429624`, accepted before
 * (`src/text/sub_429624.cpp`): the same instruction, and no call and no
 * global that would tie them to an address.  The code below is that
 * file's, with only the function's name changed, and this function's own
 * gate is the proof.
 *
 * What the code does
 * ------------------
 * It returns at once: its one instruction is the return.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no link step either.  The start is in
 * the module descriptor; the extent ends at the return, and every byte of
 * it is compared.  The next function of the catalogue begins 4 bytes
 * later, after a `nop` of padding that the source does not produce and
 * the extent does not claim.
 *
 * What is still a hypothesis
 * --------------------------
 * * The form and the types.  An empty body shows neither: `void (void)`
 *   is written, and a function that takes arguments and ignores them
 *   gives the same bytes.  Which function of the sources it is - a method
 *   with nothing to do, an empty destructor, a hook - the code does not
 *   say; 463 of the accepted bodies are this one instruction.
 * * The level.  `-O1` gives the same bytes: a function this small does
 *   not show the level of its file.  `-O2` is written, the level of most
 *   of the accepted bodies.
 * * The name.  `sub_810470` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

void sub_810470(void)
{
}
