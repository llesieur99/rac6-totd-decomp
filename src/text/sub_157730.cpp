/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of six calls and 27 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_157730`
 * Address  : 0x00157730 (disc)
 * Extent   : 0x00157730 .. 0x00157AB0 (896 bytes, 224 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892894, 0x00892898, 0x008928A4, 0x008928AC,
 *            0x008928B0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_157730.cpp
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

extern "C" void sub_157730(Action *a)
{
    Phase *p = &a->phase;
    unsigned char fresh = p->fresh;
    p->fresh = 0;
    if (fresh) {
        Unit *u = a->unit;
        Word i = pick_clip(u, 32, u->f5b4);
        if (i != -1)
            sub_11230(u->entry, &u->entry->model->clips[i], 0.0f, 1.0f, 0.1f);
    }
    if (sub_11330(a->entry))
        change(p, 2);
}
