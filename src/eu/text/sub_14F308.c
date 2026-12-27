/*
 * Target   : EU (BCES00052)
 * Address  : 0x0014F308 (disc)
 * Extent   : 0x0014F308 .. 0x0014F568 (608 bytes, 152 instructions)
 * Includes the assembler alignment nop at 0x0014F564.
 * Callee   : `sub_14E728`, at 0x0014E728 (disc)
 * Callee   : `sub_134F0`, at 0x000134F0 (disc)
 * Callee   : `sub_D0AB0`, at 0x000D0AB0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008926A4, 0x008926C0, 0x008926CC, 0x008926E0, 0x008926E4 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "motion_phase.h"
typedef struct { unsigned field0; float delay; unsigned value; void *entry; Vec target; } Config;
extern Config *sub_14E728(State *) __attribute__((visibility("hidden")));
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

void sub_14F308(State *s)
{
    Body *body = s->body;
    aim(body, &body->f_580, 0);
    Config *c = sub_14E728(s);
    s->fieldac = c->field0;
    s->delay = c->delay;
    s->value = c->value;
    s->entry = c->entry;
    s->target = c->target;
    if (s->entry) {
        s->enabled = sub_134F0(s->entry, 0, 1);
        Motion *m = &s->motion;
        sub_D0AB0(m, s->body->target, 0, 1, 0.3f);
        m->value = s->value;
        m->entry = s->entry;
        m->enabled = s->enabled != 0;
        m->axis = axis(1);
        m->active = 1;
        change(&s->phase, 4);
    } else
        change(&s->phase, 3);
    s->value_e8 = -1;
    s->index = -1;
    s->value_c0 = -1;

}
