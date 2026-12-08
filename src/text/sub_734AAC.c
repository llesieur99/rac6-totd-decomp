/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An accessor: it returns a 32-bit field through a pointer.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00734AAC
 * Extent   : 0x00734AAC .. 0x00734AB8 (12 bytes, 3 instructions)
 * Package  : NPUA80965 v01.00, at 0x0075FEE8 .. 0x0075FEF4
 *            (the second build; the same source matches there too)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on both builds**.  The 12 bytes at 0x00734AAC on
 *            the disc and at 0x0075FEE8 in the package are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of each build:
 *
 *     python tools/compare_body.py --elf work/disc/EBOOT.elf \
 *         --object work/gate/sub_734AAC.disc.elf --address 0x00734AAC
 *     match: 12 bytes at 0x00734AAC
 *
 *     python tools/compare_body.py --elf work/eboot/EBOOT.elf \
 *         --object work/gate/sub_734AAC.elf --address 0x0075FEE8
 *     match: 12 bytes at 0x0075FEE8
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no link step either.  The start is in
 * the module descriptor, and so is the function that begins right after
 * the return: the extent is bounded on both sides.
 *
 * What the code does
 * ------------------
 * It reads the pointer at offset 0x8 of the object, and returns the 32-bit
 * value at offset 0x8 of what it points at.
 *
 * What is still a hypothesis
 * --------------------------
 * * The types.  The first load is used as an address at once: it is a
 *   pointer.
 *   The second is a 32-bit value returned zero-extended, so
 *   unsigned (an unsigned integer or a pointer).
 *   The object's layout is unknown, so the field is reached by its
 *   offset and no structure is invented for it.
 * * The level.  `-O1` gives the same bytes: a leaf this small does not
 *   show the level of its file.  `-O2` is written, the level of most of
 *   the accepted bodies.
 * * The name.  `sub_734AAC` is an alias: it says the place on the disc, the
 *   target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

unsigned int sub_734AAC(const char *object)
{
    const char *inner = *(const char *const *)(object + 0x8);

    return *(const unsigned int *)(inner + 0x8);
}
