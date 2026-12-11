/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An accessor: it returns a value it reads or computes.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00775918
 * Extent   : 0x00775918 .. 0x0077593C (36 bytes, 9 instructions)
 * Package  : NPUA80965 v01.00, at 0x007A0D54 .. 0x007A0D78
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -mtune=power4
 * Result   : Byte-exact at both placements (36 bytes each).
 *
 * The proof
 * ---------
 * The complete leaf occurs once in each text segment. The module
 * descriptors identify both entries. Compile and link the source
 * separately at the two addresses, and compare every byte:
 *
 *     python tools/verify_bodies.py sub_775918.c
 *
 * What the code does
 * ------------------
 * It returns a value computed from the 32-bit field at 0x4 of its first
 * argument and the 32-bit field at 0x18 of the object pointed to by the
 * pointer at 0x0 of the object pointed to by the pointer at 0x0 of its
 * first argument.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends at the return,
 * and every byte of it is compared.
 *
 * What is still a hypothesis
 * --------------------------
 * * The tuning. The compiler reproduces the comparison with POWER4
 *   tuning. The original build options are unknown (docs/COMPILER.md).
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The name.  `sub_775918` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

unsigned long long sub_775918(char *p0)
{
    char *v0 = *(char *const *)p0;
    char *v1 = *(char *const *)v0;
    return (!((unsigned int)*(const unsigned int *)(p0
            + 0x4) < (unsigned int)*(const unsigned int *)(v1 + 0x18)));
}
