/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with a loop and three tests: it calls ten functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0066F298
 * Extent   : 0x0066F298 .. 0x0066F440 (424 bytes, 106 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_668680`, at 0x00668680 (disc)
 * Callee   : `sub_668698`, at 0x00668698 (disc)
 * Callee   : `sub_669090`, at 0x00669090 (disc)
 * Callee   : `sub_66A058`, at 0x0066A058 (disc)
 * Callee   : `sub_66A160`, at 0x0066A160 (disc)
 * Callee   : `sub_66B078`, at 0x0066B078 (disc)
 * Callee   : `sub_66B738`, at 0x0066B738 (disc)
 * Callee   : `sub_66CBF8`, at 0x0066CBF8 (disc)
 * Callee   : `sub_8152D0`, at 0x008152D0 (disc)
 * Callee   : `sub_8153D0`, at 0x008153D0 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A9F38, 0x008A9F3C, 0x008A9F40 (disc),
 *            the slots of the three TOC entries it reads
 * Global   : `g_10143E30`, at 0x10143E30 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 424 bytes at
 *            0x0066F298 are reproduced, the linked TOC entries hold what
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_66F298.c
 *     disc: match: 424 bytes at 0x66F298, and its TOC entries at 0x8A9F38,
 *       0x8A9F3C, 0x8A9F40, and its strings at 0x1002AEB0, 0x1002AEC0
 *
 * What the code does
 * ------------------
 * It calls `sub_668680` and `sub_66B738` and `sub_66A058`. It tests
 * `r0 > 0`: when it holds, it loops and moves its variable on; otherwise
 * it moves its variable on. It calls `sub_8152D0`. It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and ten calls.  The start is in the module descriptor; the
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
 * The function reads three entries of the TOC, the first time with
 * `lwz r4,-0x5F24(r2)`; they follow each other, but the code first reads
 * them in another order than the disc lays them.  The compiler writes a
 * file's entries in the order of their first use, so another function of
 * the game's file reads one of them first, or the compiler's order of
 * their first use is not the code's.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * each slot is the base plus a displacement of the code, the `Slots`
 * line.  The gate compiles the file to the compiler's assembly, gives
 * each entry (`.tc32`) a section of its own, and links each at the slot
 * of the `Slots` line that holds its value on the disc, one slot each;
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address;
 * an entry that holds the address of a string is relocated to the literal
 * of the source; the gate gives each literal (what a label of `.rodata`
 * opens) a section of its own too, the link places it at the address the
 * disc's entry at the slot holds, and the gate compares its bytes with
 * the disc's there.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The result of `sub_8152D0`, which the code ignores.  The routine
 *   returns a value: another caller reads `r3` after it calls it
 *   (docs/COMPILER.md, an ignored result); the type of the value is not
 *   known.
 * * The result of `sub_8153D0`, which the code ignores.  The routine
 *   returns a value: another caller reads `r3` after it calls it
 *   (docs/COMPILER.md, an ignored result); the type of the value is not
 *   known.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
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
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops, but
 *   where the program shows that the routine returns one.
 * * The name.  `sub_66F298` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern char g_10143E30[];
extern int sub_668680(int);
extern void sub_668698(int, int);
extern void sub_669090(int, int, int);
extern void sub_66A058(int, int);
extern void sub_66A160(int, int);
extern char *sub_66B078(int, int);
extern void sub_66B738(int, char *);
extern int sub_66CBF8(int, char *, ...);
extern int sub_8152D0(int, char *);
extern int sub_8153D0(char *, char *);

int sub_66F298(int p0)
{
    char *x26;
    char *x48;
    int r0 = sub_668680(p0);
    sub_66B738(p0, "tostring");
    sub_66A058(p0, -0x2711);
    if (r0 > 0) {
        int x25 = 1;
        do {
            sub_66A160(p0, -1);
            sub_66A160(p0, (int)x25);
            sub_669090(p0, 1, 1);
            char *r7 = sub_66B078(p0, -1);
            if (r7 != 0) {
                if (x25 > 1) {
                    sub_8152D0(9, g_10143E30);
                }
                sub_8153D0(r7, g_10143E30);
                sub_668698(p0, -2);
            } else {
                int r13 =
                    sub_66CBF8(p0,
                               "`tostring' must return a string to `print'");
                return r13;
            }
            x25++;
            x26 = g_10143E30;
        } while (r0 >= x25);
        x48 = x26;
    } else {
        x48 = g_10143E30;
    }
    sub_8152D0(0xA, x48);
    return 0;
}
