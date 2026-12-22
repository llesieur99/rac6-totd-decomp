/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00693D18
 * Extent   : 0x00693D18 .. 0x00693E80 (360 bytes, 90 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_6941D0`, at 0x006941D0 (disc)
 * Callee   : `sub_6943E8`, at 0x006943E8 (disc)
 * Callee   : `sub_6944A0`, at 0x006944A0 (disc)
 * Callee   : `sub_694778`, at 0x00694778 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AA40C (disc), the TOC entry it reads
 * Global   : `g_1072A780`, at 0x1072A780 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 360 bytes at
 *            0x00693D18 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008AA40C.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_693D18.c
 *     disc: match: 360 bytes at 0x693D18, and its TOC entries at 0x8AA40C
 *
 * What the code does
 * ------------------
 * It calls `sub_694778` and `sub_6943E8` and `sub_6941D0` and
 * `sub_6944A0` and writes eight fields.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r3,-0x5A50(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds the address of a global is
 * relocated to the global, which the link places at its disc address.
 *
 * The frame
 * ---------
 * The local `l0` is in the frame of 208 bytes, above the 112 bytes it
 * starts with - the link area and the parameter area of the calls it
 * makes - and below the registers it saves; the size of the frame is the
 * compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The arguments of `sub_6941D0`.  The code hands it one, more than the
 *   none its own code reads (docs/ABI.md, a routine's arity): no
 *   instruction reads what the caller wrote in `r3` before the call, and
 *   the compiler keeps no value nothing uses.
 * * The arguments of `sub_6944A0`.  The code hands it four, more than the
 *   three its own code reads (docs/ABI.md, a routine's arity): no
 *   instruction reads what the caller wrote in `r6` before the call, and
 *   the compiler keeps no value nothing uses.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_693D18_l0`, `struct sub_693D18_s0` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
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
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_693D18` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_693D18_l0 {
    unsigned int f_0;
    unsigned int f_4;
    unsigned int f_8;
    unsigned int f_c;
    unsigned short f_10;
    unsigned short f_12;
    unsigned short f_14;
    unsigned short f_16;
};

struct sub_693D18_s0;
struct sub_693D18_s0 {
    char pad_0[0x13A0];
    unsigned int f_13a0;
    unsigned int f_13a4;
    char pad_13a8[0x8];
    unsigned int f_13b0;
    unsigned int f_13b4;
    char pad_13b8[0x368];
    unsigned int f_1720;
    unsigned int f_1724;
    char pad_1728[0x8];
    unsigned int f_1730;
    unsigned int f_1734;
    char pad_1738[0x348];
    unsigned int f_1a80;
};

extern char g_1072A780[];
extern char *sub_6941D0(char *);
extern void sub_6943E8(char *);
extern void sub_6944A0(char *, char *, char *, int);
extern void sub_694778(char *, unsigned int);

void sub_693D18(struct sub_693D18_s0 *p0)
{
    struct sub_693D18_l0 l0;
    char *q0 = (char *)p0 + 0x1A84;
    sub_694778(q0, p0->f_1a80);
    sub_6943E8(&l0);
    char *r2 = sub_6941D0(g_1072A780);
    sub_6944A0(&l0, r2, q0, 0);
    p0->f_13a0 =
        (((short)l0.f_0 + (short)l0.f_10)
                & (~((int)((short)l0.f_0 + (short)l0.f_10) >> 0x1F)));
    p0->f_13a4 =
        (((short)l0.f_4 + (short)l0.f_12)
                & (~((int)((short)l0.f_4 + (short)l0.f_12) >> 0x1F)));
    p0->f_13b0 = (l0.f_c + (short)l0.f_14);
    p0->f_13b4 = (l0.f_8 + (short)l0.f_16);
    p0->f_1720 =
        (((short)l0.f_0 + (short)l0.f_10)
                & (~((int)((short)l0.f_0 + (short)l0.f_10) >> 0x1F)));
    p0->f_1724 =
        (((short)l0.f_4 + (short)l0.f_12)
                & (~((int)((short)l0.f_4 + (short)l0.f_12) >> 0x1F)));
    p0->f_1730 = (l0.f_c + (short)l0.f_14);
    p0->f_1734 = (l0.f_8 + (short)l0.f_16);
}
