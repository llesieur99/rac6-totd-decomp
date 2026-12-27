/*
 * Target   : EU (BCES00052)
 * Address  : 0x00160DE0 (disc)
 * Extent   : 0x00160DE0 .. 0x00160FD8 (504 bytes, 126 instructions)
 * Callee   : `sub_160760`, at 0x00160760 (disc)
 * Callee   : `sub_134F0`, at 0x000134F0 (disc)
 * Callee   : `sub_D0AB0`, at 0x000D0AB0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892AA8, 0x00892AAC, 0x00892AC8, 0x00892ACC (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "motion_f90f0.h"
typedef struct { unsigned field0; float delay; unsigned value; void *entry; Vec target; } Config;
typedef struct {
    char pad[16];
    Body *body;
    char pad14[12];
    Motion motion;
    Phase phase;
    unsigned fieldac;
    int next;
    unsigned value;
    float delay;
    void *entry;
    Vec target;
    int last;
    char pad_d4[4];
    unsigned enabled;
} Owner;
extern Config *sub_160760(Owner *) __attribute__((visibility("hidden")));
extern unsigned char sub_134F0(void *, float, float);
extern void sub_D0AB0(Motion *, AimTarget *, float, float, float);

void sub_160DE0(Owner *s)
{
    Body *body = s->body;
    aim(body, &body->f_580, 0);
    Config *c = sub_160760(s);
    s->fieldac = c->field0;
    s->delay = c->delay;
    s->value = c->value;
    s->entry = c->entry;
    s->target = c->target;
    if (s->entry) {
        s->enabled = sub_134F0(s->entry, 0, 1);
        Motion *m = &s->motion;
        sub_D0AB0(m, s->body->target, 0, 1, 0.25f);
        m->value = s->value;
        m->entry = s->entry;
        m->enabled = s->enabled != 0;
        change(&s->phase, 4);
    } else
        change(&s->phase, 3);
    s->last = -1;
}
