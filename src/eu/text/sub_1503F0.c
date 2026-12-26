/*
 * Target   : EU (BCES00052)
 * Address  : 0x001503F0 (disc)
 * Extent   : 0x001503F0 .. 0x001505F4 (516 bytes, 129 instructions)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Global   : `g_10027BF0`, at 0x10027BF0 (disc)
 * Global   : `g_10027BD0`, at 0x10027BD0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0089270C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "table.h"

typedef struct {
    char pad0[4];
    Node *node;
    char pad8[56];
    Vec target;
    char pad50[32];
    Handle handle;
} Mover;

extern Vec sub_11AC0(const Vec *, const Vec *);

static inline Vec vec_sub(Vec a, const Vec *b)
{
    Vec r;
    r.x = a.x - b->x;
    r.y = a.y - b->y;
    r.z = a.z - b->z;
    r.w = a.w - b->w;
    return r;
}

static inline Vec vec_add(const Vec *a, const Vec *b)
{
    Vec r;
    r.x = a->x + b->x;
    r.y = a->y + b->y;
    r.z = a->z + b->z;
    r.w = a->w + b->w;
    return r;
}

void sub_1503F0(Mover *self)
{
    Node *other = lookup64(self->handle);
    Vec turn, d;
    d = vec_sub(other->position, &self->node->position);
    turn = self->node->turn;
    d = sub_11AC0(&d, &turn);
    self->target = vec_add(&self->node->position, &d);
}
