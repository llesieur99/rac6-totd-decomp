/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls and 26 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_E4328`
 * Address  : 0x000E4328 (disc)
 * Extent   : 0x000E4328 .. 0x000E4688 (864 bytes, 216 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008909BC, 0x008909CC, 0x008909D0, 0x008909D4,
 *            0x008909D8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_E4328.cpp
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
    char pad[4];
    Entry *entry;
    char pad8[8];
    Unit *unit;
    Phase phase;
    char pad20[4];
    unsigned char failed;
} Action;

extern "C" void sub_11230(Entry *, Clip *, float, float, float);

extern "C" void sub_E4328(Action *a)
{
    Unit *u = a->unit;
    Word i = pick_clip(u, 14, u->f5b4);
    if (i != -1) {
        sub_11230(a->entry, &a->entry->model->clips[i], 0.0f, 1.0f, 0.05f);
        change(&a->phase, 1);
    } else {
        a->failed = 0;
    }
}
