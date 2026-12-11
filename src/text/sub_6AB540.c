/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls `sub_5BE9F8` and `sub_5BEE38`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006AB540
 * Extent   : 0x006AB540 .. 0x006AB5B4 (116 bytes, 29 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_5BE9F8`, at 0x005BE9F8 (disc)
 * Callee   : `sub_5BEE38`, at 0x005BEE38 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AA6C0 (disc), the first of the two TOC entries it reads
 * Global   : `g_100E6C6C`, at 0x100E6C6C (disc)
 * Strings  : 0x1002C388 (disc), the file's string literals
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 116 bytes at
 *            0x006AB540 are reproduced, the linked TOC entries hold what
 *            the disc's hold at 0x008AA6C0 and the linked strings are the
 *            disc's bytes at 0x1002C388.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6AB540.c
 *     disc: match: 116 bytes at 0x6AB540, and its TOC entries at 0x8AA6C0,
 *       and its strings at 0x1002C388
 *
 * What the code does
 * ------------------
 * It tests `g_100E6C6C->f_0 != -1`: when it holds, it calls `sub_5BE9F8`
 * and writes one field. It calls `sub_5BEE38` and writes one field.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r31,-0x579C(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes two four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address;
 * an entry that holds the address of a string is relocated to the literal
 * of the source, which the compiler writes with the file's other strings,
 * each on eight bytes, in the order of their first use; the link places
 * them at 0x1002C388, the `Strings` line, and the gate compares their
 * bytes with the disc's.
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
 *   `struct sub_6AB540_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_6AB540` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_6AB540_s0;
struct sub_6AB540_s0 {
    unsigned int f_0;
};

extern struct sub_6AB540_s0 g_100E6C6C[];
extern void sub_5BE9F8(char *);
extern unsigned int sub_5BEE38(char *, int, int, int, char *);

void sub_6AB540(int p0)
{
    if (g_100E6C6C->f_0 != -1) {
        sub_5BE9F8(g_100E6C6C->f_0);
        g_100E6C6C->f_0 = -1;
    }
    unsigned int r1 = sub_5BEE38("AI Heap", 0x10, 0x6000, 0x6000, p0);
    g_100E6C6C->f_0 = r1;
}
