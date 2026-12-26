/*
 * Target   : EU (BCES00052)
 * Address  : 0x001505F8 (disc)
 * Extent   : 0x001505F8 .. 0x001506E8 (240 bytes, 60 instructions)
 * Callee   : `sub_12960`, at 0x00012960 (disc)
 * Callee   : `sub_BEE18`, at 0x000BEE18 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct Owner Owner;
typedef struct { char pad[88]; int (*select)(Owner *, int); } Table;
struct Owner { Table *table; char pad4[4]; char list[4]; };
typedef struct Item { char pad0[4]; void *next; char pad8[8]; int kind; } Item;
typedef struct { char pad[16]; Owner *owner; } State;

extern Item *sub_12960(void *, int);
extern _Bool sub_BEE18(Owner *, int, int);

int sub_1505F8(State *s)
{
    for (Item *item = sub_12960(s->owner->list, 731); item; item = item->next) {
        if (item->kind == 4) {
            int action = s->owner->table->select(s->owner, 7);
            if (sub_BEE18(s->owner, action, 1))
                return 1;
        }
    }
    return 0;
}
