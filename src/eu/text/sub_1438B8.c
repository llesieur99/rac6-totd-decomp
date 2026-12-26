/*
 * Target   : EU (BCES00052)
 * Address  : 0x001438B8 (disc)
 * Extent   : 0x001438B8 .. 0x001439B0 (248 bytes, 62 instructions)
 * Callee   : `sub_142A18`, at 0x00142A18 (disc)
 * Callee   : `sub_143530`, at 0x00143530 (disc)
 * Callee   : `sub_143800`, at 0x00143800 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor.h"

typedef struct { char gap[20]; Phase phase; } Action;
extern unsigned char sub_142A18(Action *) __attribute__((visibility("hidden")));
extern unsigned char sub_143530(Action *) __attribute__((visibility("hidden")));
extern unsigned char sub_143800(Action *) __attribute__((visibility("hidden")));

int sub_1438B8(Action *a)
{
    Phase *p = &a->phase;
    if (p->index == 1) {
        if (sub_142A18(a) || sub_143530(a))
            return 1;
    }
    if (p->index == 5) {
        if (sub_142A18(a) || sub_143530(a))
            return 1;
        return sub_143800(a);
    }
    return 0;
}
