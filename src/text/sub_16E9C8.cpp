/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and seven branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_16E9C8`
 * Address  : 0x0016E9C8 (disc)
 * Extent   : 0x0016E9C8 .. 0x0016EB70 (424 bytes, 106 instructions)
 * Callee   : `sub_CFB48`, at 0x000CFB48 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892DCC, 0x00892DD0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_16E9C8.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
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

extern "C" void sub_16E9C8(Action *a)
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
