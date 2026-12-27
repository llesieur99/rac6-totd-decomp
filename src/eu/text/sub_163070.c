/*
 * Target   : EU (BCES00052)
 * Address  : 0x00163070 (disc)
 * Extent   : 0x00163070 .. 0x00163138 (200 bytes, 50 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_BEE18`, at 0x000BEE18 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "action_query_e4d00.h"
typedef struct { char gap[16]; Unit *unit; char pad[12]; unsigned long long ref; } Action;
extern Byte sub_11190(void *);

int sub_163070(Action *a)
{
    char *h = (char *)a->unit + 600;
    _Bool valid = h && sub_11190(h);
    _Bool busy = valid && sub_11190(&a->ref);
    if (busy)
        return 0;
    {
        int id = a->unit->table->query(a->unit, 20);
        return sub_BEE18(a->unit, id, 1);
    }
}
