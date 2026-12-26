/*
 * Target   : EU (BCES00052)
 * Symbol   : sub_80638
 * Address  : 0x00080638 (disc)
 * Extent   : 0x00080638 .. 0x00080648 (16 bytes, 4 instructions)
 * Callee   : `sub_805C0`, at 0x000805C0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 */

extern void sub_805C0(int, int) __attribute__((visibility("hidden")));

void sub_80638(void)
{
    sub_805C0(1, 65535);
}
