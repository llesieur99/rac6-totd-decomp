/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of seven calls and 26 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_13F3E8`
 * Address  : 0x0013F3E8 (disc)
 * Extent   : 0x0013F3E8 .. 0x0013F758 (880 bytes, 220 instructions)
 * Callee   : `sub_DBF00`, at 0x000DBF00 (disc)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_12C40`, at 0x00012C40 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008923A4, 0x008923B8, 0x008923BC, 0x008923C0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_13F3E8.cpp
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

#include "clip_break.h"

typedef struct {
    char pad_0[0x10];
    Unit *unit;
    char pad_14[0x10];
    float f24;
    unsigned char f28;
} Action;

extern "C" void sub_DBF00(unsigned long long);
extern "C" void sub_11230(Entry *, Clip *, float, float, float);
extern "C" float sub_12C40(Entry *, unsigned long long);

extern "C" void sub_13F3E8(Action *a)
{
    Unit *u;
    Word index;
    sub_DBF00((unsigned int)a);
    a->f24 = 0.0f;
    u = a->unit;
    index = pick_clip(u, 7, u->f5b4);
    if (index != -1) {
        sub_11230(a->unit->entry, &a->unit->entry->model->clips[index], 0.0f, 1.0f, 0.05f);
        a->f24 = sub_12C40(a->unit->entry, index);
    }
    a->f28 = 0;
}
