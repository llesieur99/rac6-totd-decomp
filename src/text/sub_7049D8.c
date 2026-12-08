/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A small wrapper of the target.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006D9368
 * Extent   : 0x006D9368 .. 0x006D938C (36 bytes, 9 instructions)
 * Package  : NPUA80965 v01.00, at 0x007049D8 .. 0x007049FC
 *            (the first target; the same source matches there too)
 * Callee   : `sub_70F718`, at 0x006E40A8 (disc) and 0x0070F718 (package)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on both builds**.  The 36 bytes at 0x006D9368 on
 *            the disc and at 0x007049D8 in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of each build:
 *
 *     python tools/compare_body.py --elf work/disc/EBOOT.elf \
 *         --object work/gate/sub_7049D8.disc.elf --address 0x006D9368
 *     match: 36 bytes at 0x006D9368
 *
 *     python tools/compare_body.py --elf work/eboot/EBOOT.elf \
 *         --object work/gate/sub_7049D8.elf --address 0x007049D8
 *     match: 36 bytes at 0x007049D8
 *
 * What the code does
 * ------------------
 * A wrapper: it calls one routine and returns nothing.
 *
 * The routine it calls has not been read yet.
 *
 * The name
 * --------
 * `sub_7049D8` is an alias, not a claim: the function calls one routine
 * and returns nothing, and the routine it calls has not been read yet.
 * The name says the place, and the place is what the evidence supports.
 * The place it names is the package's, where the alias was coined;
 * on the disc the function is at 0x006D9368, and the alias is kept so that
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

extern void sub_70F718(void);

void sub_7049D8(void)
{
    sub_70F718();
}
