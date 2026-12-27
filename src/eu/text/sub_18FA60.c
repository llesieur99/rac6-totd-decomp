/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_18FA60`
 * Address  : 0x0018FA60 (disc)
 * Extent   : 0x0018FA60 .. 0x0018FA94 (52 bytes, 13 instructions)
 * Callee   : `sub_BEB58`, at 0x000BEB58 (disc)
 * Callee   : `sub_18F970`, at 0x0018F970 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -ffunction-sections
 */

extern void sub_BEB58(char *);
extern void sub_18F970(char *) __attribute__((visibility("hidden")));

void sub_18FA60(char *p)
{
    sub_BEB58(p);
    sub_18F970(p);
}
