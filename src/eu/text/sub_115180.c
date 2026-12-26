/*
 * Target   : EU (BCES00052)
 * Address  : 0x00115180 (disc)
 * Extent   : 0x00115180 .. 0x00115210 (144 bytes, 36 instructions)
 * Callee   : `sub_114EB0`, at 0x00114EB0 (disc)
 * Callee   : `sub_114DC8`, at 0x00114DC8 (disc)
 * Callee   : `sub_114D10`, at 0x00114D10 (disc)
 * Callee   : `sub_115028`, at 0x00115028 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "move.h"

extern _Bool sub_114EB0(void *) LOCAL;
extern _Bool sub_114DC8(void *) LOCAL;
extern _Bool sub_114D10(void *) LOCAL;
extern _Bool sub_115028(void *) LOCAL;

int sub_115180(void *p)
{
    if (sub_114EB0(p) || sub_114DC8(p) || sub_114D10(p))
        return 1;
    return sub_115028(p);
}
