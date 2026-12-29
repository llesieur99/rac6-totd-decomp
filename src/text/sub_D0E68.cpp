/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_D0E68`
 * Address  : 0x000D0E68 (disc)
 * Extent   : 0x000D0E68 .. 0x000D0F80 (280 bytes, 70 instructions)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_D0E68.cpp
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
    char pad[16];
    Vec turn, pad20, position;
} Leader;
typedef struct {
    char pad[4];
    Leader *leader;
    char gap[24];
    Vec position;
    char tail[28];
    float range;
} Object;
extern "C" Vec sub_11AC0(const Vec *, const Vec *);

extern "C" int sub_D0E68(Object *self)
{
    Vec turn;
    Vec delta = vec_sub(&self->position, &self->leader->position);
    turn = self->leader->turn;
    delta = sub_11AC0(&delta, &turn);
    return __builtin_sqrt(delta.x*delta.x + delta.y*delta.y + delta.z*delta.z) < self->range;
}
