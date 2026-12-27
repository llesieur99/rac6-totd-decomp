/*
 * Target   : EU (BCES00052)
 * Address  : 0x0017E6B8 (disc)
 * Extent   : 0x0017E6B8 .. 0x0017E758 (160 bytes, 40 instructions)
 * Callee   : `sub_C0228`, at 0x000C0228 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

extern int sub_C0228(char *, unsigned int);

int sub_17E6B8(char *p0, int p1)
{
    switch (p1) {
    case 1:
        if (*(int *)(p0 + 0x814) == 1)
            return 0x678;
        return 0x677;
    case 3:
        return 0x677;
    case 4:
        return 0x678;
    case 8:
        return 0x3B0;
    default:
        return sub_C0228(p0, p1);
    }
}
