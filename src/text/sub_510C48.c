/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Store the tag with all 58 payload bits set.
 *
 * Address  : 0x00510C48
 * Extent   : 0x00510C48 .. 0x00510C60 (24 bytes, 6 instructions)
 * Package  : NPUA80965 v01.00, at 0x00545578 .. 0x00545590
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *
 * In both builds the module descriptor names the entry. The complete
 * straight-line leaf ends at the return following its one 64-bit store.
 * Of the two identical bodies, this one is reached through a stub with three
 * callers in each build. The other has no incoming direct branch.
 *
 * The alias gives the disc address. The masks and shifts give the field
 * widths. The original type and the meanings of the fields are unknown.
 * Reproduce the comparison at both addresses with
 *     python tools/verify_bodies.py sub_510C48.c
 */

void sub_510C48(unsigned long long *word, unsigned int tag)
{
    *word = ((unsigned long long)tag << 58) | 0x03ffffffffffffffULL;
}
