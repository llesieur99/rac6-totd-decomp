/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_128818`
 * Address  : 0x00128818 (disc)
 * Extent   : 0x00128818 .. 0x001288D0 (184 bytes, 46 instructions)
 * Callee   : `sub_19BEB8`, at 0x0019BEB8 (disc)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_BEE18`, at 0x000BEE18 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -ffunction-sections
 */
#include "action_query_e4d00.h"
typedef struct { char pad[16]; Unit *unit; } Action;
extern Byte sub_19BEB8(Unit *);
extern Byte sub_11190(void *);
int sub_128818(Action *a)
{
    void *handle;
    _Bool valid = sub_19BEB8(a->unit) &&
        (handle = (char *)a->unit + 600) && sub_11190(handle);
    if (!valid)
        return 0;
    int id = a->unit->table->query(a->unit, 4);
    return sub_BEE18(a->unit, id, 1);
}
