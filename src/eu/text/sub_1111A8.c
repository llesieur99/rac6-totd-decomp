/*
 * Target   : EU (BCES00052)
 * Address  : 0x001111A8 (disc)
 * Extent   : 0x001111A8 .. 0x00111270 (200 bytes, 50 instructions)
 * Callee   : `sub_190EA8`, at 0x00190EA8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor_bounds.h"

struct sub_1111A8_s0 {
    char pad_0[0x10];
    Body *body;

};

extern void sub_190EA8(Body *, int);
void sub_1111A8(struct sub_1111A8_s0 *p0)
{
    Body *body = p0->body;
    aim(body, &body->f_598, 1);
    sub_190EA8(p0->body, 0);
}
