/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls seven functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0066F6D8
 * Extent   : 0x0066F6D8 .. 0x0066F7A0 (200 bytes, 50 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_668698`, at 0x00668698 (disc)
 * Callee   : `sub_6698E0`, at 0x006698E0 (disc)
 * Callee   : `sub_66AB40`, at 0x0066AB40 (disc)
 * Callee   : `sub_66C050`, at 0x0066C050 (disc)
 * Callee   : `sub_66CBF8`, at 0x0066CBF8 (disc)
 * Callee   : `sub_66CD70`, at 0x0066CD70 (disc)
 * Callee   : `sub_66DAD0`, at 0x0066DAD0 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A9F58 (disc), the first of the three TOC entries it reads
 * Strings  : 0x1002AF60 (disc), the file's string literals
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 200 bytes at
 *            0x0066F6D8 are reproduced, the linked TOC entries hold what
 *            the disc's hold at 0x008A9F58 and the linked strings are the
 *            disc's bytes at 0x1002AF60.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_66F6D8.c
 *     disc: match: 200 bytes at 0x66F6D8, and its TOC entries at 0x8A9F58,
 *       and its strings at 0x1002AF60
 *
 * What the code does
 * ------------------
 * It calls `sub_66AB40` and `sub_66DAD0`. It tests `r0 != 0 && r0 != 5`:
 * when it holds, it calls `sub_66CD70`. It calls `sub_66C050`. It tests
 * `r3 != 0`: when it holds, it calls `sub_66CBF8`. It calls `sub_668698`
 * and `sub_6698E0`. It returns an `int`.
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
 * The function reads three entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r5,-0x5F04(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes three four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a string
 * is relocated to the literal of the source, which the compiler writes
 * with the file's other strings, each on eight bytes, in the order of
 * their first use; the link places them at 0x1002AF60, the `Strings`
 * line, and the gate compares their bytes with the disc's.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The result of `sub_6698E0`, which the code ignores.  The routine
 *   returns a value: its own code writes `r3` last, and nothing reads it
 *   before the return (docs/COMPILER.md, an ignored result); the type of
 *   the value is not known.
 * * The result of `sub_66CBF8`, which the code ignores.  The routine
 *   returns a value: another caller reads `r3` after it calls it
 *   (docs/COMPILER.md, an ignored result); the type of the value is not
 *   known.
 * * The result of `sub_66CD70`, which the code ignores.  The routine
 *   returns a value: another caller reads `r3` after it calls it
 *   (docs/COMPILER.md, an ignored result); the type of the value is not
 *   known.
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
 *   does not show; `void` is written for a result the code drops, but
 *   where the program shows that the routine returns one.
 * * The name.  `sub_66F6D8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_668698(int, int);
extern int sub_6698E0(int, int);
extern int sub_66AB40(int, int);
extern int sub_66C050(int, int, char *);
extern int sub_66CBF8(int, char *, ...);
extern int sub_66CD70(int, int, char *);
extern void sub_66DAD0(int, int, int);

int sub_66F6D8(int p0)
{
    int r0 = sub_66AB40(p0, 2);
    sub_66DAD0(p0, 1, 5);
    if (r0 != 0 && r0 != 5) {
        sub_66CD70(p0, 2, "nil or table expected");
    }
    int r3 = sub_66C050(p0, 1, "__metatable");
    if (r3 != 0) {
        sub_66CBF8(p0, "cannot change a protected metatable");
    }
    sub_668698(p0, 2);
    sub_6698E0(p0, 1);
    return 1;
}
