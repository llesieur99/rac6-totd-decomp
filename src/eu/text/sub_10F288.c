/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_10F288`
 * Address  : 0x0010F288 (disc)
 * Extent   : 0x0010F288 .. 0x0010F2CC (68 bytes, 17 instructions)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -ffunction-sections
 */
typedef struct { vector float x,y,z; } Basis;
typedef struct { char pad[180]; unsigned flags; } Unit;
typedef struct {
    char pad[4]; Basis *dest; char pad8[8]; Unit *unit;
    char pad20[12]; Basis basis;
} Action;

void sub_10F288(Action *a)
{
    *a->dest = a->basis;
    a->unit->flags |= 16;
}
