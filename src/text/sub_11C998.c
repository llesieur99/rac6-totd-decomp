/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Includes the assembler alignment nop at 0x0011CCAC.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Address  : 0x0011C998 (disc)
 * Extent   : 0x0011C998 .. 0x0011CC80 (744 bytes, 186 instructions)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089197C, 0x00891980, 0x00891984, 0x00891988 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing
 *
 *     python tools/verify_bodies.py --disc-only sub_11C998.c
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 *
 * The file is in C, though the game's own files are C++ where this
 * function lies: the same statements in C++ give other bytes, and no C++
 * form that gives the disc's is known (docs/COMPILER.md, the language of
 * the game's files).
 */

#include "action_items.h"
extern unsigned char sub_13C10(Unit *,int);
int sub_11C998(Action *a)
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
