/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with one test: it writes 32 fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00333C10
 * Extent   : 0x00333C10 .. 0x00333CF0 (224 bytes, 56 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A0EB8, 0x008A0ED0, 0x008A0ED4, 0x008A0ED8,
 *            0x008A0EDC, 0x008A0EE0, 0x008A0EE4, 0x008A0EE8,
 *            0x008A0EEC, 0x008A0EF0, 0x008A0EF4, 0x008A0EF8,
 *            0x008A0EFC, 0x008A0F00, 0x008A0F04, 0x008A0F08 (disc),
 *            the slots of the 16 TOC entries it reads
 * Global   : `g_101EF9E0`, at 0x101EF9E0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 224 bytes at
 *            0x00333C10 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entries
 * at their slots and the TOC base at the disc's; the code is compared
 * with the disc's bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_333C10.c
 *     disc: match: 224 bytes at 0x333C10, and its TOC entries at 0x8A0EB8,
 *       0x8A0ED0, 0x8A0ED4, 0x8A0ED8, 0x8A0EDC, 0x8A0EE0, 0x8A0EE4, 0x8A0EE8,
 *       0x8A0EEC, 0x8A0EF0, 0x8A0EF4, 0x8A0EF8, 0x8A0EFC, 0x8A0F00, 0x8A0F04,
 *       0x8A0F08
 *
 * What the code does
 * ------------------
 * It tests `p0 == 1 && p1 == 0xFFFF`: when it holds, it writes 32 fields.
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
 * The function reads 16 entries of the TOC, the first time with
 * `lwz r9,0xFB0(r2)`; they do not follow each other.  The compiler writes
 * a file's entries in the order of their first use, so other functions of
 * the game's file read the entries between them first.  The base is the
 * module descriptor's for this function - one of the disc's three - and
 * the gate checks it; each slot is the base plus a displacement of the
 * code, the `Slots` line.  The gate compiles the file to the compiler's
 * assembly, gives each entry (`.tc32`) a section of its own, and links
 * each at the slot of the `Slots` line that holds its value on the disc,
 * one slot each; the SDK's linker computes the displacements from the
 * base, which it takes 0x8000 past the start of the output's `.got`.  The
 * bytes of the entries are compared too: an entry that holds the address
 * of a global is relocated to the global, which the link places at its
 * disc address; an entry that holds a constant is the constant itself, so
 * the literal of the source is checked bit for bit.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the leaf's values sit
 *   in the registers the renaming pass gives them, and the same source
 *   without the flag fails (docs/COMPILER.md, the link register).
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_333C10_s0` stands for what a pointer points to: only the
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
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_333C10` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_333C10_s0;
struct sub_333C10_s0 {
    float f_0;
    float f_4;
    float f_8;
    unsigned int f_c;
    float f_10;
    float f_14;
    float f_18;
    unsigned int f_1c;
    float f_20;
    float f_24;
    float f_28;
    unsigned int f_2c;
    float f_30;
    float f_34;
    float f_38;
    int f_3c;
    float f_40;
    float f_44;
    float f_48;
    int f_4c;
    float f_50;
    float f_54;
    float f_58;
    unsigned int f_5c;
    float f_60;
    float f_64;
    float f_68;
    unsigned int f_6c;
    float f_70;
    float f_74;
    float f_78;
    unsigned int f_7c;
};

extern struct sub_333C10_s0 g_101EF9E0[];

void sub_333C10(int p0, int p1)
{
    if (p0 == 1 && p1 == 0xFFFF) {
        g_101EF9E0->f_0 = -0.33f;
        g_101EF9E0->f_10 = 0.33f;
        g_101EF9E0->f_4 = 1.9f;
        g_101EF9E0->f_14 = 1.9f;
        g_101EF9E0->f_8 = -0.15f;
        g_101EF9E0->f_18 = -0.15f;
        g_101EF9E0->f_20 = -0.75f;
        g_101EF9E0->f_c = 0;
        g_101EF9E0->f_1c = 0;
        g_101EF9E0->f_24 = 1.6f;
        g_101EF9E0->f_30 = 0.75f;
        g_101EF9E0->f_34 = 1.6f;
        g_101EF9E0->f_28 = -0.21f;
        g_101EF9E0->f_38 = -0.21f;
        g_101EF9E0->f_40 = -1.15f;
        g_101EF9E0->f_2c = 0;
        g_101EF9E0->f_3c = 0;
        g_101EF9E0->f_44 = 1.3f;
        g_101EF9E0->f_48 = -0.3f;
        g_101EF9E0->f_4c = 0;
        g_101EF9E0->f_50 = 1.15f;
        g_101EF9E0->f_54 = 1.3f;
        g_101EF9E0->f_60 = -1.5f;
        g_101EF9E0->f_58 = -0.3f;
        g_101EF9E0->f_5c = 0;
        g_101EF9E0->f_64 = 1.0f;
        g_101EF9E0->f_70 = 1.5f;
        g_101EF9E0->f_74 = 1.0f;
        g_101EF9E0->f_68 = -0.3f;
        g_101EF9E0->f_78 = -0.3f;
        g_101EF9E0->f_6c = 0;
        g_101EF9E0->f_7c = 0;
    }
}
