/*
 * Target   : EU (BCES00052)
 * Address  : 0x00181920 (disc)
 * Extent   : 0x00181920 .. 0x001819A8 (136 bytes, 34 instructions)
 * Callee   : `sub_C0228`, at 0x000C0228 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 */

extern int sub_C0228(unsigned long long, unsigned long long);

int sub_181920(unsigned int self, int kind)
{
    switch (kind) {
    case 1:
    case 2:
    case 4:
        return 930;
    case 12:
        return 1071;
    default:
        return sub_C0228(self, (unsigned int)kind);
    }
}
