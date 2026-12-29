/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_1608C8`: a routine of one call and seven branches.
 * * `sub_161008`: a routine of eight calls and ten branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1608C8`
 * Address  : 0x001608C8 (disc)
 * Extent   : 0x001608C8 .. 0x00160A70 (424 bytes, 106 instructions)
 * Symbol   : `sub_161008`
 * Address  : 0x00161008 (disc)
 * Extent   : 0x00161008 .. 0x00161258 (592 bytes, 148 instructions)
 * Callee   : `sub_CFB48`, at 0x000CFB48 (disc)
 * Callee   : `sub_D2848`, at 0x000D2848 (disc)
 * Callee   : `sub_D0A28`, at 0x000D0A28 (disc)
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_D0430`, at 0x000D0430 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892AA8, 0x00892AAC, 0x00892AB0, 0x00892AC8,
 *            0x00892ACC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_1608C8.cpp
 *
 * The source of `sub_1608C8` and `sub_161008` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file.
 * The names, the types and the layouts are inferences; a type or a global
 * that two functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "actor.h"

typedef struct {
    char pad[4];
    Entry *node;
    char gap[24];
    struct Motion {
        char pad[114];
        bool flip;
        char tail[13];
    } motion;
    Phase phase;
    int f_ac;
    unsigned next;
    char gap2[4];
    float delay;
    char gap3[4];
    Vec point;
} Action;

extern "C" unsigned char sub_CFB48(void *);

static inline void toggle(Action::Motion *m)
{
    m->flip = !m->flip;
}

extern "C" void sub_1608C8(Action *a)
{
    Phase *p = &a->phase;
    switch (p->index) {
    case 1:
        if (g_10731D00.now - p->start > a->delay && a->next)
            change(p, a->next);
        break;
    case 3: {
        Vec *v = &a->point, *b = &a->node->pos;
        float x = v->x - b->x, y = v->y - b->y, z = v->z - b->z;
        if (__builtin_sqrt(x*x + y*y + z*z) < .1f) {
            change(p, 1);
            a->next = 0;
        }
        break;
    }
    case 4: {
        Action::Motion *m = &a->motion;
        if (sub_CFB48(m)) {
            toggle(m);
            a->next = 4;
            change(p, 1);
        }
        break;
    }
    }
}

typedef struct {
    char head[4]; Entry *node; char gap[8]; Unit *unit;
    char pad[12], action[128]; Phase phase; int first, second, third;
    char tail[8]; Vec point;
} Action_161008;

extern "C" void sub_D2848(Word, Vec *, Vec *, int);

extern "C" void sub_D0A28(void *);

extern "C" void sub_D0430(void *);

extern "C" int sub_10DC0(Entry *);

extern "C" void sub_11230(Entry *, Clip *, float, float, float);

static inline void play(Action_161008 *a, int *index)
{
    if (sub_10DC0(a->node) != *index && *index != -1) {
        Entry *e = a->unit->entry;
        sub_11230(e, &e->model->clips[*index], 0, 1, 0.25f);
    }
}

static inline int entered(Phase *p)
{
    int flag = p->fresh;
    p->fresh = 0;
    return flag;
}

static inline Vec vec_sub(const Vec *a, const Vec *b)
{
    Vec r;
    r.x = a->x - b->x;
    r.y = a->y - b->y;
    r.z = a->z - b->z;
    r.w = a->w - b->w;
    return r;
}

extern "C" void sub_161008(Action_161008 *a)
{
    sub_1608C8((Action *)a);
    Phase *p = &a->phase;
    switch (p->index) {
    case 1:
        if (entered(p))
            play(a, &a->first);
        break;
    case 3: {
        if (entered(p))
            play(a, &a->third);
        Vec *v = &a->point, *b = &a->node->pos;
        Vec d = vec_sub(v,b);
        sub_D2848(a->unit->f550, v, &d, 0);
        break;
    }
    case 4:
        if (entered(p))
            sub_D0430(a->action);
        sub_D0A28(a->action);
        break;
    }
}
