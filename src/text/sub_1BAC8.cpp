/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of nine calls and 48 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1BAC8`
 * Address  : 0x0001BAC8
 * Extent   : 0x0001BAC8 .. 0x0001C0B0 (1512 bytes, 378 instructions)
 * Callee   : `sub_1A350`, at 0x0001A350 (disc)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008881EC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_1BAC8.cpp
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

typedef struct Chooser {
    char pad[16];
    Unit *unit;
    char pad14[0x90];
    Word index;
} Chooser;

extern "C" Word sub_1A350(Chooser *);

extern "C" Word sub_1BAC8(Chooser *a)
{
    Word type = sub_1A350(a);
    if (type == 110)
        a->index = pick_clip(a->unit, 55, a->unit->f5b4);
    else
        a->index = pick_clip(a->unit, 4, a->unit->f5b4);
    return type;
}
