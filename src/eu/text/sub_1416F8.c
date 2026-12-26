/*
 * Target   : EU (BCES00052)
 * Address  : 0x001416F8 (disc)
 * Extent   : 0x001416F8 .. 0x001417CC (212 bytes, 53 instructions)
 * Callee   : `sub_E4658`, at 0x000E4658 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor_bounds.h"

struct sub_1416F8_s0 {
    char pad_0[0x10];
    Body *body;

};

extern void sub_E4658(struct sub_1416F8_s0 *);
void sub_1416F8(struct sub_1416F8_s0 *p0)
{
    Body *body = p0->body;
    if (!(*(unsigned *)((char *)body->moby + 104) & 1)) {
        aim(body, &body->f_580, 0);
        sub_E4658(p0);
    }
}
