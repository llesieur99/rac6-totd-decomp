/*
 * Target   : EU (BCES00052)
 * Address  : 0x000666A8 (disc)
 * Extent   : 0x000666A8 .. 0x00066720 (120 bytes, 30 instructions)
 * Callee   : `sub_122E0`, at 0x000122E0 (disc)
 * Callee   : `sub_13750`, at 0x00013750 (disc)
 * Callee   : `sub_64F98`, at 0x00064F98 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A8D4, 0x0088A8D8 (disc)
 * Global   : `g_101B0018`, at 0x101B0018 (disc)
 * Global   : `g_101F5048`, at 0x101F5048 (disc)
 * The final branch is followed by a matching alignment nop before 0x66720.
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
extern struct { char gap[8]; int count; } g_101B0018[];
extern char g_101F5048[];
extern int sub_13750(void);
extern void sub_122E0(void *,int);
extern void sub_64F98(void *);

void sub_666A8(void *p)
{
    if (++g_101B0018->count == 3 && sub_13750() == 14)
        sub_122E0(g_101F5048,27);
    sub_64F98(p);
}
