/*
 * Target   : EU (BCES00052)
 * Address  : 0x00176C48 (disc)
 * Extent   : 0x00176C48 .. 0x00176C4C (4 bytes, 1 instructions)
 * Callee   : `sub_176C00`, at 0x00176C00 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "shot.h"

extern void sub_176C00(Shot *) LOCAL;

void sub_176C48(Shot *s)
{
    sub_176C00(s);
}
