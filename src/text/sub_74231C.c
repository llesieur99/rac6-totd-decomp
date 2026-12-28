/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls `sub_734B04` and `sub_784C74`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0074231C
 * Extent   : 0x0074231C .. 0x0074236C (80 bytes, 20 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_734B04`, at 0x00734B04 (disc)
 * Callee   : `sub_784C74`, at 0x00784C74 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AC0A8 (disc), the TOC entry it reads
 * File TOC : 0x00857024 (disc), the file's own TOC (-mminimal-toc)
 * File slots : 0x00857044 (disc),
 *            the entry of that TOC the code reads
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 80 bytes at
 *            0x0074231C are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC0A8 and the linked entries of the
 *            file's TOC hold what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_74231C.c
 *     disc: match: 80 bytes at 0x74231C, and its TOC entries at 0x8AC0A8,
 *       and its file's TOC entries at 0x857044
 *
 * What the code does
 * ------------------
 * It calls `sub_734B04` and `sub_784C74` and returns `r1->f_0`. It
 * returns a `float`.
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
 * The function reads one entry of the TOC, with `lwz r30,-0x3DB4(r2)`:
 * the pointer to its file's own TOC.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  With -mminimal-toc the
 * compiler writes the file's entries in a section of the file's own
 * (`.toc1`), in the order of their first use, and in the TOC one entry
 * for the file, the address 0x8000 past their start (`.tc32`).  The code
 * reads one entry there, through the pointer, from -0x8000 on; the other
 * functions of the game's file read the ones before.  The gate lays each
 * entry the compiler writes, in the compiler's assembly, at the slot of
 * the `File slots` line that holds its value on the disc, one slot each,
 * and the assembler computes the displacements.  The bytes of the entries
 * are compared too: the pointer is the disc's, and an entry that holds a
 * float constant is the constant itself, its bits and four bytes of
 * zeros, so the literal of the source is checked bit for bit.
 *
 * The frame
 * ---------
 * The local `l0` is in the frame of 144 bytes, above the 112 bytes it
 * starts with - the link area and the parameter area of the calls it
 * makes - and below the registers it saves; the size of the frame is the
 * compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
 * * The level.  Only `-O1` gives these bytes: the same source at `-O2`
 *   fails (docs/COMPILER.md, the optimisation level is a property of the
 *   file).
 * * The TOC.  `-mminimal-toc` is the file's: the code reads its entries
 *   through a pointer to the file's own TOC, which only that option
 *   writes, and the same source without it fails (docs/COMPILER.md, the
 *   minimal TOC).  The gate lays the entries it reads at their slots;
 *   what the other functions of the game's file read is not reproduced
 *   here.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_74231C_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The constants.  `lfs` loads a single-precision float from the file's
 *   own TOC; the literal is written as a `float`, and the gate compares
 *   the entry's bits.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_74231C` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_74231C_s0;
struct sub_74231C_s0 {
    float f_0;
};

extern int sub_734B04(int);
extern char *sub_784C74(int, int, float *, int);

float sub_74231C(int p0)
{
    float l0;
    int r0 = sub_734B04(p0);
    l0 = 0.0f;
    struct sub_74231C_s0 *r1 = sub_784C74(r0, 0x2D, &l0, 1);
    return r1->f_0;
}
