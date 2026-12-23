/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls `sub_6D8F40`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007046D8
 * Extent   : 0x007046D8 .. 0x0070473C (100 bytes, 25 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_6D8F40`, at 0x006D8F40 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008ABC7C, 0x008ABC98, 0x008ABC9C (disc),
 *            the slots of the three TOC entries it reads
 * Global   : `g_10850224`, at 0x10850224 (disc)
 * Global   : `g_10850228`, at 0x10850228 (disc)
 * Global   : `g_1085022C`, at 0x1085022C (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 100 bytes at
 *            0x007046D8 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, and linked at the measured address, with the callee at
 * its retail address, its TOC entries at their slots and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7046D8.c
 *     disc: match: 100 bytes at 0x7046D8, and its TOC entries at 0x8ABC7C,
 *       0x8ABC98, 0x8ABC9C
 *
 * What the code does
 * ------------------
 * It writes 0 into the byte at 0x0 of the global `g_1085022C`. It calls
 * `sub_6D8F40` and passes it three arguments: the 32-bit field at 0x0 of
 * the global `g_10850228`; 0; and a value computed from the 32-bit field
 * at 0x0 of the global `g_10850224` and the 32-bit field at 0x0 of the
 * global `g_10850228`. It copies the 32-bit field at 0x0 of the global
 * `g_10850228` to the 32-bit field at 0x0 of the global `g_10850224`.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callee is placed at the address the disc's own `bl` names, and the link
 * step applies the SDK's call rule.  `sub_6D8F40` is not a function of
 * the game but a TOC-adjusting stub the linker put between the functions:
 * the call goes through it, and the link step writes the TOC restore
 * after the call, as the disc has it (docs/ABI.md, the stub groups and
 * the import stubs).
 *
 * The TOC
 * -------
 * The function reads three entries of the TOC, the first time with
 * `lwz r28,-0x41E0(r2)`; they do not follow each other.  The compiler
 * writes a file's entries in the order of their first use, so other
 * functions of the game's file read the entries between them first.  The
 * base is the module descriptor's for this function - one of the disc's
 * three - and the gate checks it; each slot is the base plus a
 * displacement of the code, the `Slots` line.  The gate compiles the file
 * to the compiler's assembly, gives each entry (`.tc32`) a section of its
 * own, and links each at the slot of the `Slots` line that holds its
 * value on the disc, one slot each; the SDK's linker computes the
 * displacements from the base, which it takes 0x8000 past the start of
 * the output's `.got`.  The bytes of the entries are compared too: an
 * entry that holds the address of a global is relocated to the global,
 * which the link places at its disc address.
 *
 * What is still a hypothesis
 * --------------------------
 * * The arguments of `sub_6D8F40`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The result of `sub_6D8F40`, which the code ignores.  The routine
 *   returns a value: it calls nothing, works on a copy of its first
 *   argument and leaves the argument itself in `r3` (docs/COMPILER.md, an
 *   ignored result); the type of the value is not known.
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_7046D8_s0`, `struct sub_7046D8_s1`,
 *   `struct sub_7046D8_s2` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The globals.  Their types are not known: a global the code reaches by
 *   fields is declared as an array of the structure the code reaches,
 *   which places its first field at the global's address; `g_` and the
 *   address on the disc make their aliases.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops, but
 *   where the program shows that the routine returns one.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_7046D8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_7046D8_s0;
struct sub_7046D8_s1;
struct sub_7046D8_s2;
struct sub_7046D8_s0 {
    unsigned int f_0;
};
struct sub_7046D8_s1 {
    unsigned int f_0;
};
struct sub_7046D8_s2 {
    _Bool f_0;
};

extern struct sub_7046D8_s0 g_10850224[];
extern struct sub_7046D8_s1 g_10850228[];
extern struct sub_7046D8_s2 g_1085022C[];
extern char *sub_6D8F40(unsigned int, unsigned int, char *);

void sub_7046D8(void)
{
    g_1085022C->f_0 = 0;
    sub_6D8F40(g_10850228->f_0, 0, (g_10850224->f_0 - g_10850228->f_0));
    g_10850224->f_0 = g_10850228->f_0;
}
