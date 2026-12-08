/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An accessor: it returns the address of a member of an object.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007CE4B8
 * Extent   : 0x007CE4B8 .. 0x007CE4C4 (12 bytes, 3 instructions)
 * Package  : NPUA80965 v01.00, at 0x007F98F4 .. 0x007F9900
 *            (the second build; the same source matches there too)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on both builds**.  The 12 bytes at 0x007CE4B8 on
 *            the disc and at 0x007F98F4 in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of each build:
 *
 *     python tools/compare_body.py --elf work/disc/EBOOT.elf \
 *         --object work/gate/sub_7CE4B8.disc.elf --address 0x007CE4B8
 *     match: 12 bytes at 0x007CE4B8
 *
 *     python tools/compare_body.py --elf work/eboot/EBOOT.elf \
 *         --object work/gate/sub_7CE4B8.elf --address 0x007F98F4
 *     match: 12 bytes at 0x007F98F4
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no link step either.  The start is in
 * the module descriptor, and so is the function that begins right after
 * the return: the extent is bounded on both sides.
 *
 * What the code does
 * ------------------
 * It returns the address of offset 0xB0 of the object, as a 32-bit pointer.
 *
 * What is still a hypothesis
 * --------------------------
 * * The types.  The `clrldi` zero-extends the sum to 32 bits: the function
 *   returns
 *   a 32-bit pointer, the address of the member at that offset.  The
 *   member's type is unknown, and `char *` says so.
 *   The object's layout is unknown, so the field is reached by its
 *   offset and no structure is invented for it.
 * * The level.  `-O1` gives the same bytes: a leaf this small does not
 *   show the level of its file.  `-O2` is written, the level of most of
 *   the accepted bodies.
 * * The name.  `sub_7CE4B8` is an alias: it says the place on the disc, the
 *   target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

char *sub_7CE4B8(char *object)
{
    return object + 0xB0;
}
