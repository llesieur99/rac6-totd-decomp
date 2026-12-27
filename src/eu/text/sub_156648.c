/*
 * Target   : EU (BCES00052)
 * Address  : 0x00156648 (disc)
 * Extent   : 0x00156648 .. 0x001567F8 (432 bytes, 108 instructions)
 * Callee   : `sub_12860`, at 0x00012860 (disc)
 * Callee   : `sub_CFB18`, at 0x000CFB18 (disc)
 * Callee   : `sub_13870`, at 0x00013870 (disc)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_100292C4`, at 0x100292C4 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892868, 0x0089286C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor.h"
typedef struct {
    char head[84];
    char f54[516];
    Handle target;
    char pad260[0x294];
    int f4f4;
} Body;
typedef struct { char pad[200]; void *f_c8; } Node;
typedef struct {
    char pad[4];
    Node *node;
    char pad8[8];
    Body *unit;
    char pad14[4];
    Phase phase;
    char pad24[12];
    char motion[1];
} Action;

extern int sub_12860(void *);
extern unsigned char sub_CFB18(void *);
extern void sub_13870(void *, unsigned int, int);
extern unsigned char sub_11190(Handle *);
extern unsigned char sub_11330(Node *);
extern unsigned int g_100292C4[];

static inline int moving(Handle *h)
{
    return h && sub_11190(h);
}

void sub_156648(Action *a)
{
    Phase *p = &a->phase;
    switch (p->index) {
    case 0: {
        int step = sub_12860(a->unit->f54) == -1 ? 1 : 3;
        change(p, step);
        break;
    }
    case 1:
        if (moving(&a->unit->target))
            change(p, 2);
        break;
    case 2:
        if (sub_11330(a->node)) {
            int step = a->unit->f4f4 != -1 ? 3 : 4;
            change(p, step);
        }
        break;
    case 3:
        if (sub_CFB18(a->motion)) {
            if (a->node->f_c8)
                sub_13870(a->node->f_c8, g_100292C4[0], 0);
            change(p, 4);
        }
        break;
    }
}
