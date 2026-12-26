/*
 * Target   : EU (BCES00052)
 * Address  : 0x00118768 (disc)
 * Extent   : 0x00118768 .. 0x00118790 (40 bytes, 10 instructions)
 * Callee   : `sub_118320`, at 0x00118320 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct { char gap[2220]; unsigned char flag; } Body;
extern Body *sub_118320(void *) __attribute__((visibility("hidden")));
void sub_118768(void *a)
{
    sub_118320(a)->flag = 0;
}
