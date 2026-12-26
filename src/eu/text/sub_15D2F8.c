/*
 * Target   : EU (BCES00052)
 * Address  : 0x0015D2F8 (disc)
 * Extent   : 0x0015D2F8 .. 0x0015D330 (56 bytes, 14 instructions)
 * Callee   : `sub_15D138`, at 0x0015D138 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 */

extern void sub_15D138(void *, int) __attribute__((visibility("hidden")));

void sub_15D2F8(void *self)
{
    sub_15D138(self, 1);
    sub_15D138(self, 0);
}
