/*
 * Target   : EU (BCES00052)
 * Address  : 0x00069770 (disc)
 * Extent   : 0x00069770 .. 0x00069798 (40 bytes, 10 instructions)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
int sub_69770(void *self, int mode)
{
    return mode == 1 ? 26 : 3;
}
