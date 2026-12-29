/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 1 callee.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1BDF10`
 * Address  : 0x001BDF10 (disc)
 * Extent   : 0x001BDF10 .. 0x001BDF98 (136 bytes, 34 instructions)
 * Callee   : `sub_C0258`, at 0x000C0258 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -ffunction-sections -fno-exceptions
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

extern "C" {
extern int sub_C0258(unsigned long long, unsigned long long);

int sub_1BDF10(unsigned int self, int kind)
{
    switch (kind) {
    case 1:
    case 2:
    case 4:
        return 930;
    case 8:
        return 1611;
    default:
        return sub_C0258(self, (unsigned int)kind);
    }
}
}
