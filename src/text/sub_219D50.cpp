/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls `sub_1E0DE8`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_219D50`
 * Address  : 0x00219D50
 * Extent   : 0x00219D50 .. 0x00219DE8 (152 bytes, 38 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_1E0DE8`, at 0x001E0DE8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 152 bytes at
 *            0x00219D50 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_219D50.cpp
 *     disc: match: 152 bytes at 0x219D50
 *
 * What the code does
 * ------------------
 * It calls `sub_1E0DE8` and writes seven fields.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.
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
 *   `struct sub_219D50_s0`, `struct sub_219D50_s1`,
 *   `struct sub_219D50_s2` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_219D50` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_219D50_s0;
struct sub_219D50_s1;
struct sub_219D50_s2;
struct sub_219D50_s0 {
    char pad_0[0x158];
    unsigned int f_158;
    unsigned int f_15c;
    char pad_160[0x5];
    unsigned char f_165;
    char pad_166[0x4E];
    unsigned char f_1b4;
};
struct sub_219D50_s1 {
    char pad_0[0x1770];
    unsigned char f_1770;
    char pad_1771[0x43];
    unsigned int f_17b4;
};
struct sub_219D50_s2 {
    char pad_0[0x14];
    struct sub_219D50_s1 *f_14;
};

extern "C" {
extern char *sub_1E0DE8(void *);
}

extern "C" void sub_219D50(struct sub_219D50_s2 *p0)
{
    struct sub_219D50_s0 *q0 =
        (struct sub_219D50_s0 *)((char *)p0->f_14 + 0x1E00);
    q0->f_15c = (q0->f_15c & 0xFFFFFFFE);
    q0->f_1b4 = 1;
    q0->f_165 = 1;
    q0->f_158 = (q0->f_158 & 0xFFFFFFFE);
    char *r0 = sub_1E0DE8(p0->f_14);
    *(unsigned char *)((r0 + 0x10000) - 0x77DE) = 0;
    (p0->f_14)->f_17b4 = ((p0->f_14)->f_17b4 & 0xFFFFFFFB);
    (p0->f_14)->f_1770 = 1;
}
