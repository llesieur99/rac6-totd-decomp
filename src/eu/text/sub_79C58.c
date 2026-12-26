/*
 * Target   : EU (BCES00052)
 * Address  : 0x00079C58 (disc)
 * Extent   : 0x00079C58 .. 0x00079C5C (4 bytes, 1 instructions)
 * Callee   : `sub_79C50`, at 0x00079C50 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *
 * A forwarding entry: a single branch to `sub_79C50`.
 */

extern void sub_79C50(void) __attribute__((visibility("hidden")));

void sub_79C58(void)
{
    sub_79C50();
}
