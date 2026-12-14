/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00695208
 * Extent   : 0x00695208 .. 0x006952D8 (208 bytes, 52 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_5C3A08`, at 0x005C3A08 (disc)
 * Callee   : `sub_7C006C`, at 0x007C006C (disc)
 * Callee   : `sub_7C3364`, at 0x007C3364 (disc)
 * Callee   : `sub_7CC338`, at 0x007CC338 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AA454 (disc), the TOC entry it reads
 * Global   : `g_10690D50`, at 0x10690D50 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 208 bytes at
 *            0x00695208 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008AA454.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_695208.c
 *     disc: match: 208 bytes at 0x695208, and its TOC entries at 0x8AA454
 *
 * What the code does
 * ------------------
 * It calls `sub_7C3364` and `sub_7CC338`. It tests
 * `sub_7C006C(r1, 0) != 0 || sub_5C3A08() != 0`: when it holds, it writes
 * one field and returns `-2`; otherwise it returns `0`. It returns an
 * `int`.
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
 * The function reads one entry of the TOC, the first time with
 * `lwz r9,-0x5A08(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds the address of a global is
 * relocated to the global, which the link places at its disc address.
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
 * * The checks in one value.  `c0` holds the failures of the tests as one
 *   `_Bool`, and the code they fail into comes once, at the end, after a
 *   `goto`: the compiler then lays out the failure after the first test
 *   and each later test away from it, as the disc does.  Generated
 *   bindings check their arguments so - in C++,
 *   `if (!a || !b) goto error;`, whose condition is a `bool` -; two
 *   `if`s, or C's `||` in the `if`, put the failure out of the way
 *   (docs/COMPILER.md, checks that fail into one block).
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_695208` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern char g_10690D50[];
extern unsigned char sub_5C3A08(void);
extern int sub_7C006C(char *, int);
extern char *sub_7C3364(void);
extern char *sub_7CC338(char *, int, char *, char *, int, char *);

int sub_695208(int p0, int p1, int p2)
{
    char *r0 = sub_7C3364();
    char *r1 = sub_7CC338(r0, 0, p0, p2, 0, p1);
    _Bool c0 = sub_7C006C(r1, 0) != 0 || sub_5C3A08() != 0;
    if (c0)
        goto e0;
    {
        return 0;
    }
e0:
    *(unsigned char *)g_10690D50 = 1;
    return -2;
}
