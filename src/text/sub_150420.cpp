/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_150420`
 * Address  : 0x00150420 (disc)
 * Extent   : 0x00150420 .. 0x00150624 (516 bytes, 129 instructions)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0089270C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_150420.cpp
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

#include "table.h"

typedef struct {
    char pad0[4];
    Node *node;
    char pad8[56];
    Vec target;
    char pad50[32];
    Handle handle;
} Mover;

extern "C" Vec sub_11AC0(const Vec *, const Vec *);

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

extern "C" void sub_150420(Mover *self)
{
    Node *other = lookup64(self->handle);
    Vec turn, d;
    d = vec_sub(other->position, &self->node->position);
    turn = self->node->turn;
    d = sub_11AC0(&d, &turn);
    self->target = vec_add(&self->node->position, &d);
}
