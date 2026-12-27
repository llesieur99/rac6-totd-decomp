/*
 * Target   : EU (BCES00052)
 * Address  : 0x0017EB28 (disc)
 * Extent   : 0x0017EB28 .. 0x0017EB60 (56 bytes, 14 instructions)
 * Callee   : `sub_17E758`, at 0x0017E758 (disc)
 * Callee   : `sub_C0EA8`, at 0x000C0EA8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

extern void sub_17E758(void *) __attribute__((visibility("hidden")));
extern void sub_C0EA8(void *);

void sub_17EB28(void *actor)
{
    sub_17E758(actor);
    sub_C0EA8(actor);
}
