/*
 * Target   : EU (BCES00052)
 * Address  : 0x00176C00 (disc)
 * Extent   : 0x00176C00 .. 0x00176C48 (72 bytes, 18 instructions)
 * Callee   : `sub_176908`, at 0x00176908 (disc)
 * Callee   : `sub_C81E0`, at 0x000C81E0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "shot.h"

/* A getter of the same file, `return s->owner;`, which the compiler sees is pure. */
extern Owner *sub_176908(Shot *) __attribute__((visibility("hidden"), pure));
extern void sub_C81E0(Mover *);

void sub_176C00(Shot *s)
{
    Owner *o = sub_176908(s);
    Mover *m = &o->mover;
    if (o->moving) {
        m->active = 0;
        sub_C81E0(m);
    }
}
