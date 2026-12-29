/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls and 26 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_FAC98`
 * Address  : 0x000FAC98 (disc)
 * Extent   : 0x000FAC98 .. 0x000FB030 (920 bytes, 230 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890F50, 0x00890F54, 0x00890F58, 0x00890F5C, 0x00890F60,
 *            0x00890F64 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_FAC98.cpp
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

typedef struct {
    char pad[16];
    Unit *unit;
    Word f14, f18, index;
} Action;

extern "C" void sub_11230(Entry *, Clip *, float, float, float);

extern "C" void sub_FAC98(Action *a)
{
    Word random = next_random();
    Unit *u = a->unit;
    Word i = pick_clip(u, 8, u->f5b4);
    if (i != -1) {
        Entry *entry = u->entry;
        float fraction = (random >> 7) * (1.f / 16777216.f);
        float rate = fraction * (1.1f - 0.9f) + 0.9f;
        sub_11230(entry, &entry->model->clips[i], 0.f, rate, 0.1f);
    }
    a->index = i;
}
