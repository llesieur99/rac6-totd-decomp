/*
 * Target   : EU (BCES00052)
 * Address  : 0x00114EB0 (disc)
 * Extent   : 0x00114EB0 .. 0x00115028 (376 bytes, 94 instructions)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_C9A08`, at 0x000C9A08 (disc)
 * Callee   : `sub_BEE18`, at 0x000BEE18 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot    : 0x00891750 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "vec4.h"

typedef struct Owner Owner;
typedef struct { char pad[88]; int (*select)(Owner *, int); } Table;
struct Owner { Table *table; char pad[596], ref[744], field540[1]; };
typedef struct { char pad[48]; Vec4 position; } Node;
typedef struct { char pad[4]; Node *node; char pad8[8]; Owner *owner; } State;
extern Vec4 sub_13310(void *);
extern unsigned char sub_C9A08(void *, Owner *);
extern unsigned char sub_BEE18(Owner *, int, int);

int sub_114EB0(State *self)
{
    Vec4 target = sub_13310(self->owner->ref);
    const Vec4 *pos = &self->node->position;
    float px = pos->x, py = pos->y, pz = pos->z;
    if (sub_C9A08(self->owner->field540, self->owner))
        return 0;
    float x = target.x - px;
    float y = target.y - py;
    float z = target.z - pz;
    if (x*x + y*y + z*z < 100.0f) {
        Owner *owner = self->owner;
        int index = owner->table->select(owner, 17);
        return sub_BEE18(self->owner, index, 1);
    }
    return 0;
}
