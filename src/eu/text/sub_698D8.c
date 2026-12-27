/*
 * Target   : EU (BCES00052)
 * Address  : 0x000698D8 (disc)
 * Extent   : 0x000698D8 .. 0x000698DC (4 bytes, 1 instructions)
 * Callee   : `sub_69888`, at 0x00069888 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "listener_groups.h"
extern Group *sub_69888(Manager *, Handle) LOCAL;

Group *sub_698D8(Manager *self, Handle h)
{
    return sub_69888(self, h);
}
