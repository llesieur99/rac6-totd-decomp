/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_172860`
 * Address  : 0x00172860 (disc)
 * Extent   : 0x00172860 .. 0x00172910 (176 bytes, 44 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892E84, 0x00892E88, 0x00892E8C, 0x00892E90 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_172860.cpp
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

#include "clip_pick.h"

typedef struct {
    char pad[4];
    Entry *entry;
    char pad8[8];
    Unit *unit;
    Phase phase;
} Action;

extern "C" void sub_11230(Entry *, Clip *, float, float, float);
extern "C" unsigned char sub_11330(Entry *);
extern "C" void sub_172860(Action *a)
{
    Phase *p = &a->phase;
    unsigned char fresh = p->fresh;
    p->fresh = 0;
    if (fresh) {
        Entry *e = a->unit->entry;
        sub_11230(e, e->model->clips+11, 0, 1.6f, 0.5f);
    }
    if (sub_11330(a->entry)) change(p,1);
}
