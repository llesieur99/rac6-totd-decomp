/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls six functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007497B4
 * Extent   : 0x007497B4 .. 0x00749888 (212 bytes, 53 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_6A5C68`, at 0x006A5C68 (disc)
 * Callee   : `sub_6A5FC8`, at 0x006A5FC8 (disc)
 * Callee   : `sub_6A6780`, at 0x006A6780 (disc)
 * Callee   : `sub_6A9540`, at 0x006A9540 (disc)
 * Callee   : `sub_6A9E78`, at 0x006A9E78 (disc)
 * Callee   : `sub_7A5C34`, at 0x007A5C34 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AC0C8 (disc), the TOC entry it reads
 * File TOC : 0x008571F4 (disc), the file's own TOC (-mminimal-toc)
 * File slots : 0x00857204, 0x00857208 (disc),
 *            the two entries of that TOC the code reads
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 212 bytes at
 *            0x007497B4 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC0C8, the linked strings are the
 *            disc's bytes at the addresses the entries hold and the
 *            linked entries of the file's TOC hold what the disc's hold
 *            at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7497B4.c
 *     disc: match: 212 bytes at 0x7497B4, and its TOC entries at 0x8AC0C8,
 *       and its file's TOC entries at 0x857204, 0x857208,
 *       and its strings at 0x10037F50, 0x10038898
 *
 * What the code does
 * ------------------
 * It tests a condition: when it holds, it calls `sub_6A6780` and returns
 * `0`; otherwise it calls `sub_6A9E78` and `sub_7A5C34` and `sub_6A9540`
 * and returns `1`. It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and six calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, with `lwz r30,-0x3D94(r2)`:
 * the pointer to its file's own TOC.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  With -mminimal-toc the
 * compiler writes the file's entries in a section of the file's own
 * (`.toc1`), in the order of their first use, and in the TOC one entry
 * for the file, the address 0x8000 past their start (`.tc32`).  The code
 * reads two entries there, through the pointer, from -0x8000 on; the
 * other functions of the game's file read the ones before.  The gate lays
 * each entry the compiler writes, in the compiler's assembly, at the slot
 * of the `File slots` line that holds its value on the disc, one slot
 * each, and the assembler computes the displacements.  The bytes of the
 * entries are compared too: the pointer is the disc's, and an entry that
 * holds the address of a string is relocated to the literal of the
 * source, which the link places at the address the disc's entry holds,
 * and the gate compares its bytes with the disc's there.
 *
 * The frame
 * ---------
 * The local `l0` is in the frame of 160 bytes, above the 112 bytes it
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
 * * The checks in one value.  `c0` holds the failures of the tests as one
 *   `_Bool`, and the code they fail into comes once, at the end, after a
 *   `goto`: the compiler then lays out the failure after the first test
 *   and each later test away from it, as the disc does.  Generated
 *   bindings check their arguments so - in C++,
 *   `if (!a || !b) goto error;`, whose condition is a `bool` -; two
 *   `if`s, or C's `||` in the `if`, put the failure out of the way
 *   (docs/COMPILER.md, checks that fail into one block).
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_7497B4` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern char *sub_6A5C68(int, int, int, char *);
extern char *sub_6A5FC8(int, int, char *);
extern void sub_6A6780(int, char *, unsigned int *);
extern void sub_6A9540(int, int, char *);
extern int sub_6A9E78(int, int, int);
extern int sub_7A5C34(int, int);

int sub_7497B4(int p0)
{
    unsigned int l0;
    _Bool c0 = sub_6A5C68(p0, 1, 0, &l0) == 0 || sub_6A5FC8(p0, 2, &l0) == 0;
    if (c0)
        goto e0;
    {
        int r3 = sub_6A9E78(p0, 1, 0);
        int r4 = sub_7A5C34(p0, r3);
        sub_6A9540(p0, r4, "CLuaObjectElement");
        return 1;
    }
e0:
    sub_6A6780(p0, "#ferror in function 'createElement'.", &l0);
    return 0;
}
