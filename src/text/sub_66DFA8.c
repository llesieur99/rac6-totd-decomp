/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls five functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0066DFA8
 * Extent   : 0x0066DFA8 .. 0x0066E0C8 (288 bytes, 72 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_6685F0`, at 0x006685F0 (disc)
 * Callee   : `sub_668680`, at 0x00668680 (disc)
 * Callee   : `sub_6688D0`, at 0x006688D0 (disc)
 * Callee   : `sub_66CBF8`, at 0x0066CBF8 (disc)
 * Callee   : `sub_6725D8`, at 0x006725D8 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A9EB0, 0x008A9EB4 (disc),
 *            the slots of the two TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 288 bytes at
 *            0x0066DFA8 are reproduced, the linked TOC entries hold what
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_66DFA8.c
 *     disc: match: 288 bytes at 0x66DFA8, and its TOC entries at 0x8A9EB0,
 *       0x8A9EB4, and its strings at 0x1002AD70, 0x1002AD90
 *
 * What the code does
 * ------------------
 * It calls `sub_6688D0`. It tests `r0 == 0`: when it holds, it calls
 * `sub_66CBF8`. It calls `sub_6685F0` and `sub_6725D8`. It tests
 * `r2 == 0`: when it holds, it calls `sub_668680` and `sub_6688D0` and
 * `sub_6685F0`, tests again and returns `r3`; otherwise it calls
 * `sub_6685F0` and returns `-1`. It returns an `int`.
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
 * The function reads two entries of the TOC, the first time with
 * `lwz r4,-0x5FAC(r2)`; they follow each other, but the code first reads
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
 * entries are compared too: an entry that holds the address of a string
 * is relocated to the literal of the source; the gate gives each literal
 * (what a label of `.rodata` opens) a section of its own too, the link
 * places it at the address the disc's entry at the slot holds, and the
 * gate compares its bytes with the disc's there.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_66DFA8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_6685F0(char *, char *, int);
extern int sub_668680(char *);
extern int sub_6688D0(char *, int);
extern void sub_66CBF8(char *, char *);
extern int sub_6725D8(char *, int);

int sub_66DFA8(int p0, char *p1, int p2)
{
    int r0 = sub_6688D0(p1, p2);
    if (r0 == 0) {
        sub_66CBF8(p0, "too many arguments to resume");
    }
    sub_6685F0(p0, p1, p2);
    int r2 = sub_6725D8(p1, p2);
    if (r2 == 0) {
        int r3 = sub_668680(p1);
        int r4 = sub_6688D0(p0, (int)r3);
        if (r4 == 0) {
            sub_66CBF8(p0, "too many results to resume");
        }
        sub_6685F0(p1, p0, (int)r3);
        return r3;
    } else {
        sub_6685F0(p1, p0, 1);
        return -1;
    }
}
