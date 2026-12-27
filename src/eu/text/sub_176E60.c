/*
 * Target   : EU (BCES00052)
 * Address  : 0x00176E60 (disc)
 * Extent   : 0x00176E60 .. 0x00176F38 (216 bytes, 54 instructions)
 * Callee   : `sub_D0400`, at 0x000D0400 (disc)
 * Callee   : `sub_176D30`, at 0x00176D30 (disc)
 * Callee   : `sub_D09F8`, at 0x000D09F8 (disc)
 * Callee   : `sub_176C50`, at 0x00176C50 (disc)
 * Callee   : `sub_D0480`, at 0x000D0480 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "shot.h"

extern void sub_D0400(Flight *);
extern void sub_176D30(Shot *) LOCAL;
extern void sub_D09F8(Flight *);
extern void sub_176C50(Shot *) LOCAL;
extern void sub_D0480(Flight *);

static inline int entered(Phase *p)
{
    int flag = p->fresh;
    p->fresh = 0;
    return flag;
}

void sub_176E60(Shot *s, int step)
{
    if (entered(&s->phase)) {
        sub_D0400(&s->flight);
        sub_176D30(s);
    }
    switch (step) {
    case 0:
        sub_D09F8(&s->flight);
        sub_176C50(s);
        break;
    case 1:
        sub_D0480(&s->flight);
        break;
    }
}
