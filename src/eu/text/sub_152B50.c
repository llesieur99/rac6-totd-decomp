/*
 * Target   : EU (BCES00052)
 * Address  : 0x00152B50 (disc)
 * Extent   : 0x00152B50 .. 0x00152F18 (968 bytes, 242 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11E60`, at 0x00011E60 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008927AC, 0x008927B0, 0x008927B4, 0x008927B8, 0x008927BC (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "clip_scan_mixed.h"

typedef struct {
    char pad_0[4];
    Entry *entry;
    char pad_8[8];
    Unit *unit;
    Phase phase;
    char pad_20[4];
    float wait;
} Action;

extern float sub_11E60(Entry *, Word);
extern void sub_11230(Entry *, Clip *, float, float, float);

void sub_152B50(Action *a)
{
    Unit *u = a->unit;
    Word i = pick_clip(u, 28, u->f5b4);
    float start = sub_11E60(a->entry, i);
    sub_11230(a->entry, &a->entry->model->clips[i], start, 1.0f, 0.05f);
    {
        Word random = next_random();
        float fraction = (random >> 7) * (1.f / 16777216.f);
        a->wait = fraction * (2.0f - 1.0f) + 1.0f;
    }
    change(&a->phase, 0);
}
