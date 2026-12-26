/*
 * Target   : EU (BCES00052)
 * Symbol   : sub_7EB18
 * Address  : 0x0007EB18 (disc)
 * Extent   : 0x0007EB18 .. 0x0007EBC0 (168 bytes, 42 instructions)
 * Callee   : `sub_13490`, at 0x00013490 (disc)
 * Callee   : `sub_7B320`, at 0x0007B320 (disc)
 * Global   : `g_1036BA34`, at 0x1036BA34 (disc)
 * Global   : `g_1036BBFC`, at 0x1036BBFC (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088B200, 0x0088B204 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 */

/* Extent includes the trailing four-byte alignment nop after blr. */
extern int *sub_7B320(void);
extern unsigned char sub_13490(void);
extern unsigned g_1036BBFC;
extern struct { int field[9]; } g_1036BA34;

int sub_7EB18(void *queue)
{
    if (sub_7B320()[22] || g_1036BBFC - 7 <= 2)
        return 1;
    if (!sub_13490())
        return 0;
    int state = g_1036BA34.field[8];
    return state == 7 || state == 9;
}
