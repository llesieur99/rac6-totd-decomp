/*
 * Target   : EU (BCES00052)
 * Address  : 0x00118658 (disc)
 * Extent   : 0x00118658 .. 0x00118708 (176 bytes, 44 instructions)
 * Callee   : `sub_1185A0`, at 0x001185A0 (disc)
 * Callee   : `sub_CCBC8`, at 0x000CCBC8 (disc)
 * Callee   : `sub_118398`, at 0x00118398 (disc)
 * Callee   : `sub_118328`, at 0x00118328 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#define LOCAL __attribute__((visibility("hidden")))
extern unsigned char sub_1185A0(void *) LOCAL;
extern unsigned char sub_CCBC8(void *);
extern unsigned char sub_118398(void *) LOCAL;
extern unsigned char sub_118328(void *) LOCAL;
int sub_118658(char *a)
{
    if (sub_1185A0(a))
        return 1;
    if (!sub_CCBC8(a+24))
        return 0;
    if (sub_118398(a))
        return 1;
    return sub_118328(a);
}
