/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Replace bits 32 through 57 and preserve the rest of the word.
 *
 * Address  : 0x00510BC8
 * Extent   : 0x00510BC8 .. 0x00510BE4 (28 bytes, 7 instructions)
 * Package  : NPUA80965 v01.00, at 0x00545504 .. 0x00545520
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *
 * In both builds the module descriptor names the entry. The complete
 * straight-line leaf ends at the return following its one 64-bit store.
 * Its complete body occurs once in each executable text segment.
 *
 * The alias gives the disc address. The masks and shifts give the field
 * widths. The original type and the meanings of the fields are unknown.
 * Reproduce the comparison at both addresses with
 *     python tools/verify_bodies.py sub_510BC8.c
 */

void sub_510BC8(unsigned long long *word, unsigned int middle)
{
    *word = (*word & 0xfc000000ffffffffULL) |
            ((unsigned long long)(middle & 0x03ffffffu) << 32);
}
