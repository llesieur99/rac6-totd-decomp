/*
 * Target   : EU (BCES00052)
 * Address  : 0x00114C98 (disc)
 * Extent   : 0x00114C98 .. 0x00114CBC (36 bytes, 9 instructions)
 * Callee   : `sub_114B00`, at 0x00114B00 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
extern int sub_114B00(void *) __attribute__((visibility("hidden")));
unsigned char sub_114C98(void *a)
{
    return sub_114B00(a);
}
