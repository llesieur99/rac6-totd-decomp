/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0081F858
 * Extent   : 0x0081F858 .. 0x0081F8D0 (120 bytes, 30 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_821400`, at 0x00821400 (disc)
 * Callee   : `sub_825D08`, at 0x00825D08 (disc)
 * Callee   : `sub_825DC0`, at 0x00825DC0 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AD0B4 (disc), the first of the two TOC entries it reads
 * Global   : `g_10143E30`, at 0x10143E30 (disc)
 * Function : `sub_81F8D0`, at 0x0081F8D0 (disc), its descriptor at 0x00887488
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 120 bytes at
 *            0x0081F858 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008AD0B4.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_81F858.c
 *     disc: match: 120 bytes at 0x81F858, and its TOC entries at 0x8AD0B4
 *
 * What the code does
 * ------------------
 * It calls `sub_825DC0` and passes it the address of the global
 * `g_10143E30`. It then calls `sub_821400` and passes it four arguments:
 * the address of the function `sub_81F8D0`; the address of the global
 * `g_10143E30`; its first argument; and its second argument. It then
 * calls `sub_825D08` and passes it the address of the global
 * `g_10143E30`. It returns the result of the second call.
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
 * The function reads two entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r28,-0x2DA8(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes two four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address;
 * an entry that holds the address of a function holds its descriptor's -
 * in C, the function's name - and the link places the name at the
 * descriptor the disc has for it, the `Function` line; the gate checks
 * that this descriptor's first word is the function's code and its second
 * a TOC base.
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
 * * The function whose address the code takes.  Its type is not known:
 *   `void (void)` is written, and the address of a function is the same
 *   whatever its type.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_81F858` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_81F8D0(void);
extern char g_10143E30[];
extern int sub_821400(char *, char *, char *, char *);
extern void sub_825D08(char *);
extern void sub_825DC0(char *);

int sub_81F858(int p0, int p1)
{
    sub_825DC0(g_10143E30);
    int r1 = sub_821400(sub_81F8D0, g_10143E30, p0, p1);
    sub_825D08(g_10143E30);
    return r1;
}
