/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of six calls and 26 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_DCD58`
 * Address  : 0x000DCD58 (disc)
 * Extent   : 0x000DCD58 .. 0x000DD0B8 (864 bytes, 216 instructions)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890854, 0x0089085C, 0x00890860, 0x00890864 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_DCD58.cpp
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

#include "action_clip.h"

typedef struct Action Action;
struct Action {
    struct {
        char pad[28];
        void (*finish)(Action *);
    } *table;
    char pad4[12];
    Unit *unit;
    Word index;
};

extern "C" void sub_11230(Entry *, Clip *, float, float, float);

extern "C" void sub_DCD58(Action *a)
{
    Unit *u = a->unit;
    Word i = pick_clip(u, 35, u->f5b4);
    if (i != -1) {
        Entry *entry = u->entry;
        sub_11230(entry, &entry->model->clips[i], 0.0f, 1.0f, 0.1f);
    }
    a->index = i;
    a->table->finish(a);
}
