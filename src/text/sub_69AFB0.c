/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An accessor with a switch: it returns a value it reads or computes.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0069AFB0
 * Extent   : 0x0069AFB0 .. 0x0069B018 (104 bytes, 26 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008AA55C, 0x008AA560, 0x008AA564, 0x008AA568 (disc),
 *            the slots of the four TOC entries it reads
 * Global   : `g_10675610`, at 0x10675610 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 104 bytes at
 *            0x0069AFB0 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entries
 * at their slots and the TOC base at the disc's; the code is compared
 * with the disc's bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_69AFB0.c
 *     disc: match: 104 bytes at 0x69AFB0, and its TOC entries at 0x8AA55C,
 *       0x8AA560, 0x8AA564, 0x8AA568
 *
 * What the code does
 * ------------------
 * It switches on `p0->f_0`: two values have a case each; for the others
 * it does nothing more. It returns a `float`.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends with the last of
 * its blocks, after the code of every test, and every byte of it is
 * compared.
 *
 * The TOC
 * -------
 * The function reads four entries of the TOC, the first time with
 * `lwz r9,-0x58F4(r2)`; they follow each other, but the code first reads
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
 * an entry that holds a constant is the constant itself, so the literal
 * of the source is checked bit for bit.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the leaf's values sit
 *   in the registers the renaming pass gives them, and the same source
 *   without the flag fails (docs/COMPILER.md, the link register).
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_69AFB0_s0`, `struct sub_69AFB0_s1` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The name.  `sub_69AFB0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_69AFB0_s0;
struct sub_69AFB0_s1;
struct sub_69AFB0_s0 {
    char pad_0[0x2D8];
    unsigned int f_2d8;
    char pad_2dc[0x4];
    unsigned int f_2e0;
};
struct sub_69AFB0_s1 {
    unsigned int f_0;
    char pad_4[0xD0];
    float f_d4;
};

extern struct sub_69AFB0_s0 g_10675610[];

float sub_69AFB0(struct sub_69AFB0_s1 *p0, float f0)
{
    switch (p0->f_0) {
    case 2:
        return 0.0f;
    case 4:
        return (f0 * ((p0->f_d4 * -0.6666667f) + 1.0f));
    default:
        if (p0->f_0 == 1 && (g_10675610->f_2e0 & 0x800) == 0
                && (g_10675610->f_2d8 & 0x400) == 0) {
            return 0.0f;
        } else {
            return f0;
        }
    }
}
