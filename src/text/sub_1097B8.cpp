/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls and 26 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1097B8`
 * Address  : 0x001097B8 (disc)
 * Extent   : 0x001097B8 .. 0x00109AF8 (832 bytes, 208 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089134C, 0x0089135C, 0x00891360, 0x00891364 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_1097B8.cpp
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
typedef struct { char pad[16]; Unit *unit; unsigned char flag; } Action;
extern "C" void sub_11230(Entry *, Clip *, float, float, float);
extern "C" void sub_1097B8(Action *a)
{
    Unit *u = a->unit;
    Word i = pick_clip(u, 8, u->f5b4);
    if (i != -1)
        sub_11230(u->entry, &u->entry->model->clips[i], 0, 1, 0.1f);
    a->flag = 0;
}
