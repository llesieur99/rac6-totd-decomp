/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with nine tests: it calls nine functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006C8998
 * Extent   : 0x006C8998 .. 0x006C8B60 (456 bytes, 114 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_668730`, at 0x00668730 (disc)
 * Callee   : `sub_669090`, at 0x00669090 (disc)
 * Callee   : `sub_669F58`, at 0x00669F58 (disc)
 * Callee   : `sub_66A058`, at 0x0066A058 (disc)
 * Callee   : `sub_66A160`, at 0x0066A160 (disc)
 * Callee   : `sub_66A940`, at 0x0066A940 (disc)
 * Callee   : `sub_66AA50`, at 0x0066AA50 (disc)
 * Callee   : `sub_66AB40`, at 0x0066AB40 (disc)
 * Callee   : `sub_66B738`, at 0x0066B738 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008AA8C8, 0x008AA978 (disc),
 *            the slots of the two TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 456 bytes at
 *            0x006C8998 are reproduced, the linked TOC entries hold what
 *            the disc's hold at their slots and the linked strings are
 *            the disc's bytes at the addresses the entries hold.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at their slots and the TOC base
 * at the disc's; the code is compared with the disc's bytes, and so are
 * the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6C8998.c
 *     disc: match: 456 bytes at 0x6C8998, and its TOC entries at 0x8AA8C8,
 *       0x8AA978, and its strings at 0x1002BC50, 0x1002C260
 *
 * What the code does
 * ------------------
 * It calls `sub_66B738` and `sub_669F58` and `sub_66AB40`. It tests
 * `r2 != 5`: when it holds, it calls `sub_66A940` and tests again;
 * otherwise it calls `sub_66A160` and `sub_669F58` and `sub_66AA50` and
 * tests again. It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and nine calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  Its last 4 bytes are a `nop` the assembler writes, and the
 * disc has it before the next function: the compiler aligns on eight
 * bytes a label only a branch reaches (`.p2align 3`), the function's
 * section takes that alignment, and its size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, the first time with
 * `lwz r4,-0x54E4(r2)`; they do not follow each other.  The compiler
 * writes a file's entries in the order of their first use, so other
 * functions of the game's file read the entries between them first.  The
 * base is the module descriptor's for this function - one of the disc's
 * three - and the gate checks it; each slot is the base plus a
 * displacement of the code, the `Slots` line.  The gate compiles the file
 * to the compiler's assembly, gives each entry (`.tc32`) a section of its
 * own, and links each at the slot of the `Slots` line that holds its
 * value on the disc, one slot each; the SDK's linker computes the
 * displacements from the base, which it takes 0x8000 past the start of
 * the output's `.got`.  The bytes of the entries are compared too: an
 * entry that holds the address of a string is relocated to the literal of
 * the source; the gate gives each literal (what a label of `.rodata`
 * opens) a section of its own too, the link places it at the address the
 * disc's entry at the slot holds, and the gate compares its bytes with
 * the disc's there.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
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
 * * The name.  `sub_6C8998` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_668730(int);
extern void sub_669090(int, int, int);
extern void sub_669F58(int, int);
extern void sub_66A058(int, int);
extern void sub_66A160(int, int);
extern int sub_66A940(int, int);
extern int sub_66AA50(int, int);
extern int sub_66AB40(int, int);
extern void sub_66B738(int, char *);

int sub_6C8998(int p0)
{
    int z = 1;
    sub_66B738(p0, ".get");
    sub_669F58(p0, -3);
    int r2 = sub_66AB40(p0, -1);
    if (r2 != 5) {
        int r3 = sub_66A940(p0, 1);
        if (r3 == 0) {
            sub_668730(p0);
        } else {
            sub_66B738(p0, "__index");
            sub_669F58(p0, -2);
            sub_66A160(p0, 1);
            sub_66A160(p0, 2);
            int r9 = sub_66AB40(p0, -1);
            if (r9 != 6) {
                int r10 = sub_66AB40(p0, -1);
                if (r10 == 5) {
                    sub_66A058(p0, -3);
                } else {
                    sub_668730(p0);
                }
            } else {
                sub_669090(p0, 2, 1);
            }
        }
    } else {
        sub_66A160(p0, 2);
        sub_669F58(p0, -2);
        int r15 = sub_66AA50(p0, -1);
        if (r15 != 0) {
            sub_669090(p0, 0, 1);
        } else {
            int r16 = sub_66AB40(p0, -1);
            if (r16 != 5) {
                int r3 = sub_66A940(p0, 1);
                if (r3 != 0) {
                    sub_66B738(p0, "__index");
                    sub_669F58(p0, -2);
                    sub_66A160(p0, 1);
                    sub_66A160(p0, 2);
                    int r9 = sub_66AB40(p0, -1);
                    if (r9 != 6) {
                        int r10 = sub_66AB40(p0, -1);
                        if (r10 == 5) {
                            sub_66A058(p0, -3);
                        } else {
                            sub_668730(p0);
                        }
                    } else {
                        sub_669090(p0, 2, 1);
                    }
                } else {
                    sub_668730(p0);
                }
            }
        }
    }
    return z;
}
