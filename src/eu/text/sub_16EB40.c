/*
 * Target   : EU (BCES00052)
 * Address  : 0x0016EB40 (disc)
 * Extent   : 0x0016EB40 .. 0x0016EDB0 (624 bytes, 156 instructions)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Callee   : `sub_16DFE8`, at 0x0016DFE8 (disc)
 * Callee   : `sub_134F0`, at 0x000134F0 (disc)
 * Callee   : `sub_D0AB0`, at 0x000D0AB0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892DB4, 0x00892DC0, 0x00892DC8, 0x00892DCC, 0x00892DD4 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "motion_f90f0.h"
/* g_10731D00 supplies the phase time. */
typedef struct { unsigned field0; float delay; unsigned value; void *entry; Vec target; unsigned mode; int ids[6]; } Config;
typedef struct { char pad[16]; Body *body; char gap[12]; Motion motion; Phase phase; unsigned fieldac; int next; unsigned value; float delay; void *entry; Vec target; int index; unsigned short enabled, mode; int ids[6]; float timer; } Action;
extern Config *sub_16DFE8(Action *) __attribute__((visibility("hidden")));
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

void sub_16EB40(Action *s)
{
    Body *body = s->body;
    aim(body, &body->f_580, 0);
    Config *c = sub_16DFE8(s);
    s->fieldac = c->field0;
    s->delay = c->delay;
    s->value = c->value;
    s->entry = c->entry;
    s->target = c->target;
    s->mode = c->mode;
    s->ids[0]=c->ids[0]; s->ids[1]=c->ids[1]; s->ids[2]=c->ids[2];
    s->ids[3]=c->ids[3]; s->ids[4]=c->ids[4]; s->ids[5]=c->ids[5];
    if (s->entry) {
        s->enabled = sub_134F0(s->entry, 0, 1);
        Motion *m = &s->motion;
        sub_D0AB0(m, s->body->target, 0, 1, 0.05f);
        m->value = s->value;
        m->entry = s->entry;
        m->enabled = s->enabled != 0;
        if (!s->mode) { m->axis = axis(1); m->active = 1; }
        change(&s->phase, 4);
    } else change(&s->phase, 3);
    s->timer = -1;
    s->index = -1;
}

