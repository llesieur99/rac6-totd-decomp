/*
 * Target   : EU (BCES00052)
 * Address  : 0x00173FD0 (disc)
 * Extent   : 0x00173FD0 .. 0x0017407C (172 bytes, 43 instructions)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor_bounds.h"

struct sub_173FD0_s0 {
    char pad_0[0x10];
    Body *body;
};

void sub_173FD0(struct sub_173FD0_s0 *p0)
{
    Body *body = p0->body;
    aim(body, &body->f_598, 1);
}
