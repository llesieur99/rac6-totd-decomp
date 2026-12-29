/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_149F48`
 * Address  : 0x00149F48 (disc)
 * Extent   : 0x00149F48 .. 0x0014A05C (276 bytes, 69 instructions)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_149F48.cpp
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
    char gap[40];
    Vec position;
    char tail[28];
    float range;
} Object;
extern "C" Vec sub_11AC0(const Vec *, const Vec *);

extern "C" int sub_149F48(Object *self, float range)
{
    Vec turn;
    Vec delta = vec_sub(&self->position, &self->leader->position);
    turn = self->leader->turn;
    delta = sub_11AC0(&delta, &turn);
    return delta.x*delta.x + delta.y*delta.y + delta.z*delta.z < range*range;
}
