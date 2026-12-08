/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An accessor: it returns a 32-bit field of an object.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0076F538
 * Extent   : 0x0076F538 .. 0x0076F540 (8 bytes, 2 instructions)
 * Package  : NPUA80965 v01.00, at 0x0079A974 .. 0x0079A97C
 *            (the second build; the same source matches there too)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on both builds**.  The 8 bytes at 0x0076F538 on
 *            the disc and at 0x0079A974 in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of each build:
 *
 *     python tools/compare_body.py --elf work/disc/EBOOT.elf \
 *         --object work/gate/sub_76F538.disc.elf --address 0x0076F538
 *     match: 8 bytes at 0x0076F538
 *
 *     python tools/compare_body.py --elf work/eboot/EBOOT.elf \
 *         --object work/gate/sub_76F538.elf --address 0x0079A974
 *     match: 8 bytes at 0x0079A974
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no link step either.  The start is in
 * the module descriptor, and so is the function that begins right after
 * the return: the extent is bounded on both sides.
 *
 * What the code does
 * ------------------
 * It returns the 32-bit value at offset 0x218 of the object, zero-extended.
 *
 * What is still a hypothesis
 * --------------------------
 * * The types.  The load is `lwz` and nothing follows it: the value is
 *   returned
 *   zero-extended, so it is unsigned - an unsigned integer or a
 *   pointer; the code does not tell which.  A signed `int` would
 *   add the `extsw` the compiler writes for it, and fails.
 *   The object's layout is unknown, so the field is reached by its
 *   offset and no structure is invented for it.
 * * The level.  `-O1` gives the same bytes: a leaf this small does not
 *   show the level of its file.  `-O2` is written, the level of most of
 *   the accepted bodies.
 * * The name.  `sub_76F538` is an alias: it says the place on the disc, the
 *   target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

unsigned int sub_76F538(const char *object)
{
    return *(const unsigned int *)(object + 0x218);
}
