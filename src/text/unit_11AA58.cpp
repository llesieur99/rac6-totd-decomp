/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_11AA58`: a leaf routine and one branch.
 * * `sub_11B298`: a routine of four calls and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_11AA58`
 * Address  : 0x0011AA58
 * Extent   : 0x0011AA58 .. 0x0011AA80 (40 bytes, 10 instructions)
 * Symbol   : `sub_11B298`
 * Address  : 0x0011B298 (disc)
 * Extent   : 0x0011B298 .. 0x0011B4F8 (608 bytes, 152 instructions)
 * Callee   : `sub_134F0`, at 0x000134F0 (disc)
 * Callee   : `sub_D0AE0`, at 0x000D0AE0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008918D4, 0x008918F0, 0x008918F4, 0x00891908,
 *            0x0089190C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_11AA58.cpp
 *
 * The source of `sub_11B298` is by cadelass, who wrote it from the
 * European build, BCES00052 v01.00, and matched it there.  Here it has the
 * disc's addresses, and callers and callees stand in one file.  The names,
 * the types and the layouts are inferences; a type or a global that two
 * functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "motion_phase.h"

extern "C" void *sub_11AA58(const char *object)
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

extern "C" void sub_11B298(State *s)
{
    Body *body = s->body;
    aim(body, &body->f_580, 0);
    Config *c = ((Config *)sub_11AA58((const char *)s));
    s->fieldac = c->field0;
    s->delay = c->delay;
    s->value = c->value;
    s->entry = c->entry;
    s->target = c->target;
    if (s->entry) {
        s->enabled = sub_134F0(s->entry, 0, 1);
        Motion *m = &s->motion;
        sub_D0AE0(m, s->body->target, 0, 1, 0.3f);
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
