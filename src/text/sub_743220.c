/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls five functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00743220
 * Extent   : 0x00743220 .. 0x007432D0 (176 bytes, 44 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_6687A0`, at 0x006687A0 (disc)
 * Callee   : `sub_668E50`, at 0x00668E50 (disc)
 * Callee   : `sub_669C20`, at 0x00669C20 (disc)
 * Callee   : `sub_66A308`, at 0x0066A308 (disc)
 * Callee   : `sub_66B738`, at 0x0066B738 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AC0AC (disc), the TOC entry it reads
 * Function : `sub_74360C`, at 0x0074360C (disc), its descriptor at 0x00882D88
 * File TOC : 0x0085705C (disc), the file's own TOC (-mminimal-toc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 176 bytes at
 *            0x00743220 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC0AC and the linked file's TOC is
 *            the disc's bytes at 0x0085705C.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_743220.c
 *     disc: match: 176 bytes at 0x743220, and its TOC entries at 0x8AC0AC,
 *       and its file's TOC at 0x85705C
 *
 * What the code does
 * ------------------
 * It calls `sub_6687A0` and `sub_668E50` and `sub_66B738` and
 * `sub_66A308` and `sub_669C20`.
 *
 * The extent
 * ----------
 * A frame and five calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, with `lwz r30,-0x3DB0(r2)`:
 * the pointer to its file's own TOC.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  With -mminimal-toc the
 * compiler writes the file's entries in a section of the file's own
 * (`.toc1`), in the order of their first use, a global's address on four
 * bytes and a float on eight, and in the TOC one entry for the file, the
 * address 0x8000 past their start (`.tc32`).  The code reads one entry
 * there, through the pointer, from -0x8000 on: they are the first of the
 * file's.  The link places the TOC entry at the slot and the file's TOC
 * at 0x85705C, the `File TOC` line, and the gate compares the bytes of
 * both with the disc's: the pointer is the disc's, and the entries hold
 * what the disc's hold.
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
 *   minimal TOC).  The entries it reads are the first of the file's TOC,
 *   where a file that holds this function alone lays them; what the other
 *   functions of the game's file read is not reproduced here.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_743220_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The function whose address the code takes.  Its type is not known:
 *   `void (void)` is written, and the address of a function is the same
 *   whatever its type.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_743220` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_743220_s0;
struct sub_743220_s0 {
    unsigned int f_0;
};

extern void sub_74360C(void);
extern void sub_6687A0(unsigned int, int);
extern void sub_668E50(unsigned int, char *, int);
extern void sub_669C20(unsigned int, int);
extern void sub_66A308(unsigned int, int);
extern void sub_66B738(unsigned int, int);

void sub_743220(struct sub_743220_s0 *p0, int p1, int p2, int p3)
{
    sub_6687A0(p0->f_0, p2);
    sub_6687A0(p0->f_0, p3);
    sub_668E50(p0->f_0, sub_74360C, 2);
    sub_66B738(p0->f_0, p1);
    sub_66A308(p0->f_0, -2);
    sub_669C20(p0->f_0, -0x2711);
}
