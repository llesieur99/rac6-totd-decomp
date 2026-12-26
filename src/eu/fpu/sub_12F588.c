/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_12F588`
 * Address  : 0x0012F588 (disc)
 * Extent   : 0x0012F588 .. 0x0012F6F0 (360 bytes, 90 instructions)
 * Callee   : `sub_11A50`, at 0x00011A50 (disc)
 * Callee   : `sub_1A24B0`, at 0x001A24B0 (disc)
 * Callee   : `sub_BEE18`, at 0x000BEE18 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891F40, 0x00891F44, 0x00891F48, 0x00891F50 (disc)
 * Global   : `g_10027BF0`, at 0x10027BF0 (disc)
 * Global   : `g_10027BD0`, at 0x10027BD0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -ffunction-sections
 * Uses FPU.h for the double-precision square root.
 */
#include "../text/actor.h"
#include "FPU.h"
typedef struct { char gap[20]; char region[28]; HandleRef ref; } Item;
typedef struct { char pad[88]; int (*get)(Unit *,int); } Table;
extern Item *sub_11A50(Unit *,int);
extern unsigned char sub_BEE18(Unit *,int,int);
typedef struct { char gap[16]; Unit *unit; char gap20[156]; Vec goal; char gap192[4]; int state; } Action;
extern void sub_1A24B0(Unit *,int);
static inline float distance(Vec *a,Vec *b)
{
    float x=a->x-b->x,z=a->z-b->z;
    return ppu_sqrt(x*x+z*z);
}
int sub_12F588(Action *a)
{
    if (a->state==2) {
        Item *item=sub_11A50(a->unit,157);
        if (item && lookup(item->ref) && a->unit && distance(&a->goal,&a->unit->entry->pos)<5.5f) {
            sub_1A24B0(a->unit,4);
            int id=((Table *)a->unit->table)->get(a->unit,12);
            return sub_BEE18(a->unit,id,1);
        }
    }
    return 0;
}

