/*
 * Target   : EU (BCES00052)
 * Address  : 0x00163F58 (disc)
 * Extent   : 0x00163F58 .. 0x00164078 (288 bytes, 72 instructions)
 * Callee   : `sub_162FF0`, at 0x00162FF0 (disc)
 * Callee   : `sub_163E38`, at 0x00163E38 (disc)
 * Callee   : `sub_163070`, at 0x00163070 (disc)
 * Callee   : `sub_163D80`, at 0x00163D80 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor.h"

typedef struct { char gap[20]; Phase phase; } Action;
extern unsigned char sub_162FF0(Action *) __attribute__((visibility("hidden")));
extern unsigned char sub_163E38(Action *) __attribute__((visibility("hidden")));
extern unsigned char sub_163070(Action *) __attribute__((visibility("hidden")));
extern unsigned char sub_163D80(Action *) __attribute__((visibility("hidden")));

int sub_163F58(Action *a)
{
    Phase *p = &a->phase;
    if (p->index == 1) {
        if (sub_162FF0(a) || sub_163E38(a) || sub_163070(a))
            return 1;
    }
    if (p->index == 4) {
        if (sub_162FF0(a) || sub_163E38(a) || sub_163070(a))
            return 1;
        return sub_163D80(a);
    }
    return 0;
}
