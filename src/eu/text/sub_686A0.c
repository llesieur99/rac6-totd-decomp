/*
 * Target   : EU (BCES00052)
 * Address  : 0x000686A0 (disc)
 * Extent   : 0x000686A0 .. 0x000686B0 (16 bytes, 4 instructions)
 * Callee   : `sub_68548`, at 0x00068548 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
extern void sub_68548(int, int) __attribute__((visibility("hidden")));

void sub_686A0(void)
{
    sub_68548(1, (unsigned short)-1);
}
