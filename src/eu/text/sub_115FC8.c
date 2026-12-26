/*
 * Target   : EU (BCES00052)
 * Address  : 0x00115FC8 (disc)
 * Extent   : 0x00115FC8 .. 0x00116178 (432 bytes, 108 instructions)
 * Callee   : `sub_114EB0`, at 0x00114EB0 (disc)
 * Callee   : `sub_115A58`, at 0x00115A58 (disc)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Callee   : `sub_12360`, at 0x00012360 (disc)
 * Callee   : `sub_12E90`, at 0x00012E90 (disc)
 * Callee   : `sub_11380`, at 0x00011380 (disc)
 * Global   : `g_10027BF0`, at 0x10027BF0 (disc)
 * Global   : `g_10027BD0`, at 0x10027BD0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891754, 0x00891758, 0x0089175C, 0x00891778, 0x00891798, 0x0089179C, 0x008917A0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "table.h"
typedef struct Unit {
    float (**methods)(struct Unit *);
    char gap[596];
    Handle target;
} Unit;
typedef struct {
    char gap[16]; Unit *unit; int state; char pad[80];
    float scale, value; char pad2[12]; float factor, unused, near, far;
} Owner;
extern unsigned char sub_114EB0(unsigned long long) LOCAL;
extern void sub_115A58(unsigned long long, int) LOCAL;
extern unsigned char sub_13C10(Actor *, int);
extern void sub_12360(Actor *);
extern void sub_11380(Actor *);
extern void sub_12E90(Actor *);

void sub_115FC8(Owner *a)
{
    a->state = 0;
    if (sub_114EB0((unsigned)a))
        return;
    a->value = a->unit->methods[32](a->unit);
    a->scale = 1;
    sub_115A58((unsigned)a, 1);
    Node *n = lookup64(a->unit->target);
    if (n) {
        if (sub_13C10(n->actor, 1390))
            sub_12360(n->actor);
        else if (sub_13C10(n->actor, 1653))
            sub_11380(n->actor);
        else if (sub_13C10(n->actor, 1669))
            sub_12E90(n->actor);
    }
    a->near = 4;
    a->far = 8;
    a->factor = 0.9f;
}
