/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Pack bits 9 through 24 of four successive words into a 64-bit result.
 * The first word supplies the most significant 16 bits.
 *
 * Address  : 0x007E7008
 * Extent   : 0x007E7008 .. 0x007E7044 (60 bytes, 15 instructions)
 * Package  : NPUA80965 v01.00, at 0x00812440 .. 0x0081247C
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, revision 1835)
 * Flags    : -O2 -falign-functions=4
 *
 * The module descriptors identify both starts. The straight-line leaf
 * ends at its return. Its complete body occurs once in each text segment.
 * The disc address supplies the alias. The field meanings are unknown.
 * Reproduce the comparisons with
 *     python tools/verify_bodies.py sub_7E7008.c
 */

unsigned long long sub_7E7008(const unsigned int *const *source)
{
    const unsigned int *words = *source;
    unsigned int high = ((words[0] << 7) & 0xffff0000u) |
                        ((words[1] >> 9) & 0xffffu);
    unsigned int low = ((words[2] << 7) & 0xffff0000u) |
                       ((words[3] >> 9) & 0xffffu);

    return ((unsigned long long)high << 32) | low;
}
