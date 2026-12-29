/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_103120`: a leaf routine and one branch.
 * * `sub_103A88`: a routine of five calls and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_103120`
 * Address  : 0x00103120
 * Extent   : 0x00103120 .. 0x00103148 (40 bytes, 10 instructions)
 * Symbol   : `sub_103A88`
 * Address  : 0x00103A88 (disc)
 * Extent   : 0x00103A88 .. 0x00103CF8 (624 bytes, 156 instructions)
 * Callee   : `sub_134F0`, at 0x000134F0 (disc)
 * Callee   : `sub_D0AE0`, at 0x000D0AE0 (disc)
 * Callee   : `sub_12860`, at 0x00012860 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008911E8, 0x008911F0, 0x00891204, 0x00891208, 0x0089120C,
 *            0x00891210 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_103120.cpp
 *
 * The source of `sub_103A88` is by cadelass, who wrote it from the
 * European build, BCES00052 v01.00, and matched it there.  Here it has the
 * disc's addresses, and callers and callees stand in one file.  The names,
 * the types and the layouts are inferences; a type or a global that two
 * functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "motion_f90f0.h"

extern "C" void *sub_103120(const char *object)
{
    const char *entry = *(const char *const *)(object + 0x10) + 0x68;

    if (*(const int *)(entry + 0x8) == 1398)
        return *(void *const *)entry;
    return 0;
}

typedef struct { unsigned field0; float delay; unsigned value; void *entry; Vec target; unsigned mode; char gap[24]; float rate; } Config;

typedef struct { char gap[92]; float rate; char tail[32]; unsigned flags; } Control;

extern "C" int sub_12860(void *);

typedef struct { char pad[16]; Body *body; char gap[12]; Motion motion; Phase phase; unsigned fieldac; int next; unsigned value; float delay; void *entry; Vec target; int index; float timer; char tail[12]; float rate; unsigned short enabled, mode; } Action;

extern "C" unsigned char sub_134F0(void *, float, float);

extern "C" void sub_D0AE0(Motion *, AimTarget *, float, float, float);

static inline Vec axis(float y)
{
    Vec v;
    v.x = 0;
    v.y = y;
    v.z = 0;
    v.w = 0;
    return v;
}

extern "C" void sub_103A88(Action *s)
{
    Body *body = s->body;
    aim(body, &body->f_580, 0);
    Config *c = ((Config *)sub_103120((const char *)s));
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
        sub_D0AE0(m, s->body->target, 0, 1, 0.05f);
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
