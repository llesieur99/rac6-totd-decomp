/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The direction one of four numbers stands for: along the body's third axis,
 * against it, along its first axis, or against it.  Any other number gives
 * the third axis.  The names of the types and fields are provisional.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_D1220`
 * Address  : 0x000D1220 (disc)
 * Extent   : 0x000D1220 .. 0x000D13B8 (408 bytes, 102 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_D1220.cpp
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
    Vec side, up, front;
} Frame;

typedef struct {
    void *actor;
    Frame *body;
    char pad8[56];
    int ahead, behind, right, left;
} State;

static inline Vec negate(const Vec *v)
{
    Vec r;
    r.x = -v->x;
    r.y = -v->y;
    r.z = -v->z;
    r.w = -v->w;
    return r;
}

static inline Vec front(const State *s) { return s->body->front; }
static inline Vec side(const State *s) { return s->body->side; }

extern "C" Vec sub_D1220(State *s, int id)
{
    if (id == s->ahead)
        return front(s);
    if (id == s->behind) {
        Vec v = front(s);
        return negate(&v);
    }
    if (id == s->right)
        return side(s);
    if (id == s->left) {
        Vec v = side(s);
        return negate(&v);
    }
    return front(s);
}
