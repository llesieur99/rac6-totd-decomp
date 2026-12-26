/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_129658`
 * Address  : 0x00129658 (disc)
 * Extent   : 0x00129658 .. 0x00129758 (256 bytes, 64 instructions)
 * The last word is section alignment. The function symbol spans 252 bytes.
 * Callee   : `sub_129528`, at 0x00129528 (disc)
 * Callee   : `sub_BEE18`, at 0x000BEE18 (disc)
 * Callee   : `sub_1293C8`, at 0x001293C8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -ffunction-sections
 */
#include "action_query_e4d00.h"
typedef struct {
    char pad[16];
    Unit *unit;
    char gap[28];
    Byte enabled;
    char gap2[20631];
    int active;
} Action;
extern int sub_129528(Action *) __attribute__((visibility("hidden")));
extern int sub_1293C8(Action *) __attribute__((visibility("hidden")));
int sub_129658(Action *a)
{
    if (!a->active)
        return 0;
    if (a->enabled) {
        int id = a->unit->table->query(a->unit, 19);
        if (sub_BEE18(a->unit, id, 1))
            return 1;
    }
    if ((Byte)sub_129528(a))
        return 1;
    return (Byte)sub_1293C8(a);
}
