/*
 * Target   : EU (BCES00052)
 * Address  : 0x00069BA8 (disc)
 * Extent   : 0x00069BA8 .. 0x00069CA8 (256 bytes, 64 instructions)
 * Callee   : `sub_11350`, at 0x00011350 (disc)
 * Callee   : `sub_13760`, at 0x00013760 (disc)
 * Callee   : `sub_12FA0`, at 0x00012FA0 (disc)
 * Callee   : `sub_10EA0`, at 0x00010EA0 (disc)
 * Callee   : `sub_12DC0`, at 0x00012DC0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "listener_groups.h"
typedef struct { char state[16]; } Iterator;
extern void sub_11350(Iterator *);
extern _Bool sub_13760(Iterator *);
extern void *sub_12FA0(Iterator *);
extern void sub_10EA0(void *);
extern void sub_12DC0(Iterator *);

void sub_69BA8(Manager *self)
{
    Iterator it;
    sub_11350(&it);
    while (sub_13760(&it)) {
        void *item = sub_12FA0(&it);
        Listener *p;
        sub_10EA0(item);
        for (p = self->head; p; p = p->next)
            p->table->notify(p, item);
        sub_12DC0(&it);
    }
}
