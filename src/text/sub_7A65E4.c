/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls `sub_81DEE8`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007A65E4
 * Extent   : 0x007A65E4 .. 0x007A6640 (92 bytes, 23 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_81DEE8`, at 0x0081DEE8 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AC1A4 (disc), the TOC entry it reads
 * Global   : `g_10850770`, at 0x10850770 (disc)
 * File TOC : 0x00859284 (disc), the file's own TOC (-mminimal-toc)
 * File slots : 0x008592AC, 0x008592B0 (disc),
 *            the two entries of that TOC the code reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 92 bytes at
 *            0x007A65E4 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC1A4, the linked strings are the
 *            disc's bytes at the addresses the entries hold and the
 *            linked entries of the file's TOC hold what the disc's hold
 *            at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callee at
 * its retail address, its TOC entry at the slot and the TOC base at the
 * disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7A65E4.c
 *     disc: match: 92 bytes at 0x7A65E4, and its TOC entries at 0x8AC1A4,
 *       and its file's TOC entries at 0x8592AC, 0x8592B0,
 *       and its strings at 0x1003D810
 *
 * What the code does
 * ------------------
 * It calls `sub_81DEE8` and passes it six arguments: the address of the
 * global `g_10850770`; the string `"Color: %d, %d, %d, %d"`; the byte at
 * 0x0 of its first argument; the byte at 0x1 of its first argument; the
 * byte at 0x2 of its first argument; and the byte at 0x3 of its first
 * argument. It returns the address of the global `g_10850770`.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callee is placed at the address the disc's own `bl` names, and the link
 * step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, with `lwz r30,-0x3CB8(r2)`:
 * the pointer to its file's own TOC.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  With -mminimal-toc the
 * compiler writes the file's entries in a section of the file's own
 * (`.toc1`), in the order of their first use, and in the TOC one entry
 * for the file, the address 0x8000 past their start (`.tc32`).  The code
 * reads two entries there, through the pointer, from -0x8000 on; the
 * other functions of the game's file read the ones before.  The gate lays
 * each entry the compiler writes, in the compiler's assembly, at the slot
 * of the `File slots` line that holds its value on the disc, one slot
 * each, and the assembler computes the displacements.  The bytes of the
 * entries are compared too: the pointer is the disc's, and an entry that
 * holds the address of a global is relocated to the global, which the
 * link places at its disc address; an entry that holds the address of a
 * string is relocated to the literal of the source, which the link places
 * at the address the disc's entry holds, and the gate compares its bytes
 * with the disc's there.
 *
 * What is still a hypothesis
 * --------------------------
 * * The level.  Only `-O1` gives these bytes: the same source at `-O2`
 *   fails (docs/COMPILER.md, the optimisation level is a property of the
 *   file).
 * * The TOC.  `-mminimal-toc` is the file's: the code reads its entries
 *   through a pointer to the file's own TOC, which only that option
 *   writes, and the same source without it fails (docs/COMPILER.md, the
 *   minimal TOC).  The gate lays the entries it reads at their slots;
 *   what the other functions of the game's file read is not reproduced
 *   here.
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
 * * The name.  `sub_7A65E4` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern char g_10850770[];
extern void sub_81DEE8(char *,
                       char *,
                       unsigned char,
                       unsigned char,
                       unsigned char,
                       unsigned char);

char *sub_7A65E4(char *p0)
{
    sub_81DEE8(g_10850770,
               "Color: %d, %d, %d, %d",
               *(const unsigned char *)p0,
               *(const unsigned char *)(p0 + 0x1),
               *(const unsigned char *)(p0 + 0x2),
               *(const unsigned char *)(p0 + 0x3));
    return g_10850770;
}
