/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1306F8`
 * Address  : 0x001306F8 (disc)
 * Extent   : 0x001306F8 .. 0x00130910 (536 bytes, 134 instructions)
 * Callee   : `sub_13100`, at 0x00013100 (disc)
 * Callee   : `sub_1A34F0`, at 0x001A34F0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891F94, 0x00891F98, 0x00891F9C, 0x00891FA0 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 *
 *     python tools/verify_bodies.py --disc-only sub_1306F8.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "actor_bounds.h"
typedef struct { char gap[32]; BodyPosition dir; char pad[180]; float angle; } Node;
typedef struct { char gap[4]; Node *node; char pad[8]; Body *body; char gap20[76]; unsigned state,flags; float timer; } Action;
extern unsigned g_106755B0;
extern "C" float sub_13100(float,float);
extern "C" void sub_1A34F0(Body *);
static inline float random_unit(void)
{
    g_106755B0=(g_106755B0*214013u+2531011u)>>1;
    return (g_106755B0>>7)*(1.f/16777216);
}
static inline float angle(BodyPosition v)
{
    return sub_13100(v.x,v.z);
}
extern "C" void sub_1306F8(Action *a)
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
    sub_1A34F0(a->body);
}
