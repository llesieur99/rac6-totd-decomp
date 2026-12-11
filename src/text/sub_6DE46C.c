/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with one test: it writes two fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006DE46C
 * Extent   : 0x006DE46C .. 0x006DE490 (36 bytes, 9 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            places it at 0x709ADC by its order, and the package's TOC
 *            base and slot are not measured: a match in the package is
 *            not claimed
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AAED8 (disc), the first of the two TOC entries it reads
 * Global   : `g_100E7314`, at 0x100E7314 (disc)
 * Function : `sub_709AB8`, at 0x006DE448 (disc), its descriptor at 0x00880848
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O1 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 36 bytes at
 *            0x006DE46C are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008AAED8.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entries
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6DE46C.c
 *     disc: match: 36 bytes at 0x6DE46C, and its TOC entries at 0x8AAED8
 *
 * What the code does
 * ------------------
 * It tests `p0 != 0`: when it holds, it writes one field; otherwise it
 * writes one field.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends with the last of
 * its blocks, after the code of every test, and every byte of it is
 * compared.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r9,-0x4F84(r2)`.  The base is the module descriptor's for this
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
 * * The level.  Only `-O1` gives these bytes: the same source at `-O2`
 *   fails (docs/COMPILER.md, the optimisation level is a property of the
 *   file).
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
 * * The function whose address the code takes.  Its type is not known:
 *   `void (void)` is written, and the address of a function is the same
 *   whatever its type.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_6DE46C` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_709AB8(void);
extern char g_100E7314[];

void sub_6DE46C(char *p0)
{
    if (p0 != 0) {
        *(unsigned int *)g_100E7314 = p0;
    } else {
        *(unsigned int *)g_100E7314 = sub_709AB8;
    }
}
