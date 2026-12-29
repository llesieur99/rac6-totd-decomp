/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter: it writes four fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00599AE0
 * Extent   : 0x00599AE0 .. 0x00599B1C (60 bytes, 15 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A7E28 (disc), the TOC entry it reads
 * Global   : `g_10674E80`, at 0x10674E80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -mno-sum-in-toc
 * Result   : **byte-exact on the disc**, the target.  The 60 bytes at
 *            0x00599AE0 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A7E28.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entry
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so is the entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_599AE0.c
 *     disc: match: 60 bytes at 0x599AE0, and its TOC entries at 0x8A7E28
 *
 * What the code does
 * ------------------
 * It writes -1 into the 32-bit field at 0x0 of the member 0x7C bytes into
 * the global `g_10674E80`; it writes -1 into the 32-bit field at 0x0 of
 * the member 0x17C bytes into the global `g_10674E80`; it writes -1 into
 * the 32-bit field at 0x0 of the member 0x27C bytes into the global
 * `g_10674E80`; it writes -1 into the 32-bit field at 0x0 of the member
 * 0x37C bytes into the global `g_10674E80`.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends at the return,
 * and every byte of it is compared.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r7,0x7F08(r2)`.  The base is the module descriptor's for this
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
 * * The flag.  `-frename-registers` is the file's: the leaf's values sit
 *   in the registers the renaming pass gives them, and the same source
 *   without the flag fails (docs/COMPILER.md, the link register).
 * * The language.  The file is in C, though the game's own files are C++
 *   where this function lies: the same statements in C++ give other
 *   bytes, and no C++ form that gives the disc's is known
 *   (docs/COMPILER.md, the language of the game's files).
 * * The TOC. With `-mno-sum-in-toc`, the entry contains the global's base
 *   and the code adds its offset. The source fails the gate without this
 *   option.
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_599AE0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern char g_10674E80[];

void sub_599AE0(void)
{
    char *q0 = g_10674E80 + 0x7C;
    char *q1 = g_10674E80 + 0x17C;
    char *q2 = g_10674E80 + 0x27C;
    char *q3 = g_10674E80 + 0x37C;
    *(unsigned int *)q0 = -1;
    *(unsigned int *)q1 = -1;
    *(unsigned int *)q2 = -1;
    *(unsigned int *)q3 = -1;
}
