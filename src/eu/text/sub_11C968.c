/*
 * Target   : EU (BCES00052)
 * Address  : 0x0011C968 (disc)
 * Extent   : 0x0011C968 .. 0x0011CC50 (744 bytes, 186 instructions)
 * Includes the assembler alignment nop at 0x0011CC4C.
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Global   : `g_10027BF0`, at 0x10027BF0 (disc)
 * Global   : `g_10027BD0`, at 0x10027BD0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089197C, 0x00891980, 0x00891984, 0x00891988 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "action_items.h"
extern unsigned char sub_13C10(Unit *,int);
int sub_11C968(Action *a)
{
    Word count=0,i,j;
    for (i=0;i<a->count;i++)
        for (j=0;j<a->count;j++) {
            Item *item=&a->items[j];
            if (lookup(item->ref) && item->kind==1)
                count++;
        }
    if (!count) return 1;
    Word choice=next_random()%count;
    for (i=0;i<a->count;i++)
        for (j=0;j<a->count;j++) {
            Item *item=&a->items[j];
            Entry *e=lookup(item->ref);
            if (e && item->kind==1 && choice--==0) {
                if (e->unit && sub_13C10(e->unit,529)) {
                    a->last=item;
                    item->kind=3;
                    return 1;
                }
                item->kind=2;
                return 0;
            }
        }
    return 0;
}
