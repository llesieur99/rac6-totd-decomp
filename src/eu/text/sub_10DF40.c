/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_10DF40`
 * Address  : 0x0010DF40 (disc)
 * Extent   : 0x0010DF40 .. 0x0010DF80 (64 bytes, 16 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00891508 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -ffunction-sections
 */
#include "actor.h"
typedef struct {
    char pad[4]; Entry *entry; char pad8[8]; Unit *unit;
    Phase phase;
    int index;
    float low, high;
} Action;
extern struct Clock g_10731D00;
void sub_10DF40(Action *a)
{
    change(&a->phase,a->unit->f5b4 == 4 ? 3 : 0);
}
