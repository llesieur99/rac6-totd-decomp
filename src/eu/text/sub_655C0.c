/*
 * Target   : EU (BCES00052)
 * Address  : 0x000655C0 (disc)
 * Extent   : 0x000655C0 .. 0x000655F4 (52 bytes, 13 instructions)
 * Callee   : `sub_677F0`, at 0x000677F0 (disc)
 * Callee   : `sub_65178`, at 0x00065178 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

extern void sub_677F0(void *);
extern void sub_65178(void *) __attribute__((visibility("hidden")));

void sub_655C0(void *p0)
{
    sub_677F0(p0);
    sub_65178(p0);
}
