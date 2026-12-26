/*
 * Target   : EU (BCES00052)
 * Address  : 0x001480D0 (disc)
 * Extent   : 0x001480D0 .. 0x00148180 (176 bytes, 44 instructions)
 * Callee   : `sub_147D88`, at 0x00147D88 (disc)
 * Callee   : `sub_CCBC8`, at 0x000CCBC8 (disc)
 * Callee   : `sub_147EC8`, at 0x00147EC8 (disc)
 * Callee   : `sub_147D18`, at 0x00147D18 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#define LOCAL __attribute__((visibility("hidden")))
extern unsigned char sub_147D88(void *) LOCAL;
extern unsigned char sub_CCBC8(void *);
extern unsigned char sub_147EC8(void *) LOCAL;
extern unsigned char sub_147D18(void *) LOCAL;
int sub_1480D0(char *a)
{
    if (sub_147D88(a))
        return 1;
    if (!sub_CCBC8(a+24))
        return 0;
    if (sub_147EC8(a))
        return 1;
    return sub_147D18(a);
}
