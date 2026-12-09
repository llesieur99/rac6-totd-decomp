/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls `sub_83A20C`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006F1FE0
 * Extent   : 0x006F1FE0 .. 0x006F200C (44 bytes, 11 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_83A20C`, at 0x0083A20C (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AB4C4 (disc), the TOC entry it reads
 * Global   : `g_100E995C`, at 0x100E995C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 44 bytes at
 *            0x006F1FE0 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008AB4C4.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callee at
 * its retail address, its TOC entry at the slot and the TOC base at the
 * disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6F1FE0.c
 *     disc: match: 44 bytes at 0x6F1FE0, and its TOC entries at 0x8AB4C4
 *
 * What the code does
 * ------------------
 * It calls `sub_83A20C` and passes it six arguments: the 32-bit field at
 * 0x0 of the global `g_100E995C`; its second argument; its third
 * argument; its fourth argument; its fifth argument; and its sixth
 * argument.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callee is placed at the address the disc's own `bl` names, and the link
 * step applies the SDK's call rule.  `sub_83A20C` is not a function of
 * the game but the import stub of a system library's function: the call
 * goes through it, and the link step writes the TOC restore after the
 * call, as the disc has it (docs/ABI.md, the stub groups and the import
 * stubs).
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r9,-0x4998(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds the address of a global is
 * relocated to the global, which the link places at its disc address.
 *
 * What is still a hypothesis
 * --------------------------
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_6F1FE0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern char g_100E995C[];
extern void sub_83A20C(unsigned int, int, int, int, int, int);

void sub_6F1FE0(int p0, int p1, int p2, int p3, int p4, int p5)
{
    sub_83A20C(*(const unsigned int *)g_100E995C, p1, p2, p3, p4, p5);
}
