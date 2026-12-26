/*
 * Target   : EU (BCES00052)
 * Address  : 0x00112980 (disc)
 * Extent   : 0x00112980 .. 0x00112A48 (200 bytes, 50 instructions)
 * Callee   : `sub_192618`, at 0x00192618 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor_bounds.h"

struct sub_112980_s0 {
    char pad_0[0x10];
    Body *body;

};

extern void sub_192618(Body *, int);
void sub_112980(struct sub_112980_s0 *p0)
{
    Body *body = p0->body;
    aim(body, &body->f_598, 1);
    sub_192618(p0->body, 0);
}
