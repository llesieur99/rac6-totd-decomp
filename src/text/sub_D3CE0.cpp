/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_D3CE0`
 * Address  : 0x000D3CE0 (disc)
 * Extent   : 0x000D3CE0 .. 0x000D3DBC (220 bytes, 55 instructions)
 * Callee   : `sub_D1FD8`, at 0x000D1FD8 (disc)
 * Callee   : `sub_D1BE0`, at 0x000D1BE0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00890578 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_D3CE0.cpp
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

#include "actor.h"

typedef struct {
    char pad[64];
    Vec a, b, c;
    char gap[176];
    Vec delta, pad130, copy;
    char tail[24];
    float step;
} Object;
extern "C" void sub_D1FD8(Object *);
extern "C" void sub_D1BE0(Object *);

static inline Vec subtract(const Vec *a, const Vec *b)
{
    Vec delta = { a->x-b->x, a->y-b->y, a->z-b->z, a->w-b->w };
    return delta;
}

static inline void update(Object *self)
{
    self->copy = self->a;
    self->delta = subtract(&self->c, &self->b);
}

extern "C" void sub_D3CE0(Object *self)
{
    self->step = g_10731D00.step;
    update(self);
    sub_D1FD8(self);
    sub_D1BE0(self);
}
