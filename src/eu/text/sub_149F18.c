/*
 * Target   : EU (BCES00052)
 * Address  : 0x00149F18 (disc)
 * Extent   : 0x00149F18 .. 0x0014A02C (276 bytes, 69 instructions)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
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
extern Vec sub_11AC0(const Vec *, const Vec *);

int sub_149F18(Object *self, float range)
{
    Vec turn;
    Vec delta = vec_sub(&self->position, &self->leader->position);
    turn = self->leader->turn;
    delta = sub_11AC0(&delta, &turn);
    return delta.x*delta.x + delta.y*delta.y + delta.z*delta.z < range*range;
}

