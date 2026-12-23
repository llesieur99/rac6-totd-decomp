/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls eight functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006A84D0
 * Extent   : 0x006A84D0 .. 0x006A85C4 (244 bytes, 61 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_668698`, at 0x00668698 (disc)
 * Callee   : `sub_6687A0`, at 0x006687A0 (disc)
 * Callee   : `sub_669B08`, at 0x00669B08 (disc)
 * Callee   : `sub_669F58`, at 0x00669F58 (disc)
 * Callee   : `sub_66A6C0`, at 0x0066A6C0 (disc)
 * Callee   : `sub_66A940`, at 0x0066A940 (disc)
 * Callee   : `sub_66AB40`, at 0x0066AB40 (disc)
 * Callee   : `sub_66B738`, at 0x0066B738 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AA66C (disc), the TOC entry it reads
 * Strings  : 0x1002C2D0 (disc), the file's string literals
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 244 bytes at
 *            0x006A84D0 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AA66C and the linked strings are
 *            the disc's bytes at 0x1002C2D0.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6A84D0.c
 *     disc: match: 244 bytes at 0x6A84D0, and its TOC entries at 0x8AA66C,
 *       and its strings at 0x1002C2D0
 *
 * What the code does
 * ------------------
 * It calls `sub_66A6C0` and `sub_66B738` and `sub_669F58` and
 * `sub_6687A0` and `sub_66AB40`. It tests `r5 == 0`: when it holds, it
 * calls `sub_6687A0` and `sub_66A940` and `sub_669B08` and sets the
 * result to `1`; otherwise it sets the result to `0`. It calls
 * `sub_668698`. It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and eight calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r4,-0x57F0(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds the address of a string is
 * relocated to the literal of the source, which the compiler writes with
 * the file's other strings, each on eight bytes, in the order of their
 * first use; the link places them at 0x1002C2D0, the `Strings` line, and
 * the gate compares their bytes with the disc's.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The result of `sub_66A940`, which the code ignores.  The routine
 *   returns a value: another caller reads `r3` after it calls it
 *   (docs/COMPILER.md, an ignored result); the type of the value is not
 *   known.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_6A84D0_s0` stands for what a pointer points to: only the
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
 * * The result.  A variable holds the value each side gives, and one
 *   `return` hands it on: on the disc, the sides' values meet before the
 *   return.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops, but
 *   where the program shows that the routine returns one.
 * * The name.  `sub_6A84D0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_6A84D0_s0;
struct sub_6A84D0_s0 {
    unsigned int f_0;
};

extern void sub_668698(int, int);
extern void sub_6687A0(int, unsigned int);
extern void sub_669B08(int, int);
extern void sub_669F58(int, int);
extern char *sub_66A6C0(int, int);
extern int sub_66A940(int, int);
extern int sub_66AB40(int, int);
extern void sub_66B738(int, char *);

int sub_6A84D0(int p0, int p1)
{
    struct sub_6A84D0_s0 *r0 = sub_66A6C0(p0, p1);
    unsigned int v0 = r0->f_0;
    sub_66B738(p0, "tolua_gc");
    sub_669F58(p0, -0x2710);
    sub_6687A0(p0, v0);
    sub_669F58(p0, -2);
    int r5 = sub_66AB40(p0, -1);
    int rv0;
    if (r5 == 0) {
        sub_6687A0(p0, v0);
        sub_66A940(p0, p1);
        sub_669B08(p0, -4);
        rv0 = 1;
    } else {
        rv0 = 0;
    }
    sub_668698(p0, -3);
    return rv0;
}
