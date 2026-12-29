/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_F9B40`
 * Address  : 0x000F9B40 (disc)
 * Extent   : 0x000F9B40 .. 0x000F9BE8 (168 bytes, 42 instructions)
 * Callee   : `sub_E4DF0`, at 0x000E4DF0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890F10, 0x00890F14 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_F9B40.cpp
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
typedef struct {
    char pad[16];
    Body *body;
    char pad14[44];
    BodyPosition point;
    char pad50[32];
    float value;
} State;

extern "C" unsigned char sub_E4DF0(State *);

static inline float distance_sq(BodyPosition point, BodyPosition *p)
{
    float x = point.x - p->x, z = point.z - p->z;
    return x*x + z*z;
}

extern "C" int sub_F9B40(State *s)
{
    float d = distance_sq(s->point, &s->body->moby->position);
    if (s->value == 0.0f || d < 1.0f)
        return sub_E4DF0(s);
    return 0;
}
