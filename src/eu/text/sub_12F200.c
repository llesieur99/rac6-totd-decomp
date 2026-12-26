/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_12F200`
 * Address  : 0x0012F200 (disc)
 * Extent   : 0x0012F200 .. 0x0012F2B4 (180 bytes, 45 instructions)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -ffunction-sections
 */
#include "actor_bounds.h"

struct sub_12F200_s0 {
    char pad_0[0x10];
    Body *body;
};

void sub_12F200(struct sub_12F200_s0 *p0)
{
    Body *body = p0->body;
    if (body) aim(body, &body->f_598, 1);
}

