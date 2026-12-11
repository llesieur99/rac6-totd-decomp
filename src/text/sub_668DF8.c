/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls `sub_671F10`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00668DF8
 * Extent   : 0x00668DF8 .. 0x00668E4C (84 bytes, 21 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_671F10`, at 0x00671F10 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A9E24 (disc), the TOC entry it reads
 * Function : `sub_668F60`, at 0x00668F60 (disc), its descriptor at 0x0087DBD0
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 84 bytes at
 *            0x00668DF8 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A9E24.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callee at
 * its retail address, its TOC entry at the slot and the TOC base at the
 * disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_668DF8.c
 *     disc: match: 84 bytes at 0x668DF8, and its TOC entries at 0x8A9E24
 *
 * What the code does
 * ------------------
 * It writes its second argument into a local of its frame; it writes its
 * third argument into a local of its frame. It calls `sub_671F10` and
 * passes it five arguments: its first argument; the address of the
 * function `sub_668F60`; the address of a local of its frame; a value
 * computed from the 32-bit field at 0x8 of its first argument and the
 * 32-bit field at 0x1C of its first argument; and 0. It returns the
 * result of the first call.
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
 * The function reads one entry of the TOC, the first time with
 * `lwz r4,-0x6038(r2)`.  The base is the module descriptor's for this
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
 * The frame
 * ---------
 * The local `l0` is in the frame of 128 bytes, above the 112 bytes it
 * starts with - the link area and the parameter area of the calls it
 * makes - and below the registers it saves; the size of the frame is the
 * compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_668DF8_l0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The function whose address the code takes.  Its type is not known:
 *   `void (void)` is written, and the address of a function is the same
 *   whatever its type.
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_668DF8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_668DF8_l0 {
    unsigned int f_0;
    unsigned int f_4;
};

extern void sub_668F60(void);
extern int sub_671F10(char *, char *, struct sub_668DF8_l0 *, int, int);

int sub_668DF8(char *p0, unsigned int p1, unsigned int p2)
{
    struct sub_668DF8_l0 l0;
    l0.f_0 = p1;
    l0.f_4 = p2;
    int r0 =
        sub_671F10(p0, sub_668F60, &l0, (int)(*(const unsigned int *)(p0
                + 0x8) - *(const unsigned int *)(p0 + 0x1C)), 0);
    return r0;
}
