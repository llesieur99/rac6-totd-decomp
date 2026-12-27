/*
 * Target   : EU (BCES00052)
 * Address  : 0x0016F270 (disc)
 * Extent   : 0x0016F270 .. 0x0016F2F0 (128 bytes, 32 instructions)
 * Callee   : `sub_16E8A8`, at 0x0016E8A8 (disc)
 * Callee   : `sub_16F0B8`, at 0x0016F0B8 (disc)
 * Callee   : `sub_16F178`, at 0x0016F178 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#define LOCAL __attribute__((visibility("hidden")))
extern unsigned char sub_16E8A8(void *) LOCAL;
extern unsigned char sub_16F0B8(void *) LOCAL;
extern unsigned char sub_16F178(void *) LOCAL;
int sub_16F270(void *s)
{
    if(sub_16E8A8(s)) return 1;
    if(sub_16F0B8(s)) return 1;
    return sub_16F178(s);
}
