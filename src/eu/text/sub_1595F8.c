/*
 * Target   : EU (BCES00052)
 * Address  : 0x001595F8 (disc)
 * Extent   : 0x001595F8 .. 0x00159630 (56 bytes, 14 instructions)
 * Callee   : `sub_159540`, at 0x00159540 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 */

extern void sub_159540(void *, int) __attribute__((visibility("hidden")));

void sub_1595F8(void *self)
{
    sub_159540(self, 1);
    sub_159540(self, 0);
}
