/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls another function, and passes it nothing.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007F12C8
 * Extent   : 0x007F12C8 .. 0x007F12EC (36 bytes, 9 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            places it at 0x81C700 by its order; the package is not run
 *            for this source, and a match there is not claimed
 * Callee   : `sub_7FA270`, at 0x007FA270 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 36 bytes at
 *            0x007F12C8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7F12C8.c
 *     disc: match: 36 bytes at 0x7F12C8
 *
 * What the code does
 * ------------------
 * It calls one routine, `sub_7FA270`, and passes it nothing.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor, and so is
 * the function that begins after the return; the word between them is a
 * `nop`, the alignment of that function, and it is not claimed.  The
 * callee is placed at the address the disc's own `bl` names, and the link
 * step applies the SDK's call rule.
 *
 * The register of the link register
 * ---------------------------------
 * The prologue keeps the link register in `r3` on its way to the stack,
 * and the epilogue reloads it through `r0`.  The compiler writes `r0` in
 * both places, unless `-frename-registers` is given: then the
 * register-renaming pass moves the prologue's copy to the first register
 * nothing else holds - `r3` when the function takes no argument, `r4`
 * after one, `r5` after two, `r7` after four.  So the register is read as
 * the number of arguments, and the flag as the file's: the same source
 * without the flag, or with one argument more, fails (docs/COMPILER.md,
 * the link register).
 *
 * What is still a hypothesis
 * --------------------------
 * * The arguments.  No integer register is handed on: the function takes
 *   no integer or pointer argument.  A floating point argument would
 *   not show.
 * * The return.  `void` is written.  Handing on the callee's `int` or
 *   pointer result makes the function four bytes longer - the compiler
 *   extends it - so the function does not return one; a 64-bit result
 *   handed on gives the same bytes, and is not ruled out.
 * * The name.  `sub_7F12C8` is an alias: it says the place on the disc, the
 *   target, where it was found, and the routine it calls has not been
 *   read yet.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_7FA270(void);

void sub_7F12C8(void)
{
    sub_7FA270();
}
