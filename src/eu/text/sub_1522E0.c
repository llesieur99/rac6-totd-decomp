/*
 * Target   : EU (BCES00052)
 * Address  : 0x001522E0 (disc)
 * Extent   : 0x001522E0 .. 0x001523AC (204 bytes, 51 instructions)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor_bounds.h"
typedef struct { char gap[16]; Body *body; } Action;
typedef struct { char gap[180]; unsigned flags; } Flags;
void sub_1522E0(Action *a)
{
    Body *b = a->body;
    aim(b, &b->f_580, 0);
    ((Flags *)a->body)->flags &= ~16u;
}
