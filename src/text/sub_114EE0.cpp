/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_114EE0`
 * Address  : 0x00114EE0 (disc)
 * Extent   : 0x00114EE0 .. 0x00115058 (376 bytes, 94 instructions)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_C9A38`, at 0x000C9A38 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00891750 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_114EE0.cpp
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

#include "vec4.h"

typedef struct Owner Owner;
typedef struct { char pad[88]; int (*select)(Owner *, int); } Table;
struct Owner { Table *table; char pad[596], ref[744], field540[1]; };
typedef struct { char pad[48]; Vec4 position; } Node;
typedef struct { char pad[4]; Node *node; char pad8[8]; Owner *owner; } State;
extern "C" Vec4 sub_13310(void *);
extern "C" unsigned char sub_C9A38(void *, Owner *);
extern "C" unsigned char sub_BEE48(Owner *, int, int);

extern "C" int sub_114EE0(State *self)
{
    Vec4 target = sub_13310(self->owner->ref);
    const Vec4 *pos = &self->node->position;
    float px = pos->x, py = pos->y, pz = pos->z;
    if (sub_C9A38(self->owner->field540, self->owner))
        return 0;
    float x = target.x - px;
    float y = target.y - py;
    float z = target.z - pz;
    if (x*x + y*y + z*z < 100.0f) {
        Owner *owner = self->owner;
        int index = owner->table->select(owner, 17);
        return sub_BEE48(self->owner, index, 1);
    }
    return 0;
}
