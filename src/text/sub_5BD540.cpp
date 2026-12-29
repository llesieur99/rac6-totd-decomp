/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with no tests: it writes three fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5BD540`
 * Address  : 0x005BD540
 * Extent   : 0x005BD540 .. 0x005BD580 (64 bytes, 16 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A8310 (disc), the TOC entry it reads
 * Global   : `g_10690200`, at 0x10690200 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 64 bytes at
 *            0x005BD540 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A8310.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entry
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so is the entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5BD540.cpp
 *     disc: match: 64 bytes at 0x5BD540, and its TOC entries at 0x8A8310
 *
 * What the code does
 * ------------------
 * It writes three fields.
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
 * `lwz r6,-0x7B4C(r2)`.  The base is the module descriptor's for this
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
 * The local `l0` is in the frame, above the 112 bytes it starts with -
 * the link area and the parameter area of the calls it makes - and below
 * the registers it saves; the size of the frame is the compiler's, from
 * the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The language.  The file is C++, as the game's own files are where
 *   this function lies: classes and their destructors are found all
 *   around it, and the source names the executable keeps end in `.cpp`.
 *   The code does not show it: the same statements in C give the same
 *   bytes (docs/COMPILER.md, the language of the game's files).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime, and `-ffunction-sections` places the function; neither is
 *   measured on the code.
 * * The record.  `struct sub_5BD540_ivec4` is 16 bytes aligned on 16 that
 *   the code copies whole: the compiler moves such a record in two
 *   registers that follow each other, two `ld` and then two `std`, as the
 *   disc does, where two doublewords copied apart take any two registers
 *   (docs/COMPILER.md, a record copied whole).  Its fields are not known:
 *   four `unsigned int` are written, and fields of four bytes or fewer
 *   give the same bytes.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_5BD540_s0`, `struct sub_5BD540_s1` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_5BD540` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_5BD540_ivec4 {
    unsigned int x;
    unsigned int y;
    unsigned int z;
    unsigned int w;
} __attribute__((aligned(16)));

struct sub_5BD540_s0;
struct sub_5BD540_s1;
struct sub_5BD540_s0 {
    char pad_0[0x4];
    struct sub_5BD540_s1 *f_4;
    char *f_8;
};
struct sub_5BD540_s1 {
    struct sub_5BD540_ivec4 f_0;
};

extern "C" {
extern struct sub_5BD540_s0 g_10690200[];
}

extern "C" void sub_5BD540(unsigned char p0)
{
    unsigned char l0;
    l0 = p0;
    char *v0 = g_10690200->f_8;
    struct sub_5BD540_s1 *v1 = g_10690200->f_4;
    g_10690200->f_8 = (v0 + 0x1);
    v1->f_0 = *(struct sub_5BD540_ivec4 const *)(&l0);
    g_10690200->f_4 = (struct sub_5BD540_s1 *)((char *)v1 + 0x10);
}
