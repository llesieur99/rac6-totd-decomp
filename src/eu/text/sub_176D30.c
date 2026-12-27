/*
 * Target   : EU (BCES00052)
 * Address  : 0x00176D30 (disc)
 * Extent   : 0x00176D30 .. 0x00176D7C (76 bytes, 19 instructions)
 * Callee   : `sub_176908`, at 0x00176908 (disc)
 * Callee   : `sub_C8580`, at 0x000C8580 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "shot.h"

/* A getter of the same file, `return s->owner;`, which the compiler sees is pure. */
extern Owner *sub_176908(Shot *) __attribute__((visibility("hidden"), pure));
extern void sub_C8580(Mover *, int);
void sub_176D30(Shot *s)
{
    Owner *o = sub_176908(s);
    Mover *m = &o->mover;
    if (o->moving) {
        m->active = 1;
        sub_C8580(m, 0);
    }
}
