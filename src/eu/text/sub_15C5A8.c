/*
 * Target   : EU (BCES00052)
 * Address  : 0x0015C5A8 (disc)
 * Extent   : 0x0015C5A8 .. 0x0015C6C0 (280 bytes, 70 instructions)
 * Callee   : `sub_15BC28`, at 0x0015BC28 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008929C8, 0x008929DC, 0x008929E0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor.h"

typedef struct {
    char pad_0[4];
    Entry *body;
    char pad_8[0x20];
    Phase phase;
} Owner;

extern long long sub_15BC28(Owner *, float) __attribute__((visibility("hidden")));
extern unsigned char sub_11330(Entry *);
extern int sub_10DC0(Entry *);

static inline _Bool near(Owner *o)
{
    return sub_10DC0(o->body) == 1 && sub_15BC28(o, 0.1f) != 0;
}

void sub_15C5A8(Owner *o)
{
    Phase *p = &o->phase;
    switch (p->index) {
    case 0:
        if (sub_15BC28(o, 1.5f))
            change(p, 1);
        break;
    case 1:
        if (sub_11330(o->body) || near(o))
            change(p, 2);
        break;
    }
}
