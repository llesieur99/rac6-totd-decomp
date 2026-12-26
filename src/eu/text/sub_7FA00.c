/*
 * Target   : EU (BCES00052)
 * Symbol   : sub_7FA00
 * Address  : 0x0007FA00 (disc)
 * Extent   : 0x0007FA00 .. 0x0007FA10 (16 bytes, 4 instructions)
 * Callee   : `sub_7EDC0`, at 0x0007EDC0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 */

extern void sub_7EDC0(int, int) __attribute__((visibility("hidden")));

void sub_7FA00(void)
{
    sub_7EDC0(1, 65535);
}
