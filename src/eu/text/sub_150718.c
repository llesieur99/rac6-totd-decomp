/*
 * Target   : EU (BCES00052)
 * Address  : 0x00150718 (disc)
 * Extent   : 0x00150718 .. 0x00150758 (64 bytes, 16 instructions)
 * Callee   : `sub_1503F0`, at 0x001503F0 (disc)
 * Callee   : `sub_D10F0`, at 0x000D10F0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
extern void sub_1503F0(char *) __attribute__((visibility("hidden")));
extern void sub_D10F0(char *);

void sub_150718(char *p0)
{
    sub_1503F0(p0);
    sub_D10F0(p0 + 32);
}
