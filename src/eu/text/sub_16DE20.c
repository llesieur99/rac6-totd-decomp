/*
 * Target   : EU (BCES00052)
 * Address  : 0x0016DE20 (disc)
 * Extent   : 0x0016DE20 .. 0x0016DFE8 (456 bytes, 114 instructions)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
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

Vec sub_16DE20(State *s, int id)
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
