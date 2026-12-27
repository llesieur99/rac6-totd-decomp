/*
 * Target   : EU (BCES00052)
 * Address  : 0x000698F0 (disc)
 * Extent   : 0x000698F0 .. 0x000698F4 (4 bytes, 1 instructions)
 * Callee   : `sub_698E0`, at 0x000698E0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "listener_groups.h"
extern int sub_698E0(Manager *) LOCAL;

int sub_698F0(Manager *self)
{
    return sub_698E0(self);
}
