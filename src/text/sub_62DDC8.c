/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with one test: it writes 48 fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0062DDC8
 * Extent   : 0x0062DDC8 .. 0x0062DEAC (228 bytes, 57 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A9524 (disc), the TOC entry it reads
 * Global   : `g_10722498`, at 0x10722498 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 228 bytes at
 *            0x0062DDC8 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A9524.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entry
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so is the entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_62DDC8.c
 *     disc: match: 228 bytes at 0x62DDC8, and its TOC entries at 0x8A9524
 *
 * What the code does
 * ------------------
 * It tests `p0 == 1 && (p1 ^ 0xFFFF0000) == -1`: when it holds, it writes
 * 48 fields.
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
 * The function reads one entry of the TOC, the first time with
 * `lwz r9,-0x6938(r2)`.  The base is the module descriptor's for this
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
 * * The flag.  `-frename-registers` is the file's: the leaf's values sit
 *   in the registers the renaming pass gives them, and the same source
 *   without the flag fails (docs/COMPILER.md, the link register).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_62DDC8_s0` stands for what a pointer points to: only the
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
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_62DDC8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_62DDC8_s0;
struct sub_62DDC8_s0 {
    char pad_0[0xC];
    float f_c;
    unsigned int f_10;
    float f_14;
    float f_18;
    unsigned int f_1c;
    float f_20;
    float f_24;
    unsigned int f_28;
    float f_2c;
    float f_30;
    unsigned int f_34;
    float f_38;
    float f_3c;
    unsigned int f_40;
    float f_44;
    float f_48;
    unsigned int f_4c;
    float f_50;
    float f_54;
    unsigned int f_58;
    float f_5c;
    float f_60;
    unsigned int f_64;
    float f_68;
    float f_6c;
    unsigned int f_70;
    float f_74;
    float f_78;
    unsigned int f_7c;
    float f_80;
    float f_84;
    unsigned int f_88;
    float f_8c;
    float f_90;
    unsigned int f_94;
    float f_98;
    float f_9c;
    unsigned int f_a0;
    float f_a4;
    float f_a8;
    unsigned int f_ac;
    float f_b0;
    float f_b4;
    unsigned int f_b8;
    float f_bc;
    float f_c0;
    unsigned int f_c4;
    float f_c8;
};

extern struct sub_62DDC8_s0 g_10722498[];

void sub_62DDC8(int p0, int p1)
{
    if (p0 == 1 && (p1 ^ 0xFFFF0000) == -1) {
        g_10722498->f_c = 0.0f;
        g_10722498->f_10 = 0;
        g_10722498->f_14 = 0.0f;
        g_10722498->f_18 = 0.0f;
        g_10722498->f_1c = 0;
        g_10722498->f_20 = 0.0f;
        g_10722498->f_24 = 0.0f;
        g_10722498->f_28 = 0;
        g_10722498->f_2c = 0.0f;
        g_10722498->f_30 = 0.0f;
        g_10722498->f_34 = 0;
        g_10722498->f_38 = 0.0f;
        g_10722498->f_3c = 0.0f;
        g_10722498->f_40 = 0;
        g_10722498->f_44 = 0.0f;
        g_10722498->f_48 = 0.0f;
        g_10722498->f_4c = 0;
        g_10722498->f_50 = 0.0f;
        g_10722498->f_54 = 0.0f;
        g_10722498->f_58 = 0;
        g_10722498->f_5c = 0.0f;
        g_10722498->f_60 = 0.0f;
        g_10722498->f_64 = 0;
        g_10722498->f_68 = 0.0f;
        g_10722498->f_6c = 0.0f;
        g_10722498->f_70 = 0;
        g_10722498->f_74 = 0.0f;
        g_10722498->f_78 = 0.0f;
        g_10722498->f_7c = 0;
        g_10722498->f_80 = 0.0f;
        g_10722498->f_84 = 0.0f;
        g_10722498->f_88 = 0;
        g_10722498->f_8c = 0.0f;
        g_10722498->f_90 = 0.0f;
        g_10722498->f_94 = 0;
        g_10722498->f_98 = 0.0f;
        g_10722498->f_9c = 0.0f;
        g_10722498->f_a0 = 0;
        g_10722498->f_a4 = 0.0f;
        g_10722498->f_a8 = 0.0f;
        g_10722498->f_ac = 0;
        g_10722498->f_b0 = 0.0f;
        g_10722498->f_b4 = 0.0f;
        g_10722498->f_b8 = 0;
        g_10722498->f_bc = 0.0f;
        g_10722498->f_c0 = 0.0f;
        g_10722498->f_c4 = 0;
        g_10722498->f_c8 = 0.0f;
    }
}
