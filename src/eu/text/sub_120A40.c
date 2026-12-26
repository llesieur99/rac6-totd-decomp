/*
 * Target   : EU (BCES00052)
 * Address  : 0x00120A40 (disc)
 * Extent   : 0x00120A40 .. 0x00120A58 (24 bytes, 6 instructions)
 * Callee   : `sub_120848`, at 0x00120848 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 */
struct State { char pad[20]; int mode; };
extern void sub_120848(struct State *) __attribute__((visibility("hidden")));

void sub_120A40(struct State *s)
{
    if (s->mode == 1)
        sub_120848(s);
}
