/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of seven calls and 25 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1D400`
 * Address  : 0x0001D400
 * Extent   : 0x0001D400 .. 0x0001D7A8 (936 bytes, 234 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_1A350`, at 0x0001A350 (disc)
 * Callee   : `sub_CC940`, at 0x000CC940 (disc)
 * Callee   : `sub_CC990`, at 0x000CC990 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00888288, 0x0088828C, 0x00888298, 0x0088829C, 0x008882A0,
 *            0x008882A8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_1D400.cpp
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

extern "C" Word sub_1A350(Actor *);
extern "C" void sub_CC940(Controller *, Word, float, float, float);
extern "C" void sub_CC990(Controller *);

/* `same` when the two are equal, `other` when not, without a branch: the
 * form the lookup of a handle also has. */
static inline Word select_equal(Handle a, Handle b, Word same, Word other)
{
    long long differ = (long long)((a - b) | (b - a)) >> 63;
    return same - (differ & (same - other));
}

extern "C" Word sub_1D400(Actor *a)
{
    Word current = sub_1A350(a);
    if (a->f28 != current) {
        Controller *c = &a->controller;
        sub_CC940(c, a->unit->f550, 0.0f, 1.0f, 0.05f);
        c->handle = a->unit->handle;
        c->f34 = 0.0f;
        c->f38 = 0.1f;
        c->f3c = 0.98f;
        Word kind = select_equal(current, 4, 55, 4);
        c->index = pick_clip(a->unit, kind, a->unit->f5b4);
        sub_CC990(c);
    }
    return current;
}
