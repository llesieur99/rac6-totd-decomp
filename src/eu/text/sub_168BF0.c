/*
 * Target   : EU (BCES00052)
 * Address  : 0x00168BF0 (disc)
 * Extent   : 0x00168BF0 .. 0x00168BF4 (4 bytes, 1 instructions)
 * Callee   : `sub_1688C8`, at 0x001688C8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
extern void sub_1688C8(void *) __attribute__((visibility("hidden")));
void sub_168BF0(void *self)
{
    sub_1688C8(self);
}
