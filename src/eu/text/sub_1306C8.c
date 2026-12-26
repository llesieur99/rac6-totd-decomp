/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_1306C8`
 * Address  : 0x001306C8 (disc)
 * Extent   : 0x001306C8 .. 0x001308E0 (536 bytes, 134 instructions)
 * Callee   : `sub_13100`, at 0x00013100 (disc)
 * Callee   : `sub_1A34C0`, at 0x001A34C0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891F94, 0x00891F98, 0x00891F9C, 0x00891FA0 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -ffunction-sections
 */
#include "actor_bounds.h"
typedef struct { char gap[32]; BodyPosition dir; char pad[180]; float angle; } Node;
typedef struct { char gap[4]; Node *node; char pad[8]; Body *body; char gap20[76]; unsigned state,flags; float timer; } Action;
extern unsigned g_106755B0;
extern float sub_13100(float,float);
extern void sub_1A34C0(Body *);
static inline float random_unit(void)
{
    g_106755B0=(g_106755B0*214013u+2531011u)>>1;
    return (g_106755B0>>7)*(1.f/16777216);
}
static inline float angle(BodyPosition v)
{
    return sub_13100(v.x,v.z);
}
void sub_1306C8(Action *a)
{
    a->flags=0;
    if (random_unit()<.5f) {
        if (random_unit()<.5f) a->flags|=1;
        else a->flags|=8;
    } else a->flags|=2;
    Body *b=a->body;
    aim(b,&b->f_598,1);
    a->state=0;
    Node *node=a->node;
    node->angle=angle(node->dir);
    a->timer=random_unit()*.5f+1;
    sub_1A34C0(a->body);
}

