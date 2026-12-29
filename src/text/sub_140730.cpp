/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of ten calls and 51 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_140730`
 * Address  : 0x00140730 (disc)
 * Extent   : 0x00140730 .. 0x00140D38 (1544 bytes, 386 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_12C40`, at 0x00012C40 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008923E8, 0x008923EC, 0x008923F0, 0x008923F4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_140730.cpp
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
    char pad_0[4];
    Entry *node;
    char pad_8[4];
    float time;
    Unit *unit;
    float length;
} Action;

extern "C" void sub_11230(Entry *, Clip *, float, float, float);
extern "C" float sub_12C40(Entry *, Word);

extern "C" void sub_140730(Action *a)
{
    Unit *u = a->unit;
    Word index = pick_clip(u, 13, u->f5b4);
    if (index != -1)
        sub_11230(u->entry, &u->entry->model->clips[index], 0.0f, 1.0f, 0.1f);
    a->length = sub_12C40(a->node, pick_clip(a->unit, 13, a->unit->f5b4));
}
