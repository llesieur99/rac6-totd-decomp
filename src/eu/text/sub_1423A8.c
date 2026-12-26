/*
 * Target   : EU (BCES00052)
 * Address  : 0x001423A8 (disc)
 * Extent   : 0x001423A8 .. 0x001424D8 (304 bytes, 76 instructions)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00892464 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor.h"

typedef struct {
    char gap[4]; Entry *node; char pad[12]; Phase phase;
    char data[24]; float duration; int flags;
} Action;
extern unsigned char sub_11330(Entry *);

void sub_1423A8(Action *a)
{
    Phase *p = &a->phase;
    switch (p->index) {
    case 0:
        change(p, 1);
        break;
    case 1:
        if (sub_11330(a->node))
            change(p, a->flags ? 3 : 2);
        break;
    case 2:
        if (g_10731D00.now - p->start > a->duration)
            change(p, 3);
    }
}
