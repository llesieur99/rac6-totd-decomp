/*
 * Target   : EU (BCES00052)
 * Address  : 0x00106020 (disc)
 * Extent   : 0x00106020 .. 0x001061A0 (384 bytes, 96 instructions)
 * Callee   : `sub_CFB18`, at 0x000CFB18 (disc)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_105C08`, at 0x00105C08 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008912A0, 0x008912A4, 0x008912A8, 0x008912AC (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor.h"
typedef struct {
    char pad[4]; Entry *node; char gap[8]; Unit *unit;
    char pad14[12], motion[128]; Phase phase; unsigned value; float timer;
} Action;
extern unsigned char sub_CFB18(void *);
extern unsigned char sub_11190(Handle *);
extern unsigned char sub_11330(Entry *);
extern void sub_105C08(Action *) __attribute__((visibility("hidden")));
extern unsigned char sub_14000(void *, float *, float);
extern char g_10731DA0[];
static inline int moving(Handle *h)
{
    return h && sub_11190(h);
}
void sub_106020(Action *a)
{
    Phase *p = &a->phase;
    switch (p->index) {
    case 0:
        change(p, 3);
        break;
    case 1:
        if (moving(&a->unit->handle)) {
            if (a->timer == -1)
                sub_105C08(a);
            if (sub_14000(g_10731DA0, &a->timer, 1))
                change(p, 2);
        }
        break;
    case 2:
        if (sub_11330(a->node)) {
            int step = a->value ? 3 : 4;
            change(p, step);
        }
        break;
    case 3:
        if (sub_CFB18(a->motion))
            change(p, 4);
    }
}
