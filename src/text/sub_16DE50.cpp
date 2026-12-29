/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine and six branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_16DE50`
 * Address  : 0x0016DE50 (disc)
 * Extent   : 0x0016DE50 .. 0x0016E018 (456 bytes, 114 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_16DE50.cpp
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
    char pad8[208];
    int ahead, behind, right, left, above, below;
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
static inline Vec up(const State *s) { return s->body->up; }

extern "C" Vec sub_16DE50(State *s, int id)
{
    if (id == s->ahead || id == s->behind)
        return front(s);
    if (id == s->right)
        return side(s);
    if (id == s->left) {
        Vec v = side(s);
        return negate(&v);
    }
    if (id == s->above)
        return up(s);
    if (id == s->below) {
        Vec v = up(s);
        return negate(&v);
    }
    return front(s);
}
