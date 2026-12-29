/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with no tests: it writes three fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5F3CF0`
 * Address  : 0x005F3CF0
 * Extent   : 0x005F3CF0 .. 0x005F3D9C (172 bytes, 43 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 172 bytes at
 *            0x005F3CF0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5F3CF0.cpp
 *     disc: match: 172 bytes at 0x5F3CF0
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
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_5F3CF0_s0`, `struct sub_5F3CF0_s1` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_5F3CF0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_5F3CF0_s0;
struct sub_5F3CF0_s1;
struct sub_5F3CF0_s0 {
    unsigned short f_0;
    unsigned short f_2;
    unsigned short f_4;
};
struct sub_5F3CF0_s1 {
    unsigned int f_0;
    unsigned int f_4;
    unsigned int f_8;
};

extern "C" void sub_5F3CF0(struct sub_5F3CF0_s0 *p0, struct sub_5F3CF0_s1 *p1)
{
    p1->f_0 =
        (((((int)((((short)p0->f_0 >> 0xA) & 0x1F)
                | (-(((short)p0->f_0 >> 0xA) & 0x1F))) >> 0x1F)
                        & ((((short)p0->f_0 >> 0xA) & 0x1F) + 0x70)) << 0x17)
                                | ((((short)p0->f_0 << 0x10) & 0x80000000)
                                        | ((p0->f_0 << 0xD) & 0x7FE000)));
    p1->f_4 =
        (((((int)((((short)p0->f_2 >> 0xA) & 0x1F)
                | (-(((short)p0->f_2 >> 0xA) & 0x1F))) >> 0x1F)
                        & ((((short)p0->f_2 >> 0xA) & 0x1F) + 0x70)) << 0x17)
                                | ((((short)p0->f_2 << 0x10) & 0x80000000)
                                        | ((p0->f_2 << 0xD) & 0x7FE000)));
    p1->f_8 =
        (((((int)((((short)p0->f_4 >> 0xA) & 0x1F)
                | (-(((short)p0->f_4 >> 0xA) & 0x1F))) >> 0x1F)
                        & ((((short)p0->f_4 >> 0xA) & 0x1F) + 0x70)) << 0x17)
                                | ((((short)p0->f_4 << 0x10) & 0x80000000)
                                        | ((p0->f_4 << 0xD) & 0x7FE000)));
}
