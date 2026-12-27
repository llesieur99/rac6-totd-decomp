/*
 * Target   : EU (BCES00052)
 * Address  : 0x0018F450 (disc)
 * Extent   : 0x0018F450 .. 0x0018F4B8 (104 bytes, 26 instructions)
 * Callee   : `sub_132D0`, at 0x000132D0 (disc)
 * Callee   : `sub_BF148`, at 0x000BF148 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

#include "motion_point.h"
extern void sub_132D0(int),sub_BF148(Object *);
void sub_18F450(Object *p)
{
    if (p->flags & 2048) {
        if (p->flags & 4096)
            sub_132D0(7);
        else
            sub_132D0(3);
    }
    sub_BF148(p);
}
