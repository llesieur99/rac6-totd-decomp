/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls `sub_814448`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006F6A38
 * Extent   : 0x006F6A38 .. 0x006F6AC8 (144 bytes, 36 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_814448`, at 0x00814448 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AB948 (disc), the first of the four TOC entries it reads
 * Global   : `g_100FB080`, at 0x100FB080 (disc)
 * Global   : `g_10846CB0`, at 0x10846CB0 (disc)
 * Global   : `g_10846CB8`, at 0x10846CB8 (disc)
 * Function : `sub_6F6B20`, at 0x006F6B20 (disc), its descriptor at 0x00881548
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 144 bytes at
 *            0x006F6A38 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008AB948.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, and linked at the measured address, with the callee at
 * its retail address, its TOC entries at the slot and the TOC base at the
 * disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6F6A38.c
 *     disc: match: 144 bytes at 0x6F6A38, and its TOC entries at 0x8AB948
 *
 * What the code does
 * ------------------
 * It tests `*(const signed char *)s0 == 0`: when it holds, it writes two
 * fields. It calls `sub_814448` and writes seven fields. It returns a
 * `char *`.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.
 *
 * The TOC
 * -------
 * The function reads four entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r11,-0x4514(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes four four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address;
 * an entry that holds the address of a function holds its descriptor's -
 * in C, the function's name - and the link places the name at the
 * descriptor the disc has for it, the `Function` line; the gate checks
 * that this descriptor's first word is the function's code and its second
 * a TOC base.
 *
 * What is still a hypothesis
 * --------------------------
 * * The arguments of `sub_814448`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_6F6A38_s0` stands for what a pointer points to: only the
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
 * * The globals.  Their types are not known: a global the code reaches by
 *   fields is declared as an array of the structure the code reaches,
 *   which places its first field at the global's address; `g_` and the
 *   address on the disc make their aliases.
 * * The function whose address the code takes.  Its type is not known:
 *   `void (void)` is written, and the address of a function is the same
 *   whatever its type.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_6F6A38` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_6F6A38_s0;
struct sub_6F6A38_s0 {
    char pad_0[0x4];
    unsigned int f_4;
    unsigned int f_8;
    char pad_c[0x4];
    unsigned int f_10;
    unsigned int f_14;
    unsigned int f_18;
    unsigned int f_1c;
    unsigned int f_20;
};

extern void sub_6F6B20(void);
extern char g_100FB080[];
extern char g_10846CB0[];
extern struct sub_6F6A38_s0 g_10846CB8[];
extern int sub_814448(int);

char *sub_6F6A38(int p0)
{
    int s0 = g_10846CB0 + 0x0;
    if (*(const signed char *)s0 == 0) {
        g_10846CB8->f_4 = *(const signed char *)s0;
        *(unsigned char *)s0 = 1;
    }
    int r0 = sub_814448(p0);
    g_10846CB8->f_4 = (~r0);
    g_10846CB8->f_14 = 0x10160;
    g_10846CB8->f_8 = sub_6F6B20;
    g_10846CB8->f_10 = g_100FB080;
    g_10846CB8->f_18 = 0x50;
    g_10846CB8->f_1c = 0x4000;
    g_10846CB8->f_20 = 0xDC70;
    return g_10846CB8;
}
