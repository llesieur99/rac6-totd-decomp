/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_1174D0` calls `sub_116FF0`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_116FF0`
 * Address  : 0x00116FF0
 * Extent   : 0x00116FF0 .. 0x00116FF8 (8 bytes, 2 instructions)
 * Symbol   : `sub_1174D0`
 * Address  : 0x001174D0
 * Extent   : 0x001174D0 .. 0x001174F8 (40 bytes, 10 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 48 bytes of the
 *            two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_116FF0.c
 *     disc: match: 8 bytes at 0x116FF0
 *     disc: match: 40 bytes at 0x1174D0
 *
 * The file
 * --------
 * The call has no `nop` after it, and a call last in a function is a
 * jump: the compiler knew that the callee binds locally, which it does
 * for a function defined in the same file, and then never leaves the
 * linker a TOC to restore.  So the functions are written in one file, in
 * the order of their addresses, each routine declared before the first
 * function that calls it; `-ffunction-sections` puts each in a section of
 * its own, which the gate links at its address.  With the routine
 * declared apart, in a file of its own, the call is followed by a `nop`,
 * and the function is longer.
 *
 * What the code does
 * ------------------
 * * `sub_116FF0`.  It returns the 32-bit value at offset 0x10 of the
 *   object, zero-extended.
 * * `sub_1174D0`.  It calls `sub_116FF0` and passes it its first
 *   argument. It writes 0 into the byte at 0x8AC of the object the first
 *   call returns.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (one of its two functions differs).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  A parameter `sub_1174D0` hands unchanged to a routine of
 *   the file has the type of the routine's parameter: as an integer, the
 *   compiler would extend it at the call, which the disc does not do.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

unsigned int sub_116FF0(const char *object);
void sub_1174D0(const char *p0);

unsigned int sub_116FF0(const char *object)
{
    return *(const unsigned int *)(object + 0x10);
}

void sub_1174D0(const char *p0)
{
    char *r0 = sub_116FF0(p0);
    *(unsigned char *)(r0 + 0x8AC) = 0;
}
