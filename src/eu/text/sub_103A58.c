/*
 * Target   : EU (BCES00052)
 * Address  : 0x00103A58 (disc)
 * Extent   : 0x00103A58 .. 0x00103CC8 (624 bytes, 156 instructions)
 * Callee   : `sub_1030F0`, at 0x001030F0 (disc)
 * Callee   : `sub_134F0`, at 0x000134F0 (disc)
 * Callee   : `sub_D0AB0`, at 0x000D0AB0 (disc)
 * Callee   : `sub_12860`, at 0x00012860 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008911E8, 0x008911F0, 0x00891204, 0x00891208, 0x0089120C, 0x00891210 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "motion_f90f0.h"
typedef struct { unsigned field0; float delay; unsigned value; void *entry; Vec target; unsigned mode; char gap[24]; float rate; } Config;
typedef struct { char gap[92]; float rate; char tail[32]; unsigned flags; } Control;
extern int sub_12860(void *);
typedef struct { char pad[16]; Body *body; char gap[12]; Motion motion; Phase phase; unsigned fieldac; int next; unsigned value; float delay; void *entry; Vec target; int index; float timer; char tail[12]; float rate; unsigned short enabled, mode; } Action;
extern Config *sub_1030F0(Action *) __attribute__((visibility("hidden")));
extern unsigned char sub_134F0(void *, float, float);
extern void sub_D0AB0(Motion *, AimTarget *, float, float, float);

static inline Vec axis(float y)
{
    Vec v;
    v.x = 0;
    v.y = y;
    v.z = 0;
    v.w = 0;
    return v;
}

void sub_103A58(Action *s)
{
    Body *body = s->body;
    aim(body, &body->f_580, 0);
    Config *c = sub_1030F0(s);
    s->fieldac = c->field0;
    s->delay = c->delay;
    s->value = c->value;
    s->entry = c->entry;
    s->target = c->target;
    s->rate = c->rate;
    s->mode = c->mode;
    if (s->entry) {
        s->enabled = sub_134F0(s->entry, 0, 1);
        Motion *m = &s->motion;
        sub_D0AB0(m, s->body->target, 0, 1, 0.05f);
        m->value = s->value;
        m->entry = s->entry;
        m->enabled = s->enabled != 0;
        m->axis = axis(1);
        m->active = 1;
        change(&s->phase, 6);
    } else
        change(&s->phase, 4);
    if (sub_12860((char *)s->body + 84) != -1) {
        Control *c = (Control *)((char *)s->body + 552);
        c->rate = 5;
        c->flags |= 8;
    }
    s->timer = -1;
    s->index = -1;
}

