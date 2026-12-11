/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls seven functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006C8660
 * Extent   : 0x006C8660 .. 0x006C8730 (208 bytes, 52 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_668680`, at 0x00668680 (disc)
 * Callee   : `sub_669090`, at 0x00669090 (disc)
 * Callee   : `sub_669F58`, at 0x00669F58 (disc)
 * Callee   : `sub_66A308`, at 0x0066A308 (disc)
 * Callee   : `sub_66AB40`, at 0x0066AB40 (disc)
 * Callee   : `sub_66B738`, at 0x0066B738 (disc)
 * Callee   : `sub_6A6780`, at 0x006A6780 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AA94C (disc), the first of the two TOC entries it reads
 * Strings  : 0x1002C8B0 (disc), the file's string literals
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 208 bytes at
 *            0x006C8660 are reproduced, the linked TOC entries hold what
 *            the disc's hold at 0x008AA94C and the linked strings are the
 *            disc's bytes at 0x1002C8B0.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6C8660.c
 *     disc: match: 208 bytes at 0x6C8660, and its TOC entries at 0x8AA94C,
 *       and its strings at 0x1002C8B0
 *
 * What the code does
 * ------------------
 * It calls `sub_66AB40`. It tests `r0 == 5`: when it holds, it calls
 * `sub_66B738` and `sub_669F58` and `sub_66AB40` and tests again. It
 * calls `sub_6A6780`. It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and seven calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r4,-0x550C(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes two four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a string
 * is relocated to the literal of the source, which the compiler writes
 * with the file's other strings, each on eight bytes, in the order of
 * their first use; the link places them at 0x1002C8B0, the `Strings`
 * line, and the gate compares their bytes with the disc's.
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_6C8660` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern char *sub_668680(int);
extern void sub_669090(int, int, int);
extern void sub_669F58(int, int);
extern void sub_66A308(int, int);
extern int sub_66AB40(int, int);
extern void sub_66B738(int, char *);
extern void sub_6A6780(int, char *, int);

int sub_6C8660(int p0)
{
    int r0 = sub_66AB40(p0, 1);
    if (r0 == 5) {
        sub_66B738(p0, ".call");
        sub_669F58(p0, 1);
        int r4 = sub_66AB40(p0, -1);
        if (r4 == 6) {
            sub_66A308(p0, 1);
            char *r6 = sub_668680(p0);
            sub_669090(p0, (int)(r6 - 0x1), 1);
            return 1;
        }
    }
    sub_6A6780(p0, "Attempt to call a non-callable object.", 0);
    return 0;
}
