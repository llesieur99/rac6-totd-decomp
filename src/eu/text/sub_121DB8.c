/*
 * Target   : EU (BCES00052)
 * Address  : 0x00121DB8 (disc)
 * Extent   : 0x00121DB8 .. 0x00121DD0 (24 bytes, 6 instructions)
 * Callee   : `sub_121AA0`, at 0x00121AA0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 */
struct State { char pad[24]; int mode; };
extern void sub_121AA0(struct State *) __attribute__((visibility("hidden")));

void sub_121DB8(struct State *s)
{
    if (s->mode == 1)
        sub_121AA0(s);
}
