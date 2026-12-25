/*
 * Target   : EU (BCES00052)
 * Address  : 0x00044088 (disc)
 * Extent   : 0x00044088 .. 0x000440F8 (112 bytes, 28 instructions)
 * Global   : `g_101AFEF0`, at 0x101AFEF0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088A010 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

extern unsigned char g_101AFEF0[];

int sub_44088(int a, int b)
{
    if (a == b || a <= -1 || b <= -1)
        return 0;
    if (a > b || (b == 3 && a == 0))
        return g_101AFEF0[a] != 0;
    return g_101AFEF0[b] != 0;
}
