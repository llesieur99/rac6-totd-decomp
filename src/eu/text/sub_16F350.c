/*
 * Target   : EU (BCES00052)
 * Address  : 0x0016F350 (disc)
 * Extent   : 0x0016F350 .. 0x0016F3B0 (96 bytes, 24 instructions)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_16F338`, at 0x0016F338 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892DE4, 0x00892DE8, 0x00892DEC (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
extern void sub_11230(char *, char *, float, float, float);
extern void sub_16F338(char *, int) __attribute__((visibility("hidden")));

void sub_16F350(char *s)
{
    sub_16F338(s, 2);
    char *node = *(char **)(s + 4);
    char *model = *(char **)(node + 84);
    char *entries = *(char **)(model + 64);
    sub_11230(node, entries + 96, 0, 1, .05f);
}
