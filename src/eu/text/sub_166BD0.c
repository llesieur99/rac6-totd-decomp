/*
 * Target   : EU (BCES00052)
 * Address  : 0x00166BD0 (disc)
 * Extent   : 0x00166BD0 .. 0x00166C80 (176 bytes, 44 instructions)
 * Callee   : `sub_1668E0`, at 0x001668E0 (disc)
 * Callee   : `sub_CCBC8`, at 0x000CCBC8 (disc)
 * Callee   : `sub_1669C8`, at 0x001669C8 (disc)
 * Callee   : `sub_166870`, at 0x00166870 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#define LOCAL __attribute__((visibility("hidden")))
extern unsigned char sub_1668E0(void *) LOCAL;
extern unsigned char sub_CCBC8(void *);
extern unsigned char sub_1669C8(void *) LOCAL;
extern unsigned char sub_166870(void *) LOCAL;
int sub_166BD0(char *a)
{
    if (sub_1668E0(a))
        return 1;
    if (!sub_CCBC8(a+24))
        return 0;
    if (sub_1669C8(a))
        return 1;
    return sub_166870(a);
}
