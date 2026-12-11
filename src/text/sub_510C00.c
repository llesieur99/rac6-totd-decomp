/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Replace the low 58 bits and preserve the six-bit tag.
 *
 * Address  : 0x00510C00
 * Extent   : 0x00510C00 .. 0x00510C18 (24 bytes, 6 instructions)
 * Package  : NPUA80965 v01.00, at 0x00545538 .. 0x00545550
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
 *     python tools/verify_bodies.py sub_510C00.c
 */

void sub_510C00(unsigned long long *word, unsigned long long payload)
{
    *word = (*word & 0xfc00000000000000ULL) |
            (payload & 0x03ffffffffffffffULL);
}
