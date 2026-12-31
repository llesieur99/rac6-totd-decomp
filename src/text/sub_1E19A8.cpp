/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine that calls nothing.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1E19A8`
 * Address  : 0x001E19A8 (disc)
 * Extent   : 0x001E19A8 .. 0x001E19F8 (80 bytes, 20 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

extern "C" {
unsigned int sub_1E19A8(int p0)
{
    switch (p0) {
    case 448:
        return 1;
    case 889:
        return 2;
    case 1047:
        return 3;
    case 1101:
        return 4;
    case 1306:
        return 5;
    default:
        return 0;
    }
}
}
