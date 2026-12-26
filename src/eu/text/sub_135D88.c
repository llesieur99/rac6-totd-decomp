/*
 * Target   : EU (BCES00052)
 * Address  : 0x00135D88 (disc)
 * Extent   : 0x00135D88 .. 0x00135E78 (240 bytes, 60 instructions)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008920C4, 0x008920C8, 0x008920CC (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor.h"

typedef struct {
    char pad_0[4];
    Entry *body;
    char pad_8[0x28 - 8];
    Phase phase;
    char pad_34[0x3C - 0x34];
    float f_3c;
    Word f_40;
    float f_44;
} Owner;

extern char g_10731DA0[];
extern unsigned char sub_14000(char *, float *, float);
extern unsigned char sub_11330(Entry *);

void sub_135D88(Owner *o)
{
    Phase *p = &o->phase;
    switch (p->index) {
    case 0:
        if (sub_14000(g_10731DA0, &o->f_3c, 1.0f))
            change(p, o->f_40);
        break;
    case 2:
        if (sub_11330(o->body)) {
            o->f_40 = 3;
            o->f_3c = o->f_44;
            change(p, 0);
        }
        break;
    }
}
