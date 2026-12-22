/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007494F8
 * Extent   : 0x007494F8 .. 0x007496C8 (464 bytes, 116 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_6A5FC8`, at 0x006A5FC8 (disc)
 * Callee   : `sub_6A6780`, at 0x006A6780 (disc)
 * Callee   : `sub_6A9D78`, at 0x006A9D78 (disc)
 * Callee   : `sub_7A5DA4`, at 0x007A5DA4 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AC0C8 (disc), the TOC entry it reads
 * Strings  : 0x10038820 (disc), the file's string literals
 * File TOC : 0x008571F4 (disc), the file's own TOC (-mminimal-toc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 464 bytes at
 *            0x007494F8 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC0C8, the linked strings are the
 *            disc's bytes at 0x10038820 and the linked file's TOC is the
 *            disc's bytes at 0x008571F4.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7494F8.c
 *     disc: match: 464 bytes at 0x7494F8, and its TOC entries at 0x8AC0C8,
 *       and its strings at 0x10038820,
 *       and its file's TOC at 0x8571F4
 *
 * What the code does
 * ------------------
 * It calls `sub_6A5FC8`. It tests `r0 != 0`: when it holds, it calls
 * `sub_6A9D78` and `sub_7A5DA4`; otherwise it calls `sub_6A6780`. It
 * returns an `int`.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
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
 * (`.toc1`), in the order of their first use, a global's address on four
 * bytes and a float on eight, and in the TOC one entry for the file, the
 * address 0x8000 past their start (`.tc32`).  The code reads one entry
 * there, through the pointer, from -0x8000 on: they are the first of the
 * file's.  The link places the TOC entry at the slot and the file's TOC
 * at 0x8571F4, the `File TOC` line, and the gate compares the bytes of
 * both with the disc's: the pointer is the disc's, and the entries hold
 * what the disc's hold.
 *
 * The frame
 * ---------
 * The local `l0` is in the frame of 256 bytes, above the 112 bytes it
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
 *   minimal TOC).  The entries it reads are the first of the file's TOC,
 *   where a file that holds this function alone lays them; what the other
 *   functions of the game's file read is not reproduced here.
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
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_7494F8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern char *sub_6A5FC8(int, int, unsigned int *);
extern void sub_6A6780(int, char *, unsigned int *);
extern int sub_6A9D78(int, int, int);
extern void sub_7A5DA4(int, int, int, int, int, int, int, int, int, int, int);

int sub_7494F8(int p0)
{
    unsigned int l0;
    char *r0 = sub_6A5FC8(p0, 0xB, &l0);
    if (r0 != 0) {
        int r1 = sub_6A9D78(p0, 1, 0);
        int r2 = sub_6A9D78(p0, 2, 0);
        int r3 = sub_6A9D78(p0, 3, 0);
        int r4 = sub_6A9D78(p0, 4, 0);
        int r5 = sub_6A9D78(p0, 5, 0);
        int r6 = sub_6A9D78(p0, 6, 0);
        int r7 = sub_6A9D78(p0, 7, 0);
        int r8 = sub_6A9D78(p0, 8, 0);
        int r9 = sub_6A9D78(p0, 9, 0);
        int r10 = sub_6A9D78(p0, 0xA, 0);
        sub_7A5DA4(p0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10);
    } else {
        sub_6A6780(p0, "#ferror in function 'output'.", &l0);
    }
    return 0;
}
