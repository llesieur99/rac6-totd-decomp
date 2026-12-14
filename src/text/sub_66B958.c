/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls eight functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0066B958
 * Extent   : 0x0066B958 .. 0x0066BA38 (224 bytes, 56 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_668698`, at 0x00668698 (disc)
 * Callee   : `sub_669090`, at 0x00669090 (disc)
 * Callee   : `sub_66A058`, at 0x0066A058 (disc)
 * Callee   : `sub_66A308`, at 0x0066A308 (disc)
 * Callee   : `sub_66AB40`, at 0x0066AB40 (disc)
 * Callee   : `sub_66B078`, at 0x0066B078 (disc)
 * Callee   : `sub_66B738`, at 0x0066B738 (disc)
 * Callee   : `sub_8151C8`, at 0x008151C8 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A9E38, 0x008A9E3C, 0x008A9E40 (disc),
 *            the slots of the three TOC entries it reads
 * Global   : `g_10143E98`, at 0x10143E98 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 224 bytes at
 *            0x0066B958 are reproduced, the linked TOC entries hold what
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_66B958.c
 *     disc: match: 224 bytes at 0x66B958, and its TOC entries at 0x8A9E38,
 *       0x8A9E3C, 0x8A9E40, and its strings at 0x1002AC68, 0x1003F9C8
 *
 * What the code does
 * ------------------
 * It tests `p1 != 0`: when it holds, it calls `sub_66B738` and
 * `sub_66A058` and `sub_66AB40` and tests again.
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
 * The function reads three entries of the TOC, the first time with
 * `lwz r4,-0x6024(r2)`; they follow each other, but the code first reads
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
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_66B958` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern char g_10143E98[];
extern void sub_668698(char *, int);
extern void sub_669090(char *, int, int);
extern void sub_66A058(char *, int);
extern void sub_66A308(char *, int);
extern int sub_66AB40(char *, int);
extern char *sub_66B078(char *, int);
extern void sub_66B738(char *, char *);
extern void sub_8151C8(char *, char *, char *);

void sub_66B958(int p0, int p1)
{
    if (p1 != 0) {
        sub_66B738(p0, "_ALERT");
        sub_66A058(p0, -0x2711);
        int r2 = sub_66AB40(p0, -1);
        if (r2 == 6) {
            sub_66A308(p0, -2);
            sub_669090(p0, 1, 0);
        } else {
            char *r3 = sub_66B078(p0, -2);
            sub_8151C8(g_10143E98, "%s\n", r3);
            sub_668698(p0, -3);
        }
    }
}
