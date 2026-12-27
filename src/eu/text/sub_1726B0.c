/*
 * Target   : EU (BCES00052)
 * Address  : 0x001726B0 (disc)
 * Extent   : 0x001726B0 .. 0x00172730 (128 bytes, 31 instructions plus trailing alignment nop)
 * Callee   : `sub_172560`, at 0x00172560 (disc)
 * Callee   : `sub_172620`, at 0x00172620 (disc)
 * Callee   : `sub_172478`, at 0x00172478 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#define LOCAL __attribute__((visibility("hidden")))
extern unsigned char sub_172560(void *) LOCAL;
extern unsigned char sub_172620(void *) LOCAL;
extern unsigned char sub_172478(void *) LOCAL;
int sub_1726B0(void *s)
{
    if(sub_172560(s)) return 1;
    if(sub_172620(s)) return 1;
    return sub_172478(s);
}
