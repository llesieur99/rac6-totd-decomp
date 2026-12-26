/*
 * Target   : EU (BCES00052)
 * Address  : 0x00063598 (disc)
 * Extent   : 0x00063598 .. 0x000635CC (52 bytes, 13 instructions)
 * Callee   : `sub_61BD0`, at 0x00061BD0 (disc)
 * Callee   : `sub_630C0`, at 0x000630C0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

extern void sub_61BD0(void *);
extern void sub_630C0(void *) __attribute__((visibility("hidden")));

void sub_63598(void *p0)
{
    sub_61BD0(p0);
    sub_630C0(p0);
}
