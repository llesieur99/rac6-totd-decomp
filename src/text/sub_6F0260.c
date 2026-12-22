/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with no tests: it writes four fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006F0260
 * Extent   : 0x006F0260 .. 0x006F028C (44 bytes, 11 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AB3DC (disc), the TOC entry it reads
 * Global   : `g_10735600`, at 0x10735600 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 44 bytes at
 *            0x006F0260 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008AB3DC.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, and linked at the measured address, with its TOC entry at
 * the slot and the TOC base at the disc's; the code is compared with the
 * disc's bytes, and so is the entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6F0260.c
 *     disc: match: 44 bytes at 0x6F0260, and its TOC entries at 0x8AB3DC
 *
 * What the code does
 * ------------------
 * It writes four fields and returns `0`. It returns an `int`.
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
 * The function reads one entry of the TOC, the first time with
 * `lwz r11,-0x4A80(r2)`.  The base is the module descriptor's for this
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
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_6F0260_s0`, `struct sub_6F0260_s1`,
 *   `struct sub_6F0260_s2`, `struct sub_6F0260_s3`,
 *   `struct sub_6F0260_s4` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_6F0260` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_6F0260_s0;
struct sub_6F0260_s1;
struct sub_6F0260_s2;
struct sub_6F0260_s3;
struct sub_6F0260_s4;
struct sub_6F0260_s0 {
    char pad_0[0x9C];
    float f_9c;
    unsigned int f_a0;
    unsigned int f_a4;
    unsigned int f_a8;
};
struct sub_6F0260_s1 {
    float f_0;
};
struct sub_6F0260_s2 {
    unsigned int f_0;
};
struct sub_6F0260_s3 {
    unsigned int f_0;
};
struct sub_6F0260_s4 {
    unsigned int f_0;
};

extern struct sub_6F0260_s0 g_10735600[];

int sub_6F0260(struct sub_6F0260_s1 *p0,
               struct sub_6F0260_s2 *p1,
               struct sub_6F0260_s3 *p2,
               struct sub_6F0260_s4 *p3)
{
    p0->f_0 = g_10735600->f_9c;
    p1->f_0 = g_10735600->f_a0;
    p2->f_0 = g_10735600->f_a4;
    p3->f_0 = g_10735600->f_a8;
    return 0;
}
