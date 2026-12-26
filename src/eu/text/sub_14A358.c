/*
 * Target   : EU (BCES00052)
 * Address  : 0x0014A358 (disc)
 * Extent   : 0x0014A358 .. 0x0014A35C (4 bytes, 1 instructions)
 * Callee   : `sub_14A030`, at 0x0014A030 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "move.h"
extern void sub_14A030(void *) LOCAL;
void sub_14A358(void *a)
{
    sub_14A030(a);
}
