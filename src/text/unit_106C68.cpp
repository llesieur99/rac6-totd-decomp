/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_106C68`: a leaf routine and one branch.
 * * `sub_1071C0`: a routine of four calls and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_106C68`
 * Address  : 0x00106C68
 * Extent   : 0x00106C68 .. 0x00106C90 (40 bytes, 10 instructions)
 * Symbol   : `sub_1071C0`
 * Address  : 0x001071C0 (disc)
 * Extent   : 0x001071C0 .. 0x001073F8 (568 bytes, 142 instructions)
 * Callee   : `sub_134F0`, at 0x000134F0 (disc)
 * Callee   : `sub_D0AE0`, at 0x000D0AE0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008912BC, 0x008912C0, 0x008912CC, 0x008912D0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_106C68.cpp
 *
 * The source of `sub_1071C0` is by cadelass, who wrote it from the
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

extern "C" void *sub_106C68(const char *object)
{
    const char *entry = *(const char *const *)(object + 0x10) + 0x68;

    if (*(const int *)(entry + 0x8) == 1398)
        return *(void *const *)entry;
    return 0;
}

typedef struct { unsigned field0; float delay; unsigned value; void *entry; Vec target; } Config;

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

extern "C" void sub_1071C0(State *s)
{
    Body *body = s->body;
    aim(body, &body->f_580, 0);
    Config *c = ((Config *)sub_106C68((const char *)s));
    s->fieldac = c->field0;
    s->delay = c->delay;
    s->value = c->value;
    s->entry = c->entry;
    s->target = c->target;
    if (s->entry) {
        s->enabled = sub_134F0(s->entry, 0, 1);
        Motion *m = &s->motion;
        sub_D0AE0(m, s->body->target, 0, 1, 0.05f);
        m->value = s->value;
        m->entry = s->entry;
        m->enabled = s->enabled != 0;
        m->axis = axis(1);
        m->active = 1;
        change(&s->phase, 4);
    } else
        change(&s->phase, 3);
}
