/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A small wrapper of the target.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007E8350
 * Extent   : 0x007E8350 .. 0x007E8374 (36 bytes, 9 instructions)
 * Package  : NPUA80965 v01.00, at 0x00813788 .. 0x008137AC
 *            (the first target; the same source matches there too)
 * Callee   : `sub_812298`, at 0x007E6E60 (disc) and 0x00812298 (package)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on both builds**.  The 36 bytes at 0x007E8350 on
 *            the disc and at 0x00813788 in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of each build:
 *
 *     python tools/compare_body.py --elf work/disc/EBOOT.elf \
 *         --object work/gate/sub_813788.disc.elf --address 0x007E8350
 *     match: 36 bytes at 0x007E8350
 *
 *     python tools/compare_body.py --elf work/eboot/EBOOT.elf \
 *         --object work/gate/sub_813788.elf --address 0x00813788
 *     match: 36 bytes at 0x00813788
 *
 * The extent
 * ----------
 * The body ends at its return: 36 bytes.  Until 2026-12-08 the header
 * claimed 40, up to the next function of the catalogue (0x007E8378 on the
 * disc, 0x008137B0 in the package), but the comparison only ever covered
 * the 36 bytes the compiler produces.  The word after the return is a
 * `nop`, padding before the next function: the source does not produce
 * it, and the claim does not cover it.  tools/verify_bodies.py, which
 * compares the whole extent, found it.
 *
 * What the code does
 * ------------------
 * A wrapper: it calls one routine with its own arguments and returns nothing.
 *
 * The routine it calls has not been read yet.
 *
 * The arguments
 * -------------
 * The wrapper hands its own arguments to the routine it calls, and the
 * registers they are in are the ones the routine reads: r3, r4, r5, r6, r7, r8, r9.
 *
 * The frame is 0x70 bytes: that is what a call to a routine of up to
 * eight arguments leaves the caller.  A routine of nine arguments makes
 * it reserve sixteen bytes more - the outgoing argument area - and the
 * frame is 0x80.
 *
 * The types are read from the body of the routine that is called: the
 * registers it reads are the arguments it uses.  The arguments it never
 * touches are not determined by the code.
 *
 * The name
 * --------
 * `sub_813788` is an alias, not a claim: the function calls one routine
 * and returns nothing, and the routine it calls has not been read yet.
 * The name says the place, and the place is what the evidence supports.
 * The place it names is the package's, where the alias was coined;
 * on the disc the function is at 0x007E8350, and the alias is kept so that
 * the reference symbol stays stable (config/package-to-disc.tsv).
 *
 * The flags
 * ---------
 * `-falign-functions=4` is not a guess: the retail's functions are
 * aligned on four bytes, and the default of the compiler is eight.  The
 * flag is what puts the body at the retail's address.  The optimisation
 * level is a property of the *file* the function was compiled in, and it
 * is recovered file by file: this one is -O2.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_812298(int value1, int value2, int value3, int value4, int value5, int value6, int value7);

void sub_813788(int value1, int value2, int value3, int value4, int value5, int value6, int value7)
{
    sub_812298(value1, value2, value3, value4, value5, value6, value7);
}
