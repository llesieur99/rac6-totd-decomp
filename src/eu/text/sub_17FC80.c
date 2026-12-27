/*
 * Target   : EU (BCES00052)
 * Address  : 0x0017FC80 (disc)
 * Extent   : 0x0017FC80 .. 0x0017FCB8 (56 bytes, 14 instructions)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

int sub_17FC80(void *p0, int p1)
{
    switch (p1) {
    case 1:
        return 0x453;
    case 21:
        return 0x48D;
    default:
        return -1;
    }
}
