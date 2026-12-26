/*
 * Target   : EU (BCES00052)
 * Address  : 0x00079C50 (disc)
 * Extent   : 0x00079C50 .. 0x00079C54 (4 bytes, 1 instructions)
 * Callee   : `sub_79B90`, at 0x00079B90 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *
 * A forwarding entry: a single branch to `sub_79B90`.
 */

extern void sub_79B90(void) __attribute__((visibility("hidden")));

void sub_79C50(void)
{
    sub_79B90();
}
