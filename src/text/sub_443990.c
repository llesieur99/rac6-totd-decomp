/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Visit two arrays of five words, then the word at offset 0x14. The loop
 * tests the current byte offset before advancing it. A final alignment word
 * follows the return.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x00443990
 * Extent   : 0x00443990 .. 0x00443A08 (120 bytes)
 * Package  : not claimed
 * Callee   : `sub_51F9E0`, at 0x0051F9E0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *
 *     python tools/verify_bodies.py --disc-only sub_443990.c
 *
 * Names and original types are hypotheses. See docs/LIFTING.md for
 * the comparison rules, placement evidence and negative controls.
 */

extern void sub_51F9E0(unsigned int);

void sub_443990(char *object)
{
    int offset = 0;
    _Bool again;
    do {
        sub_51F9E0(*(unsigned int const *)(object + offset + 0x40));
        sub_51F9E0(*(unsigned int const *)(object + offset + 0x54));
        again = offset != 0x10;
        offset += 4;
    } while (again);
    sub_51F9E0(*(unsigned int const *)(object + 0x14));
}
