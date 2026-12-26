/*
 * Target   : EU (BCES00052)
 * Address  : 0x00109BA8 (disc)
 * Extent   : 0x00109BA8 .. 0x00109D08 (352 bytes, 88 instructions)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_109B10`, at 0x00109B10 (disc)
 * Callee   : `sub_18B350`, at 0x0018B350 (disc)
 * Global   : `g_10027BF0`, at 0x10027BF0 (disc)
 * Global   : `g_10027BD0`, at 0x10027BD0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089136C, 0x00891370, 0x00891374, 0x00891378 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 */

#include "actor.h"

typedef struct {
    char pad_0[0x1f0];
    Vec f_1f0;
} AimState;

typedef struct {
    char pad_0[4];
    Entry *node;
    char pad_8[8];
    Unit *unit;
    unsigned char f_14;
} Action;

extern float sub_12B60(Entry *);
extern Vec sub_13310(Handle *);
extern unsigned long long sub_109B10(Action *) __attribute__((visibility("hidden")));
extern void sub_18B350(unsigned long long, Vec *);

void sub_109BA8(Action *a)
{
    float t = sub_12B60(a->node);
    if (a->f_14 && t > 21.0f) {
        Vec pos;
        Entry *e;
        Unit *u;
        AimState *s;
        a->f_14 = 0;
        e = lookup(a->unit->ref);
        if (e && (u = e->unit) && (s = (AimState *)u->table->get(u, 218)))
            pos = s->f_1f0;
        else
            pos = sub_13310(&a->unit->handle);
        sub_18B350(sub_109B10(a), &pos);
    }
}
