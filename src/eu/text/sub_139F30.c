/*
 * Target   : EU (BCES00052)
 * Address  : 0x00139F30 (disc)
 * Extent   : 0x00139F30 .. 0x00139FB0 (128 bytes, 32 instructions)
 * Callee   : `sub_E0C10`, at 0x000E0C10 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_139AB8`, at 0x00139AB8 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008921D8, 0x008921F4 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

extern char g_10731DA0[];
extern void sub_E0C10(char *);
extern unsigned char sub_14000(char *, char *, float);
extern void sub_139AB8(char *) __attribute__((visibility("hidden")));

void sub_139F30(char *p0)
{
    sub_E0C10(p0);
    char *q0 = p0 + 0xA0;
    unsigned char r1 = sub_14000(g_10731DA0, q0, 1.0f);
    if (r1 != 0) {
        sub_139AB8(p0);
    }
}
