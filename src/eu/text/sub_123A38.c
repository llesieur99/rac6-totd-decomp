/*
 * Target   : EU (BCES00052)
 * Address  : 0x00123A38 (disc)
 * Extent   : 0x00123A38 .. 0x00123A50 (24 bytes, 6 instructions)
 * Callee   : `sub_123840`, at 0x00123840 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 */
struct State { char pad[172]; int mode; };
extern void sub_123840(struct State *) __attribute__((visibility("hidden")));

void sub_123A38(struct State *s)
{
    if (s->mode == 1)
        sub_123840(s);
}
