/*
 * Target   : EU (BCES00052)
 * Address  : 0x00074170
 * Extent   : 0x00074170 .. 0x000741D8 (104 bytes, 26 instructions)
 * Callee   : `sub_74128`, at 0x00074128 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

#include "layout_0029.h"

extern void sub_74128(Target *, Triple *, Source *) __attribute__((visibility("hidden")));

void sub_74170(Target *self, Source *p)
{
    sub_74128(self, &self->f_c0, p);
    self->f_d0 = p->f_20;
    self->f_e0 = p->f_a0;
}
