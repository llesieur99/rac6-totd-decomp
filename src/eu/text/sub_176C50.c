/*
 * Target   : EU (BCES00052)
 * Address  : 0x00176C50 (disc)
 * Extent   : 0x00176C50 .. 0x00176D30 (224 bytes, 56 instructions)
 * Callee   : `sub_176908`, at 0x00176908 (disc)
 * Callee   : `sub_12800`, at 0x00012800 (disc)
 * Callee   : `sub_CFC58`, at 0x000CFC58 (disc)
 * Callee   : `sub_CFB48`, at 0x000CFB48 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00892FC0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "shot.h"

/* A getter of the same file, `return s->owner;`, which the compiler sees is pure. */
extern Owner *sub_176908(Shot *) __attribute__((visibility("hidden"), pure));
extern float sub_12800(void *, float, float, _Bool, _Bool);
extern float sub_CFC58(unsigned long long, void *, float, float, _Bool);
extern Vec sub_CFB48(unsigned long long, void *, float, _Bool);

void sub_176C50(Shot *s)
{
    Owner *o = sub_176908(s);
    Flight *f = &s->flight;
    if (o->moving) {
        float time = f->time;
        float t = s->phase.state == 2
            ? sub_12800(s->target, time, 7.5f, 0, 0)
            : sub_CFC58((unsigned)f, s->target, time, 7.5f, 0);
        Vec v = sub_CFB48((unsigned)f, s->target, t, 0);
        Mover *m = &o->mover;
        m->last = v;
        m->pos = v;
    }
}
