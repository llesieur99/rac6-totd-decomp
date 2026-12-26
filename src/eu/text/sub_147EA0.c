/*
 * Target   : EU (BCES00052)
 * Address  : 0x00147EA0 (disc)
 * Extent   : 0x00147EA0 .. 0x00147EC8 (40 bytes, 10 instructions)
 * Callee   : `sub_147D10`, at 0x00147D10 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

typedef struct { char pad[1772]; unsigned char active; } Part;
extern Part *sub_147D10(void *) __attribute__((visibility("hidden")));

void sub_147EA0(void *a)
{
    sub_147D10(a)->active = 0;
}
