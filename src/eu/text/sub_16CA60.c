/*
 * Target   : EU (BCES00052)
 * Address  : 0x0016CA60 (disc)
 * Extent   : 0x0016CA60 .. 0x0016CB20 (192 bytes, 48 instructions)
 * Includes the section alignment nop at 0x16CB1C.
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_16D710`, at 0x0016D710 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00892D38 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor.h"
typedef struct { char gap[4]; Entry *node; char gap8[8]; Unit *unit; Phase phase; char gap20[16]; Vec dir; float speed,vertical,time,save1,save2; unsigned char flag; } Action;
/* change reads g_10731D00. */

extern unsigned char sub_11190(Handle *);
extern void sub_16D710(Action *);
static inline _Bool busy(Handle *h) { return h && sub_11190(h); }
void sub_16CA60(Action *a)
{
    if ((_Bool)(!a->flag && busy(&a->unit->handle))) {
        change(&a->phase,0);
        a->flag=1;
    }
    sub_16D710(a);
}

