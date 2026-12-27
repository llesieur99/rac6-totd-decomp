/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_15DFA0`
 * Address  : 0x0015DFA0 (disc)
 * Extent   : 0x0015DFA0 .. 0x0015E308 (872 bytes, 218 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008929FC, 0x00892A0C, 0x00892A28, 0x00892A2C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -ffunction-sections -fno-exceptions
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

void sub_15DFA0(Action *a)
{
    if (entered(&a->phase)) {
        Unit *u = a->unit;
        Word i = pick_clip(u, 1, u->f5b4);
        if (i != -1)
            sub_11230(u->entry, &u->entry->model->clips[i], 0.0f, 1.0f, 0.75f);
    }
}
}
