/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Combine the tag with the low 58 bits of the payload.
 *
 * Address  : 0x00510BB0
 * Extent   : 0x00510BB0 .. 0x00510BC4 (20 bytes, 5 instructions)
 * Package  : NPUA80965 v01.00, at 0x005454D4 .. 0x005454E8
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
 *     python tools/verify_bodies.py sub_510BB0.c
 */

void sub_510BB0(unsigned long long *word, unsigned int tag,
                unsigned long long payload)
{
    *word = ((unsigned long long)tag << 58) |
            (payload & 0x03ffffffffffffffULL);
}
