/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with no tests: it writes five fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x000EE440
 * Extent   : 0x000EE440 .. 0x000EE4B8 (120 bytes, 30 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x00890C64 (disc), the first of the five TOC entries it reads
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 120 bytes at
 *            0x000EE440 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x00890C64.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entries
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_EE440.c
 *     disc: match: 120 bytes at 0xEE440, and its TOC entries at 0x890C64
 *
 * What the code does
 * ------------------
 * It writes five fields.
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
 * The function reads five entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r10,0xD2C(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes five four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address;
 * an entry that holds a constant is the constant itself, so the literal
 * of the source is checked bit for bit.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_EE440_s0`, `struct sub_EE440_s1`, `struct sub_EE440_s2`
 *   stand for what a pointer points to: only the fields the code reaches
 *   are written, at their offsets, named by them, with padding between
 *   them; the rest of the layout is unknown.  The code reaches the fields
 *   through the structure because the compiler then keeps each field's
 *   offset in the load or store that uses it, as the disc does; a byte
 *   pointer plus an offset makes it compute the address apart when the
 *   code reaches the same field twice.
 * * The globals.  Their types are not known: a global the code reaches by
 *   fields is declared as an array of the structure the code reaches,
 *   which places its first field at the global's address; `g_` and the
 *   address on the disc make their aliases.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_EE440` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_EE440_s0;
struct sub_EE440_s1;
struct sub_EE440_s2;
struct sub_EE440_s0 {
    unsigned int f_0;
};
struct sub_EE440_s1 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_EE440_s2 {
    char pad_0[0x20];
    float f_20;
};

extern struct sub_EE440_s0 g_106755B0[];
extern struct sub_EE440_s1 g_10731D00[];

void sub_EE440(struct sub_EE440_s2 *p0)
{
    char *q0 = (char *)p0 + 0x14;
    unsigned int v0 = g_106755B0->f_0;
    g_106755B0->f_0 = ((((v0 * 0x343FD) + 0x270000) - 0x613D) >> 1);
    p0->f_20 =
        ((((float)((((v0 * 0x343FD) + 0x270000) - 0x613D) >> 8)
                * 5.9604645e-08f) * 0.6f) + 0.0f);
    *(unsigned int *)q0 = 0;
    *(unsigned char *)(q0 + 0x8) = 1;
    float v1 = g_10731D00->f_b4;
    *(float *)(q0 + 0x4) = v1;
}
