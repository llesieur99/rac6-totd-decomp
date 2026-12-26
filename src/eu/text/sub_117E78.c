/*
 * Target   : EU (BCES00052)
 * Address  : 0x00117E78 (disc)
 * Extent   : 0x00117E78 .. 0x00117EF8 (128 bytes, 32 instructions)
 * Callee   : `sub_117AB8`, at 0x00117AB8 (disc)
 * Callee   : `sub_117BA8`, at 0x00117BA8 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00891840 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor.h"
typedef struct { char gap[20]; Phase phase; unsigned value; } Action;
extern unsigned *sub_117AB8(Action *) __attribute__((visibility("hidden")));
extern void sub_117BA8(Action *) __attribute__((visibility("hidden")));
void sub_117E78(Action *a)
{
    unsigned *p = sub_117AB8(a);
    a->value = p ? *p : 0;
    sub_117BA8(a);
    change(&a->phase,0);
}
