/*
 * Target   : EU (BCES00052)
 * Address  : 0x0016AB98 (disc)
 * Extent   : 0x0016AB98 .. 0x0016ACD4 (316 bytes, 79 instructions)
 * Callee   : `sub_169D88`, at 0x00169D88 (disc)
 * Callee   : `sub_16A9C8`, at 0x0016A9C8 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_169D90`, at 0x00169D90 (disc)
 * Callee   : `sub_169FC8`, at 0x00169FC8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor_bounds.h"
#define LOCAL __attribute__((visibility("hidden")))
typedef struct { int a,b,c,d; float e,f; } Params;
typedef struct { char pad[1536]; int active; } State;
typedef struct { char gap[16]; Body *body; char pad[4]; unsigned ref[3];
    char gap24[12]; BodyPosition pos; int current;
    int index;
    unsigned short field,flag;
} Action;
extern State *sub_169D88(unsigned long long) LOCAL;
extern void sub_16A9C8(unsigned long long) LOCAL;
extern BodyPosition sub_13310(unsigned *);
extern BodyPosition sub_169D90(unsigned long long,BodyPosition *) LOCAL;
extern void sub_169FC8(unsigned long long) LOCAL;
void sub_16AB98(Action *a)
{
    sub_169D88((unsigned)a)->active=1;
    Body *b=a->body;
    aim(b,&b->f_598,1);
    a->flag=0;
    sub_16A9C8((unsigned)a);
    BodyPosition at=sub_13310(a->ref);
    a->pos=sub_169D90((unsigned)a,&at);
    a->index=-1;
    a->current=91;
    sub_169FC8((unsigned)a);
}
