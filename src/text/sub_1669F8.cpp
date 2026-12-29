/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1669F8`
 * Address  : 0x001669F8 (disc)
 * Extent   : 0x001669F8 .. 0x00166C00 (520 bytes, 130 instructions)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_C9A38`, at 0x000C9A38 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_1669F8.cpp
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

typedef struct Owner Owner;
typedef struct { char pad[88]; int (*select)(Owner *, int); } Table;
struct Owner { Table *table; char pad[596], ref[744], field540[1]; };
typedef struct { char pad[16]; Vec turn, axis, position; } Node;
typedef struct { char pad[4]; Node *node; char pad8[8]; Owner *owner; char gap[104]; float range; } State;
extern "C" Vec sub_13310(void *);
extern "C" Vec sub_11AC0(const Vec *, const Vec *);
extern "C" unsigned char sub_C9A38(void *, Owner *);
extern "C" unsigned char sub_BEE48(Owner *, int, int);

extern "C" int sub_1669F8(State *self)
{
    Vec target = sub_13310(self->owner->ref);
    Vec turn, d = vec_sub(&target, &self->node->position);
    turn = self->node->turn;
    d = sub_11AC0(&d, &turn);
    float x = d.x, y = d.y, z = d.z;
    if (sub_C9A38(self->owner->field540, self->owner))
        return 0;
    if (x*x + y*y + z*z < self->range*self->range) {
        Owner *owner = self->owner;
        int index = owner->table->select(owner, 17);
        return sub_BEE48(self->owner, index, 1);
    }
    return 0;
}
