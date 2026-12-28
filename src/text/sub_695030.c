/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00695030
 * Extent   : 0x00695030 .. 0x006950B4 (132 bytes, 33 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_81E7C0`, at 0x0081E7C0 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008AA444, 0x008AA448, 0x008AA44C, 0x008AA450 (disc),
 *            the slots of the four TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 132 bytes at
 *            0x00695030 are reproduced, the linked TOC entries hold what
 *            the disc's hold at their slots and the linked strings are
 *            the disc's bytes at the addresses the entries hold.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callee at
 * its retail address, its TOC entries at their slots and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_695030.c
 *     disc: match: 132 bytes at 0x695030, and its TOC entries at 0x8AA444,
 *       0x8AA448, 0x8AA44C, 0x8AA450, and its strings at 0x1002BF60,
 *       0x1002BF68, 0x1002BF78, 0x1002CE68
 *
 * What the code does
 * ------------------
 * It calls `sub_81E7C0` and passes it two arguments: its second argument
 * and the string `"title"`. It then calls `sub_81E7C0` and passes it two
 * arguments: the address 0x80 bytes into its second argument and the
 * string `"subtitle"`. It then calls `sub_81E7C0` and passes it two
 * arguments: the address 0x100 bytes into its second argument and the
 * string `"detail"`. It then calls `sub_81E7C0` and passes it two
 * arguments: the address 0x508 bytes into its second argument and the
 * string `""`. It writes 0 into the 32-bit field at 0x500 of the object
 * its second argument points to; it writes 1 into the 32-bit field at
 * 0x504 of the object its second argument points to.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callee is placed at the address the disc's own `bl` names, and the link
 * step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads four entries of the TOC, the first time with
 * `lwz r4,-0x5A18(r2)`; they follow each other, but the strings they hold
 * the addresses of do not.  The compiler writes a file's entries in the
 * order of their first use, so it writes the strings so too, and other
 * functions of the game's file read the ones between them first.  The
 * base is the module descriptor's for this function - one of the disc's
 * three - and the gate checks it; each slot is the base plus a
 * displacement of the code, the `Slots` line.  The gate compiles the file
 * to the compiler's assembly, gives each entry (`.tc32`) a section of its
 * own, and links each at the slot of the `Slots` line that holds its
 * value on the disc, one slot each; the SDK's linker computes the
 * displacements from the base, which it takes 0x8000 past the start of
 * the output's `.got`.  The bytes of the entries are compared too: an
 * entry that holds the address of a string is relocated to the literal of
 * the source; the gate gives each literal (what a label of `.rodata`
 * opens) a section of its own too, the link places it at the address the
 * disc's entry at the slot holds, and the gate compares its bytes with
 * the disc's there.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The file.  Other functions of the game's file read first the strings
 *   that lie between this function's; they are not written here, and the
 *   gate places each of the function's own strings where the disc has it.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_695030_s0` stands for what a pointer points to: only the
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
 * * The name.  `sub_695030` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_695030_s0;
struct sub_695030_s0 {
    char pad_0[0x500];
    unsigned int f_500;
    unsigned int f_504;
};

extern void sub_81E7C0(char *, char *);

void sub_695030(int p0, struct sub_695030_s0 *p1)
{
    sub_81E7C0(p1, "title");
    char *q0 = (char *)p1 + 0x80;
    sub_81E7C0(q0, "subtitle");
    char *q1 = (char *)p1 + 0x100;
    sub_81E7C0(q1, "detail");
    char *q2 = (char *)p1 + 0x508;
    sub_81E7C0(q2, "");
    p1->f_500 = 0;
    p1->f_504 = 1;
}
