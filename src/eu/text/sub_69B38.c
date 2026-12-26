/*
 * Target   : EU (BCES00052)
 * Address  : 0x00069B38 (disc)
 * Extent   : 0x00069B38 .. 0x00069BA8 (112 bytes, 28 instructions)
 * Callee   : `sub_13750`, at 0x00013750 (disc)
 * Global   : `g_101EFB20`, at 0x101EFB20 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088AAA0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
extern int sub_13750(void *);
extern struct { char pad[70844]; int mode; } g_101EFB20;

int sub_69B38(void *self)
{
    int kind = sub_13750(self);
    if (kind == 4 || kind == 8 || kind == 13)
        return 13;
    return g_101EFB20.mode == 1 ? 26 : 3;
}
