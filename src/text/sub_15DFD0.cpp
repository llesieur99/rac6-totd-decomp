/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of six calls and 26 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_15DFD0`
 * Address  : 0x0015DFD0 (disc)
 * Extent   : 0x0015DFD0 .. 0x0015E338 (872 bytes, 218 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008929FC, 0x00892A0C, 0x00892A28, 0x00892A2C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 *
 *     python tools/verify_bodies.py --disc-only sub_15DFD0.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

extern "C" {
#include "action_clip.h"
#include "phase_action.h"

static inline bool entered(Phase *p)
{
    bool flag = p->fresh;
    p->fresh = 0;
    return flag;
}

void sub_15DFD0(Action *a)
{
    if (entered(&a->phase)) {
        Unit *u = a->unit;
        Word i = pick_clip(u, 1, u->f5b4);
        if (i != -1)
            sub_11230(u->entry, &u->entry->model->clips[i], 0.0f, 1.0f, 0.75f);
    }
}
}
