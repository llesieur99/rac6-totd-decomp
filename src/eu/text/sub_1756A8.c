/*
 * Target   : EU (BCES00052)
 * Address  : 0x001756A8 (disc)
 * Extent   : 0x001756A8 .. 0x00175754 (172 bytes, 43 instructions)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor_bounds.h"

struct sub_1756A8_s0 {
    char pad_0[0x10];
    Body *body;
};

void sub_1756A8(struct sub_1756A8_s0 *p0)
{
    Body *body = p0->body;
    aim(body, &body->f_580, 0);
}
