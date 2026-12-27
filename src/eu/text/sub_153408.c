/*
 * Target   : EU (BCES00052)
 * Address  : 0x00153408 (disc)
 * Extent   : 0x00153408 .. 0x001534E0 (216 bytes, 54 instructions)
 * Callee   : `sub_152938`, at 0x00152938 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_153028`, at 0x00153028 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008927B0, 0x008927C4 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor.h"

typedef struct {
    char pad_0[4];
    Entry *entry;
    char pad_8[0x14 - 8];
    int state;
    char pad_18[0x24 - 0x18];
    float timer;
    char pad_28[0x34 - 0x28];
    int waiting;
} Action;

extern char g_10731DA0[];
extern void sub_152938(Action *) __attribute__((visibility("hidden")));
extern void sub_153028(Action *) __attribute__((visibility("hidden")));
extern unsigned char sub_14000(void *, float *, float);
extern unsigned char sub_11330(Entry *);

void sub_153408(Action *a)
{
    sub_152938(a);
    switch (a->state) {
    case 0:
        if (a->waiting && sub_14000(g_10731DA0, &a->timer, 1.0f))
            sub_153028(a);
        break;
    case 1:
        if (sub_11330(a->entry))
            sub_153028(a);
        break;
    }
}
