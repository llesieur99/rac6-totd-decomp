/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and 12 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_C7AA0`
 * Address  : 0x000C7AA0
 * Extent   : 0x000C7AA0 .. 0x000C7C90 (496 bytes, 124 instructions)
 * Callee   : `sub_12D40`, at 0x00012D40 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00890308 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_C7AA0.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "actor.h"

struct RangeModel {
    char padding[108];
    const unsigned char *map;
};
struct RangeEntry {
    char padding[84];
    RangeModel *model;
    char padding58[192];
    unsigned long long enabled;

    bool on(int bit) const { return (enabled >> bit) & 1; }
    void off(int bit) { enabled &= ~(1ULL << bit); }
};
struct RangeState {
    RangeEntry *entry;
    char padding[16];
    int first, last;
    float elapsed, remaining, duration;
};

extern "C" void sub_12D40(RangeEntry *, unsigned char, Vec, int, int, float, int);

static inline Vec zero()
{
    Vec v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 0.0f;
    return v;
}

extern "C" void sub_C7AA0(RangeState *state, float step);
/* Switches off the parts of a range one by one, evenly over its duration. */
extern "C" void sub_C7AA0(RangeState *state, float step)
{
    state->remaining -= step;
    if (!state->entry || state->first == -1 || state->last == -1)
        return;

    float interval = state->duration / (long long)(state->last - state->first + 1);
    state->elapsed += step;
    int count = 0;
    while (interval <= state->elapsed) {
        state->elapsed -= interval;
        ++count;
    }
    if (count == 0)
        return;

    for (int i = state->first; i <= state->last; ++i) {
        int bit = state->entry->model->map[i];
        if (state->entry->on(bit)) {
            state->entry->off(bit);
            sub_12D40(state->entry, i, zero(), 0, 0, -1.0f, 0);
            if (--count == 0)
                break;
        }
    }
}
