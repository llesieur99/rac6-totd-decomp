/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls and seven branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_10BD80`
 * Address  : 0x0010BD80 (disc)
 * Extent   : 0x0010BD80 .. 0x0010BEC0 (320 bytes, 80 instructions)
 * Callee   : `sub_D04B0`, at 0x000D04B0 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891440, 0x00891444, 0x00891448 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_10BD80.cpp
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
    char pad_0[0x10];
    Unit *unit;
    Phase phase;
    char f_20[0x80];
} Action;

extern "C" void sub_D04B0(void *);
extern "C" void sub_11230(Entry *, Clip *, float, float, float);

static inline int entered(Phase *p)
{
    int flag = p->fresh;
    p->fresh = 0;
    return flag;
}

static inline void play(Unit *u, int idx)
{
    Entry *e = u->entry;
    sub_11230(e, &e->model->clips[idx], 0.0f, 1.0f, 0.1f);
}

extern "C" void sub_10BD80(Action *a)
{
    Phase *p = &a->phase;
    switch (p->index) {
    case 0:
        sub_D04B0(a->f_20);
        break;
    case 1:
        if (entered(p))
            play(a->unit, 9);
        break;
    case 2:
        if (entered(p))
            play(a->unit, 10);
        break;
    case 3:
        if (entered(p))
            play(a->unit, 11);
        break;
    }
}
