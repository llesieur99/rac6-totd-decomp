/*
 * Target   : EU (BCES00052)
 * Address  : 0x001669C8 (disc)
 * Extent   : 0x001669C8 .. 0x00166BD0 (520 bytes, 130 instructions)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_C9A08`, at 0x000C9A08 (disc)
 * Callee   : `sub_BEE18`, at 0x000BEE18 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "move.h"

typedef struct Owner Owner;
typedef struct { char pad[88]; int (*select)(Owner *, int); } Table;
struct Owner { Table *table; char pad[596], ref[744], field540[1]; };
typedef struct { char pad[16]; Vec turn, axis, position; } Node;
typedef struct { char pad[4]; Node *node; char pad8[8]; Owner *owner; char gap[104]; float range; } State;
extern Vec sub_13310(void *);
extern Vec sub_11AC0(const Vec *, const Vec *);
extern unsigned char sub_C9A08(void *, Owner *);
extern unsigned char sub_BEE18(Owner *, int, int);

int sub_1669C8(State *self)
{
    Vec target = sub_13310(self->owner->ref);
    Vec turn, d = vec_sub(&target, &self->node->position);
    turn = self->node->turn;
    d = sub_11AC0(&d, &turn);
    float x = d.x, y = d.y, z = d.z;
    if (sub_C9A08(self->owner->field540, self->owner))
        return 0;
    if (x*x + y*y + z*z < self->range*self->range) {
        Owner *owner = self->owner;
        int index = owner->table->select(owner, 17);
        return sub_BEE18(self->owner, index, 1);
    }
    return 0;
}
