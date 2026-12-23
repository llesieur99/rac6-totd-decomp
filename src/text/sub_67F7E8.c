/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls five functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0067F7E8
 * Extent   : 0x0067F7E8 .. 0x0067F87C (148 bytes, 37 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_668CC8`, at 0x00668CC8 (disc)
 * Callee   : `sub_66B918`, at 0x0066B918 (disc)
 * Callee   : `sub_66C468`, at 0x0066C468 (disc)
 * Callee   : `sub_66CBF8`, at 0x0066CBF8 (disc)
 * Callee   : `sub_66DAD0`, at 0x0066DAD0 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AA178 (disc), the first of the two TOC entries it reads
 * Function : `sub_67F330`, at 0x0067F330 (disc), its descriptor at 0x0087E300
 * Strings  : 0x1002B930 (disc), the file's string literals
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 148 bytes at
 *            0x0067F7E8 are reproduced, the linked TOC entries hold what
 *            the disc's hold at 0x008AA178 and the linked strings are the
 *            disc's bytes at 0x1002B930.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_67F7E8.c
 *     disc: match: 148 bytes at 0x67F7E8, and its TOC entries at 0x8AA178,
 *       and its strings at 0x1002B930
 *
 * What the code does
 * ------------------
 * It calls `sub_66DAD0` and `sub_66B918` and `sub_668CC8`. It tests
 * `r2 == 0`: when it holds, it calls `sub_66CBF8`. It calls `sub_66C468`.
 * It returns an `int`.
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
 * The function reads two entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r4,-0x5CE4(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes two four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a function
 * holds its descriptor's - in C, the function's name - and the link
 * places the name at the descriptor the disc has for it, the `Function`
 * line; the gate checks that this descriptor's first word is the
 * function's code and its second a TOC base; an entry that holds the
 * address of a string is relocated to the literal of the source, which
 * the compiler writes with the file's other strings, each on eight bytes,
 * in the order of their first use; the link places them at 0x1002B930,
 * the `Strings` line, and the gate compares their bytes with the disc's.
 *
 * The frame
 * ---------
 * The local `l0` is in the frame of 672 bytes, above the 112 bytes it
 * starts with - the link area and the parameter area of the calls it
 * makes - and below the registers it saves; the size of the frame is the
 * compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The function whose address the code takes.  Its type is not known:
 *   `void (void)` is written, and the address of a function is the same
 *   whatever its type.
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_67F7E8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_67F330(void);
extern int sub_668CC8(int, char *, char *);
extern void sub_66B918(int, char *);
extern void sub_66C468(char *);
extern void sub_66CBF8(int, char *, ...);
extern void sub_66DAD0(int, int, int);

int sub_67F7E8(int p0)
{
    char l0[528];
    sub_66DAD0(p0, 1, 6);
    sub_66B918(p0, l0);
    int r2 = sub_668CC8(p0, sub_67F330, l0);
    if (r2 == 0) {
        sub_66CBF8(p0, "unable to dump given function");
    }
    sub_66C468(l0);
    return 1;
}
