/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 1 callee.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1B55A8`
 * Address  : 0x001B55A8 (disc)
 * Extent   : 0x001B55A8 .. 0x001B56D0 (296 bytes, 74 instructions)
 * Callee   : `sub_C0258`, at 0x000C0258 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008946D4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -ffunction-sections -fno-exceptions
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

extern "C" {
struct sub_1B55A8_s0 {
    char pad_0[0x94C];
    unsigned short f_94c;
    char pad_94e[0x22];
    int f_970;
    char pad_974[0x09];
    unsigned char f_97d;
};

extern int sub_C0258(struct sub_1B55A8_s0 *, unsigned int);

int sub_1B55A8(struct sub_1B55A8_s0 *p0, unsigned int p1)
{
    switch (p1) {
    case 1:
        if (p0->f_97d != 0)
            return 0x2D5;
        if (p0->f_94c != 0)
            return 0x637;
        if (p0->f_970 != 0)
            return 0x62D;
        return 0x627;
    case 3:
        return 0x627;
    case 4:
        return 0x634;
    case 7:
        return 0x630;
    case 8:
        return 0x633;
    case 12:
        return 0x632;
    case 15:
        return -1;
    case 17:
        return 0x337;
    case 19:
        return 0x62E;
    case 20:
        return 0x62F;
    case 0:
    default:
        return sub_C0258(p0, p1);
    }
}
}
