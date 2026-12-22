/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with six tests: it calls `sub_6DE490`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006D9C50
 * Extent   : 0x006D9C50 .. 0x006D9D5C (268 bytes, 67 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_6DE490`, at 0x006DE490 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AAE58 (disc), the TOC entry it reads
 * Strings  : 0x1002CB18 (disc), the file's string literals
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 268 bytes at
 *            0x006D9C50 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AAE58 and the linked strings are
 *            the disc's bytes at 0x1002CB18.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, and linked at the measured address, with the callee at
 * its retail address, its TOC entry at the slot and the TOC base at the
 * disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6D9C50.c
 *     disc: match: 268 bytes at 0x6D9C50, and its TOC entries at 0x8AAE58,
 *       and its strings at 0x1002CB18
 *
 * What the code does
 * ------------------
 * It tests `*(const unsigned char *)(p0 + 0x2) != 2`: when it holds, it
 * writes one field and tests again; otherwise it writes one field. It
 * writes one field.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r3,-0x5004(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds the address of a string is
 * relocated to the literal of the source, which the compiler writes with
 * the file's other strings, each on eight bytes, in the order of their
 * first use; the link places them at 0x1002CB18, the `Strings` line, and
 * the gate compares their bytes with the disc's.
 *
 * What is still a hypothesis
 * --------------------------
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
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
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_6D9C50` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_6DE490(char *);

void sub_6D9C50(char *p0)
{
    if (*(const unsigned char *)(p0 + 0x2) != 2) {
        if (*(const unsigned char *)(p0 + 0x2) <= 2) {
            if (*(const unsigned char *)(p0 + 0x2) == 1) {
                char *v0 = *(char *const *)(p0 + 0x2C);
                char *v1 = *(char *const *)(v0 + 0x4);
                if (v1 != 0) {
                    *(unsigned int *)(p0 + 0x20) =
                        ((int)((signed char)*(const unsigned char *)v1
                                * *(const unsigned short *)(p0 + 0x6)) >> 0xA);
                } else {
                    *(unsigned int *)(p0 + 0x20) = v1;
                    sub_6DE490("SCREAM: CALC LFO RANGE on an LFO not "
                               "connected to a sound!\n");
                }
            }
            *(unsigned int *)(p0 + 0x24) = 0;
            return;
        }
        if (*(const unsigned char *)(p0 + 0x2) != 3) {
            if (*(const unsigned char *)(p0 + 0x2) == 4) {
                *(unsigned int *)(p0 + 0x20) =
                    ((int)(*(const unsigned short *)(p0 + 0x6) * 0x7FFF)
                            >> 0xA);
            }
            *(unsigned int *)(p0 + 0x24) = 0;
            return;
        }
        *(unsigned int *)(p0 + 0x20) =
            ((int)(*(const unsigned short *)(p0 + 0x6) * 0x17D0) >> 0xA);
    } else {
        *(unsigned int *)(p0 + 0x20) =
            ((int)(*(const unsigned short *)(p0 + 0x6) * 0xB4) >> 0xA);
    }
    *(unsigned int *)(p0 + 0x24) = 0;
}
