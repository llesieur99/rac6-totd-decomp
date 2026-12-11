/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0081F770
 * Extent   : 0x0081F770 .. 0x0081F7E4 (116 bytes, 29 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_821400`, at 0x00821400 (disc)
 * Callee   : `sub_825D08`, at 0x00825D08 (disc)
 * Callee   : `sub_825DC0`, at 0x00825DC0 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AD0B0 (disc), the TOC entry it reads
 * Function : `sub_81F7E8`, at 0x0081F7E8 (disc), its descriptor at 0x00887478
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 116 bytes at
 *            0x0081F770 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008AD0B0.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_81F770.c
 *     disc: match: 116 bytes at 0x81F770, and its TOC entries at 0x8AD0B0
 *
 * What the code does
 * ------------------
 * It calls `sub_825DC0` and passes it its first argument. It then calls
 * `sub_821400` and passes it four arguments: the address of the function
 * `sub_81F7E8`; its first argument; its second argument; and its third
 * argument. It then calls `sub_825D08` and passes it its first argument.
 * It returns the result of the second call.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r3,-0x2DAC(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds the address of a function holds
 * its descriptor's - in C, the function's name - and the link places the
 * name at the descriptor the disc has for it, the `Function` line; the
 * gate checks that this descriptor's first word is the function's code
 * and its second a TOC base.
 *
 * What is still a hypothesis
 * --------------------------
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The function whose address the code takes.  Its type is not known:
 *   `void (void)` is written, and the address of a function is the same
 *   whatever its type.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_81F770` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_81F7E8(void);
extern int sub_821400(char *, int, char *, char *);
extern void sub_825D08(int);
extern void sub_825DC0(int);

int sub_81F770(int p0, int p1, int p2)
{
    sub_825DC0(p0);
    int r1 = sub_821400(sub_81F7E8, p0, p1, p2);
    sub_825D08(p0);
    return r1;
}
