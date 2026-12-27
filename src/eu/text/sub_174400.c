/*
 * Target   : EU (BCES00052)
 * Address  : 0x00174400 (disc)
 * Extent   : 0x00174400 .. 0x00174448 (72 bytes, 18 instructions)
 * Callee   : `sub_E10A0`, at 0x000E10A0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { char pad[16]; Vec position; } Node;
typedef struct { char pad[64]; Vec position; } Target;
typedef struct { char pad[0x14]; Node *node; char pad18[0x538]; Target *target; } Owner;
typedef struct { char pad[16]; Owner *owner; } Object;

extern void sub_E10A0(unsigned long long);

void sub_174400(Object *self)
{
    Owner *owner = self->owner;
    owner->target->position = owner->node->position;
    sub_E10A0((unsigned int)self);
}
