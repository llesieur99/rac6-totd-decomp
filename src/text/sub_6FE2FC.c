/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A function that returns a constant.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006FE2FC
 * Extent   : 0x006FE2FC .. 0x006FE304 (8 bytes, 2 instructions)
 * Package  : NPUA80965 v01.00, at 0x0072996C .. 0x00729974
 *            (the second build; the same source matches there too)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on both builds**.  The 8 bytes at 0x006FE2FC on
 *            the disc and at 0x0072996C in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of each build:
 *
 *     python tools/compare_body.py --elf work/disc/EBOOT.elf \
 *         --object work/gate/sub_6FE2FC.disc.elf --address 0x006FE2FC
 *     match: 8 bytes at 0x006FE2FC
 *
 *     python tools/compare_body.py --elf work/eboot/EBOOT.elf \
 *         --object work/gate/sub_6FE2FC.elf --address 0x0072996C
 *     match: 8 bytes at 0x0072996C
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no link step either.  The start is in
 * the module descriptor, and so is the function that begins right after
 * the return: the extent is bounded on both sides.
 *
 * What the code does
 * ------------------
 * It returns the constant -1.
 *
 * What is still a hypothesis
 * --------------------------
 * * The types.  `li r3` returns an integer constant.  The function reads no
 *   argument; whether it is given one - a method's `this` - is not
 *   shown by the code.
 *   The object's layout is unknown, so the field is reached by its
 *   offset and no structure is invented for it.
 * * The level.  `-O1` gives the same bytes: a leaf this small does not
 *   show the level of its file.  `-O2` is written, the level of most of
 *   the accepted bodies.
 * * The name.  `sub_6FE2FC` is an alias: it says the place on the disc, the
 *   target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

int sub_6FE2FC(void)
{
    return -1;
}
