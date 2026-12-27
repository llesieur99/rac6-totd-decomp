/*
 * Target   : EU (BCES00052)
 * Address  : 0x001629F8 (disc)
 * Extent   : 0x001629F8 .. 0x00162AE8 (240 bytes, 60 instructions)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00892B3C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor.h"

typedef struct {
    char gap[4]; Entry *node; char pad[12]; Phase phase;
    char data[24]; float duration; int count;
} Action;
extern unsigned char sub_11330(Entry *);

void sub_1629F8(Action *a)
{
    Phase *p = &a->phase;
    switch (p->index) {
    case 0:
        if (sub_11330(a->node))
            change(p, a->count ? 2 : 1);
        break;
    case 1:
        if (g_10731D00.now - p->start > a->duration)
            change(p, 2);
    }
}
