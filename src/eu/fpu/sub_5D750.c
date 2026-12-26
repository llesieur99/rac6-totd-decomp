/*
 * Target   : EU (BCES00052)
 * Address  : 0x0005D750 (disc)
 * Extent   : 0x0005D750 .. 0x0005D898 (328 bytes, 82 instructions)
 * The retail extent includes the alignment nop at 0x0005D894.
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_5D3F8`, at 0x0005D3F8 (disc)
 * Callee   : `sub_5D648`, at 0x0005D648 (disc)
 * Callee   : `sub_5D568`, at 0x0005D568 (disc)
 * Callee   : `sub_5D4D0`, at 0x0005D4D0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "FPU.h"
#include "../text/vec4.h"

typedef struct {
    char pad[48];
    Vec4 position;
} Node;

typedef struct {
    char pad[4];
    Node *node;
    char pad8[8];
    char *owner;
    int state;
} Object;

extern Vec4 sub_13310(void *);
extern unsigned char sub_5D3F8(Object *, float) __attribute__((visibility("hidden")));
extern unsigned char sub_5D648(Object *) __attribute__((visibility("hidden")));
extern unsigned char sub_5D568(Object *, float) __attribute__((visibility("hidden")));
extern unsigned char sub_5D4D0(Object *, float) __attribute__((visibility("hidden")));

int sub_5D750(Object *self)
{
    Vec4 target = sub_13310(self->owner + 1600);
    const Vec4 *pos = &self->node->position;
    float y = target.y - pos->y;
    float x = target.x - pos->x;
    float z = target.z - pos->z;
    float dist = ppu_sqrt(z * z + (x * x + y * y));
    if (self->state != 0)
        return 0;
    if (sub_5D3F8(self, dist))
        return 1;
    if (sub_5D648(self))
        return 1;
    if (sub_5D568(self, dist))
        return 1;
    return sub_5D4D0(self, dist);
}
