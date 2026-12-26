/*
 * Target   : EU (BCES00052)
 * Address  : 0x00103E90 (disc)
 * Extent   : 0x00103E90 .. 0x00103F20 (144 bytes, 36 instructions)
 * Callee   : `sub_103DC0`, at 0x00103DC0 (disc)
 * Callee   : `sub_1034E0`, at 0x001034E0 (disc)
 * Callee   : `sub_103CC8`, at 0x00103CC8 (disc)
 * Callee   : `sub_103440`, at 0x00103440 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "move.h"

extern _Bool sub_103DC0(void *) LOCAL;
extern _Bool sub_1034E0(void *) LOCAL;
extern _Bool sub_103CC8(void *) LOCAL;
extern _Bool sub_103440(void *) LOCAL;

int sub_103E90(void *p)
{
    if (sub_103DC0(p) || sub_1034E0(p) || sub_103CC8(p))
        return 1;
    return sub_103440(p);
}
