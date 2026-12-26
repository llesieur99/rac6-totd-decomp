/*
 * Target   : EU (BCES00052)
 * Address  : 0x00139A00 (disc)
 * Extent   : 0x00139A00 .. 0x00139AAC (172 bytes, 43 instructions)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor_bounds.h"

struct sub_139A00_s0 {
    char pad_0[0x10];
    Body *body;
};

void sub_139A00(struct sub_139A00_s0 *p0)
{
    Body *body = p0->body;
    aim(body, &body->f_598, 1);
}
