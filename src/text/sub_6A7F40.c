/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with a loop and two tests: it calls eleven functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006A7F40
 * Extent   : 0x006A7F40 .. 0x006A8130 (496 bytes, 124 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_668698`, at 0x00668698 (disc)
 * Callee   : `sub_668730`, at 0x00668730 (disc)
 * Callee   : `sub_668770`, at 0x00668770 (disc)
 * Callee   : `sub_6690D0`, at 0x006690D0 (disc)
 * Callee   : `sub_6695A0`, at 0x006695A0 (disc)
 * Callee   : `sub_669B08`, at 0x00669B08 (disc)
 * Callee   : `sub_669F58`, at 0x00669F58 (disc)
 * Callee   : `sub_66A160`, at 0x0066A160 (disc)
 * Callee   : `sub_66A308`, at 0x0066A308 (disc)
 * Callee   : `sub_66AB40`, at 0x0066AB40 (disc)
 * Callee   : `sub_66B738`, at 0x0066B738 (disc)
 * Callee   : `sub_66BC70`, at 0x0066BC70 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AA660 (disc), the TOC entry it reads
 * Strings  : 0x1002C0B8 (disc), the file's string literals
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 496 bytes at
 *            0x006A7F40 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AA660 and the linked strings are
 *            the disc's bytes at 0x1002C0B8.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6A7F40.c
 *     disc: match: 496 bytes at 0x6A7F40, and its TOC entries at 0x8AA660,
 *       and its strings at 0x1002C0B8
 *
 * What the code does
 * ------------------
 * It calls `sub_66B738` and `sub_669F58` and `sub_66BC70` and
 * `sub_66AB40`. It tests `r4 == 0`: when it holds, it calls `sub_668698`
 * and `sub_6690D0` and `sub_66BC70` and `sub_66A160` and `sub_669B08`. It
 * calls `sub_66B738` and `sub_668770` and `sub_669B08` and `sub_66BC70`
 * and `sub_669F58` and `sub_66AB40`. It tests `r10 == 5`: when it holds,
 * it calls `sub_668730` and loops. It calls `sub_668698`.
 *
 * The extent
 * ----------
 * A frame and eleven calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  Its last 4 bytes are a `nop` the assembler writes, and the
 * disc has it before the next function: the compiler aligns on eight
 * bytes the head of a loop and a label only a branch reaches
 * (`.p2align 3`), the function's section takes that alignment, and its
 * size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r4,-0x57FC(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds the address of a string is
 * relocated to the literal of the source, which the compiler writes with
 * the file's other strings, each on eight bytes, in the order of their
 * first use; the link places them at 0x1002C0B8, the `Strings` line, and
 * the gate compares their bytes with the disc's.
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
 * * The loop.  Its form - `for` when it counts down the count register,
 *   `while` when its test comes first, `do` ... `while` when the first
 *   round runs at once - and the width and signedness of its test are the
 *   code's, and give the disc's layout of the blocks.  Its variables are
 *   the values a round hands to the next, named by their order (`x`); the
 *   authors may have walked the same values another way - an index rather
 *   than a pointer, a count kept apart - that gives the same bytes.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_6A7F40` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_668698(int, int);
extern void sub_668730(int);
extern void sub_668770(int, int);
extern void sub_6690D0(int);
extern int sub_6695A0(int, int);
extern void sub_669B08(int, int);
extern void sub_669F58(int, int);
extern void sub_66A160(int, int);
extern void sub_66A308(int, int);
extern int sub_66AB40(int, int);
extern void sub_66B738(int, char *);
extern void sub_66BC70(int, char *);

void sub_6A7F40(int p0, int p1, int p2)
{
    sub_66B738(p0, "tolua_super");
    sub_669F58(p0, -0x2710);
    sub_66BC70(p0, p1);
    sub_669F58(p0, -2);
    int r4 = sub_66AB40(p0, -1);
    if (r4 == 0) {
        sub_668698(p0, -2);
        sub_6690D0(p0);
        sub_66BC70(p0, p1);
        sub_66A160(p0, -2);
        sub_669B08(p0, -4);
    }
    sub_66B738(p0, p2);
    sub_668770(p0, 1);
    sub_669B08(p0, -3);
    sub_66BC70(p0, p2);
    sub_669F58(p0, -3);
    int r10 = sub_66AB40(p0, -1);
    if (r10 == 5) {
        sub_668730(p0);
        while (sub_6695A0(p0, -2) != 0) {
            sub_66A160(p0, -2);
            sub_66A308(p0, -2);
            sub_669B08(p0, -5);
        }
    }
    sub_668698(p0, -4);
}
