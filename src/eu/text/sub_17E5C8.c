/*
 * Target   : EU (BCES00052)
 * Address  : 0x0017E5C8 (disc)
 * Extent   : 0x0017E5C8 .. 0x0017E608 (64 bytes, 16 instructions)
 * Callee   : `sub_17E560`, at 0x0017E560 (disc)
 * Callee   : `sub_C04A0`, at 0x000C04A0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

extern void sub_17E560(void *) __attribute__((visibility("hidden")));
extern void sub_C04A0(void *, unsigned, unsigned);

void sub_17E5C8(void *actor)
{
    sub_17E560(actor);
    sub_C04A0(actor, 0, 5);
}
