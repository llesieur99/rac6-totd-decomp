/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_D3EE8`
 * Address  : 0x000D3EE8 (disc)
 * Extent   : 0x000D3EE8 .. 0x000D3F74 (140 bytes, 35 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_D3EE8.cpp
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

#include "move.h"

typedef struct {
    char pad[64];
    Vec direction;
    char pad50[192];
    Body *body;
    char pad114[284];
    float scale;
} Actor;

static inline Vec scale(const Vec *v, float s)
{
    Vec r = { s * v->x, s * v->y, s * v->z, s * v->w };
    return r;
}

extern "C" Vec sub_D3EE8(Actor *a)
{
    Vec p = a->body->position;
    Vec offset = scale(&a->direction, a->scale);
    return vec_sub(&p, &offset);
}
