/*
 * Target   : EU (BCES00052)
 * Address  : 0x0016FC50 (disc)
 * Extent   : 0x0016FC50 .. 0x0016FCD0 (128 bytes, 32 instructions)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Callee   : `sub_16F650`, at 0x0016F650 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_16F350`, at 0x0016F350 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892DE4, 0x00892E1C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
extern char g_10731DA0[];
extern void sub_16F650(char *) __attribute__((visibility("hidden")));
extern unsigned char sub_14000(char *, char *, float);
extern void sub_16F350(char *) __attribute__((visibility("hidden")));

void sub_16FC50(char *p0)
{
    sub_16F650(p0);
    char *q0 = p0 + 68;
    unsigned char r1 = sub_14000(g_10731DA0, q0, 1.0f);
    if (r1 != 0) {
        sub_16F350(p0);
    }
}
