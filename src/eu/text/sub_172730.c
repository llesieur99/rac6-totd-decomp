/*
 * Target   : EU (BCES00052)
 * Address  : 0x00172730 (disc)
 * Extent   : 0x00172730 .. 0x0017282C (252 bytes, 63 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00892E84 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Callee   : `sub_C8580`, at 0x000C8580 (disc)
 * Callee   : `sub_172470`, at 0x00172470 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor_bounds.h"
#include "actor.h"
typedef struct { char pad[16]; Body *body; Phase phase; } Action;
typedef struct { char pad[2144]; char mover[1]; } Owner;
extern Owner *sub_172470(Action *) __attribute__((visibility("hidden"), pure));
extern void sub_C8580(char *, int);
void sub_172730(Action *a)
{
    Body *b;
    sub_C8580(sub_172470(a)->mover,0);
    b = a->body;
    aim(b,&b->f_598,1);
    change(&a->phase,0);
}
