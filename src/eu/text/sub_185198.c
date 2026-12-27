/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_185198`
 * Address  : 0x00185198 (disc)
 * Extent   : 0x00185198 .. 0x001851D4 (60 bytes, 15 instructions)
 * Callee   : `sub_C0EA8`, at 0x000C0EA8 (disc)
 * Callee   : `sub_184E80`, at 0x00184E80 (disc)
 * Callee   : `sub_1847C8`, at 0x001847C8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -ffunction-sections
 */

extern void sub_C0EA8(char *);
extern void sub_184E80(char *) __attribute__((visibility("hidden")));
extern void sub_1847C8(char *) __attribute__((visibility("hidden")));

void sub_185198(char *p)
{
    sub_C0EA8(p);
    sub_184E80(p);
    sub_1847C8(p);
}
