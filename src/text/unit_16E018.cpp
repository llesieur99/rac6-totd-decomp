/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_16E018`: a leaf routine and one branch.
 * * `sub_16EB70`: a routine of four calls and five branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_16E018`
 * Address  : 0x0016E018
 * Extent   : 0x0016E018 .. 0x0016E040 (40 bytes, 10 instructions)
 * Symbol   : `sub_16EB70`
 * Address  : 0x0016EB70 (disc)
 * Extent   : 0x0016EB70 .. 0x0016EDE0 (624 bytes, 156 instructions)
 * Callee   : `sub_134F0`, at 0x000134F0 (disc)
 * Callee   : `sub_D0AE0`, at 0x000D0AE0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892DB4, 0x00892DC0, 0x00892DC8, 0x00892DCC,
 *            0x00892DD4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_16E018.cpp
 *
 * The source of `sub_16EB70` is by cadelass, who wrote it from the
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

extern "C" void *sub_16E018(const char *object)
{
    const char *entry = *(const char *const *)(object + 0x10) + 0x68;

    if (*(const int *)(entry + 0x8) == 1398)
        return *(void *const *)entry;
    return 0;
}

/* g_10731D00 supplies the phase time. */
typedef struct { unsigned field0; float delay; unsigned value; void *entry; Vec target; unsigned mode; int ids[6]; } Config;

typedef struct { char pad[16]; Body *body; char gap[12]; Motion motion; Phase phase; unsigned fieldac; int next; unsigned value; float delay; void *entry; Vec target; int index; unsigned short enabled, mode; int ids[6]; float timer; } Action;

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

extern "C" void sub_16EB70(Action *s)
{
    Body *body = s->body;
    aim(body, &body->f_580, 0);
    Config *c = ((Config *)sub_16E018((const char *)s));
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
        sub_D0AE0(m, s->body->target, 0, 1, 0.05f);
        m->value = s->value;
        m->entry = s->entry;
        m->enabled = s->enabled != 0;
        if (!s->mode) { m->axis = axis(1); m->active = 1; }
        change(&s->phase, 4);
    } else change(&s->phase, 3);
    s->timer = -1;
    s->index = -1;
}
